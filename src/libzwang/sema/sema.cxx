/*
 * Apache License
 * Version 2.0, January 2004
 *
 * Copyright (c) 2026 themusaigen
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#include <sema/sema.hh>

#include <memory/hir_arena.hh>

#include <charconv>

using namespace zwang;
using namespace zwang::ast;

// TODO: separate all this in descent order:
// (module / program -> functions -> declarations -> statements -> expressions).
// Current implementation is sucks

[[nodiscard]]
auto sema::analyze(untyped_node* node) -> typed_node* {
  return visit(node,
               [this](auto* node) -> typed_node* { return accept(node); });
}

[[nodiscard]]
auto sema::accept(untyped_error_node* node) -> typed_node* {
  auto* error = hir_arena::alloc<typed_error_node>();
  error->kind = node->kind;
  error->type = tt_->error();
  error->loc = node->loc;
  return error;
}

[[nodiscard]]
auto sema::accept(untyped_number_lit* node) -> typed_node* {
  i32 value{};
  if (std::from_chars(
          node->value.data(), node->value.data() + node->value.size(), value)
          .ec != std::errc()) {
    return error("couldn't parse integer literal", node->loc);
  }

  auto* literal = hir_arena::alloc<typed_number_lit>();
  literal->kind = node->kind;
  literal->value = value;
  literal->type = tt_->int32();
  literal->loc = node->loc;
  return literal;
}

[[nodiscard]]
auto sema::accept(ast::untyped_variable_expr* node) -> ast::typed_node* {
  symbol* sym{nullptr};
  if (sym = st_->contains(node->name); sym == nullptr) {
    return error("use of undeclared identifier '" + string{node->name} + "'",
                 node->loc);
  }

  auto* variable = hir_arena::alloc<typed_variable_expr>();
  variable->kind = node->kind;
  variable->loc = node->loc;
  variable->symbol = sym;
  variable->type = sym->type;
  return variable;
}

[[nodiscard]]
auto sema::accept(ast::untyped_if_expr* node) -> ast::typed_node* {
  auto* if_ = hir_arena::alloc<typed_if_expr>();
  if_->kind = node->kind;
  if_->loc = node->loc;
  if_->condition = analyze(node->condition);
  if_->then_branch = analyze(node->then_branch);
  if_->type = as_expr(if_->then_branch)->type;
  if (node->else_branch != nullptr) {
    if_->else_branch = analyze(node->else_branch);
  }
  return if_;
}

[[nodiscard]]
auto sema::accept(untyped_binary_expr* node) -> typed_node* {
  auto* binary = hir_arena::alloc<typed_binary_expr>();
  binary->kind = node->kind;
  binary->op = node->op;
  binary->left = analyze(node->left);
  binary->right = analyze(node->right);
  if (binary->op == operation_kind::eqeq) {
    binary->type =
        tt_->false_ty(); // ??? we don't really care true or false it for now.
  } else {
    binary->type = tt_->int32();
  }
  binary->loc = node->loc;
  return binary;
}

[[nodiscard]]
auto sema::accept(untyped_expr_stmt* node) -> typed_node* {
  auto* stmt = hir_arena::alloc<typed_expr_stmt>();
  stmt->kind = node->kind;
  stmt->loc = node->loc;
  stmt->expr = analyze(node->expr);
  return stmt;
}

[[nodiscard]]
auto sema::accept(untyped_variable_decl* node) -> typed_node* {
  // Analyze `initializer` anyways, even when this declaration is ill-formed.
  auto* initializer = analyze(node->initializer);

  if (!node->name.has_value()) {
    return error(node->loc);
  }

  auto* decl = hir_arena::alloc<typed_variable_decl>();
  decl->kind = node->kind;
  decl->loc = node->loc;
  decl->initializer = initializer;
  decl->symbol = st_->insert(symbol{
      .name = node->name->text,
      .type = as_expr(decl->initializer)->type,
      .flags = {.is_mut = 0, .is_used = 0},
      .kind = symbol_kind::var,
  });

  return decl;
}

[[nodiscard]]
auto sema::accept(ast::untyped_block_expr* node) -> ast::typed_node* {
  auto* block = hir_arena::alloc<typed_block_expr>();
  block->kind = node->kind;
  block->loc = node->loc;

  st_->enter_scope();

  const usz scratch_checkpoint{scratch_buffer_.size()};
  for (auto* item : node->body) {
    scratch_buffer_.push_back(analyze(item));
  }

  st_->exit_scope();

  block->type = tt_->unit();
  block->body =
      hir_arena::alloc_span(span{scratch_buffer_}.subspan(scratch_checkpoint));

  if (!block->body.empty()) {
    typed_node* back = block->body.back();
    if (back->kind == node_kind::expression_statement) {
      auto* stmt = back->as<typed_expr_stmt>();

      if (stmt->discarded) {
        block->type = tt_->unit();
      } else {
        block->type = as_expr(stmt->expr)->type;
      }
    }
  }

  scratch_buffer_.resize(scratch_checkpoint);
  return block;
}

[[nodiscard]]
auto sema::accept(untyped_function_decl* node) -> ast::typed_node* {
  // Analyze `body` anyways, even when this declaration is ill-formed.
  auto* body = analyze(node->body);

  if (!node->name.has_value()) {
    return error(node->loc);
  }

  auto* decl = hir_arena::alloc<typed_function_decl>();
  decl->kind = node->kind;
  decl->loc = node->loc;
  decl->body = body;
  decl->symbol = st_->insert(symbol{
      .name = node->name->text,
      .type = nullptr,
      .flags = {.is_mut = 0, .is_used = 0},
      .kind = symbol_kind::func,
  });

  return decl;
}

[[nodiscard]]
auto sema::error(string message, source_span loc) -> ast::typed_node* {
  report(std::move(message), loc);
  return error(loc);
}

[[nodiscard]]
auto sema::error(source_span loc) -> ast::typed_node* {
  auto* node = hir_arena::alloc<ast::typed_error_node>();
  node->kind = ast::node_kind::error;
  node->type = tt_->error();
  node->loc = loc;
  return node;
}

void sema::report(string message, source_span loc) {
  if (reporter_) {
    reporter_(diagnostic{.message = std::move(message), .loc = loc});
  }
}

[[nodiscard]]
auto zwang::analyze(untyped_node* node,
                    symbol_table* st,
                    type_table* tt,
                    sema::reporter_type reporter) -> typed_node* {
  return sema{st, tt, std::move(reporter)}.analyze(node);
}
