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

#include <memory/hir_arena.hh>
#include <sema/sema.hh>

using namespace zwang;
using namespace zwang::ast;

[[nodiscard]]
auto sema::analyze(untyped_node* node) -> typed_node* {
  return visit(node, [this](auto* node) { return accept(node); });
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
auto sema::accept(untyped_number_literal* node) -> typed_node* {
  auto* literal = hir_arena::alloc<typed_number_literal>();
  literal->kind = node->kind;
  literal->value = std::stoi(node->value.data());
  literal->type = tt_->int32();
  literal->loc = node->loc;
  return literal;
}

[[nodiscard]]
auto sema::accept(untyped_binary_expression* node) -> typed_node* {
  auto* binary = hir_arena::alloc<typed_binary_expression>();
  binary->kind = node->kind;
  binary->op = node->op;
  binary->left = analyze(node->left);
  binary->right = analyze(node->right);
  binary->type = tt_->int32();
  binary->loc = node->loc;
  return binary;
}

[[nodiscard]]
auto sema::accept(untyped_expression_statement* node) -> typed_node* {
  auto* stmt = hir_arena::alloc<typed_expression_statement>();
  stmt->kind = node->kind;
  stmt->loc = node->loc;
  stmt->expr = analyze(node->expr);
  return stmt;
}

[[nodiscard]]
auto sema::accept(untyped_variable_declaration* node) -> typed_node* {
  auto* decl = hir_arena::alloc<typed_variable_declaration>();
  decl->kind = node->kind;
  decl->loc = node->loc;
  decl->initializer = analyze(node->initializer);
  decl->symbol = st_->insert(
      symbol{.name = node->name.text,
             .type = static_cast<expression<typed>*>(decl->initializer)->type,
             .kind = symbol_kind::var,
             .flags = {.is_mut = false, .is_used = false}});

  return decl;
}

[[nodiscard]]
auto sema::analyze(untyped_node* node,
                   symbol_table* st,
                   type_table* tt,
                   reporter_type reporter) -> typed_node* {
  return sema{st, tt, std::move(reporter)}.analyze(node);
}
