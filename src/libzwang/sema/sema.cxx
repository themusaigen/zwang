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

#include <core/macro.hh>

#include <memory/hir_arena.hh>

#include <charconv>

using namespace zwang;
using namespace zwang::ast;

[[nodiscard]]
auto sema::analyze(untyped_node* program) -> typed_node* {
  return analyze_declaration(program);
}

[[nodiscard]]
auto sema::analyze_declaration(untyped_node* node) -> typed_node* {
  if (node->kind == node_kind::function_declaration) {
    return analyze_function(node->as<untyped_function_decl>());
  }

  if (node->kind == node_kind::error) {
    return error(node->loc);
  }

  UNREACHABLE("analyze_declaration(untyped_node*), where node.kind is {}",
              to_string(node->kind));
}

[[nodiscard]]
auto sema::analyze_function(untyped_function_decl* node) -> typed_node* {
  auto* decl = hir_arena::alloc<typed_function_decl>();
  decl->kind = node->kind;
  decl->loc = node->loc;
  decl->body =
      analyze_block(node->body->as<untyped_block_expr>(), type_expect::any());

  if (node->name.has_value()) {
    decl->symbol = st_->insert(symbol{
        .name = node->name->text,
        .type = nullptr,
        .flags = {.is_mut = 0, .is_used = 0},
        .kind = symbol_kind::func,
    });
  }
  return decl;
}

[[nodiscard]]
auto sema::analyze_statement(untyped_node* node) -> typed_node* {
  if (node->kind == node_kind::variable_declaration) {
    return analyze_let(node->as<untyped_variable_decl>());
  }

  if (node->kind == node_kind::if_expression) {
    return analyze_if(node->as<untyped_if_expr>(), type_expect::any());
  }

  if (node->kind == node_kind::expression_statement) {
    return analyze_expr_stmt(node->as<untyped_expr_stmt>());
  }

  if (node->kind == node_kind::block) {
    return analyze_block(node->as<untyped_block_expr>(), type_expect::any());
  }

  if (node->kind == node_kind::error) {
    return error(node->loc);
  }

  UNREACHABLE("analyze_statement(untyped_node*), where node.kind is {}",
              to_string(node->kind));
}

[[nodiscard]]
auto sema::analyze_let(untyped_variable_decl* node) -> typed_node* {
  if (node->name.has_value()) {
    if (auto* sym = st_->contains(node->name->text);
        sym != nullptr && sym->depth == st_->depth()) {
      // TODO: formatting
      return error("redeclartion of existing variable", node->name->loc);
    }
  }

  auto* decl = hir_arena::alloc<typed_variable_decl>();
  decl->kind = node->kind;
  decl->loc = node->loc;
  decl->initializer =
      analyze_expression(node->initializer, type_expect::not_unit());

  if (node->name.has_value()) {
    decl->symbol = st_->insert(symbol{
        .name = node->name->text,
        .type = as_expr(decl->initializer)->type,
        .flags = {.is_mut = 0, .is_used = 0},
        .kind = symbol_kind::var,
    });
  }

  return decl;
}

[[nodiscard]]
auto sema::analyze_if(untyped_if_expr* node, type_expect expected)
    -> typed_node* {
  typed_node* condition =
      analyze_expression(node->condition, type_expect::exact(tt_->boolean()));

  if (node->else_branch == nullptr) {
    const bool expects_value =
        (expected.kind == expect_kind::not_unit) ||
        (expected.kind == expect_kind::exact && expected.ty != tt_->unit());

    if (expects_value) {
      report(
          "if expression without an else branch does not return a value on all "
          "execution paths",
          node->loc);
    }

    const auto then_expected =
        expects_value ? expected : type_expect::exact(tt_->unit());

    auto* if_ = hir_arena::alloc<typed_if_expr>();
    if_->kind = node->kind;
    if_->loc = node->loc;
    if_->condition = condition;
    if_->then_branch = analyze_block(
        node->then_branch->as<untyped_block_expr>(), then_expected);
    if_->else_branch = nullptr;
    if_->type = expects_value ? tt_->error() : tt_->unit();
    return if_;
  }

  typed_node* then_branch =
      analyze_expression(node->then_branch->as<untyped_block_expr>(), expected);

  type_expect else_expected = expected;
  if (expected.kind != expect_kind::exact &&
      as_expr(then_branch)->type != tt_->error()) {
    else_expected = type_expect::exact(as_expr(then_branch)->type);
  }

  typed_node* else_branch = analyze_expression(
      node->else_branch->as<untyped_block_expr>(), else_expected);

  type* result_type = tt_->error();
  if (as_expr(condition)->type != tt_->error() &&
      as_expr(then_branch)->type != tt_->error() &&
      as_expr(else_branch)->type != tt_->error()) {
    result_type = as_expr(then_branch)->type;
  }

  auto* if_ = hir_arena::alloc<typed_if_expr>();
  if_->kind = node->kind;
  if_->loc = node->loc;
  if_->condition = condition;
  if_->then_branch = then_branch;
  if_->else_branch = else_branch;
  if_->type = result_type;
  return if_;
}

[[nodiscard]]
auto sema::analyze_expr_stmt(untyped_expr_stmt* node) -> typed_node* {
  auto* stmt = hir_arena::alloc<typed_expr_stmt>();
  stmt->kind = node->kind;
  stmt->loc = node->loc;
  stmt->discarded = node->discarded;
  stmt->expr = analyze_expression(node->expr, type_expect::any());
  return stmt;
}

[[nodiscard]]
auto sema::analyze_block(untyped_block_expr* node, type_expect expected)
    -> typed_node* {
  if (node->body.empty()) {
    if (expected.kind == expect_kind::not_unit) {
      return error("expected a value, but block is empty (evaluates to unit)",
                   node->loc);
    }

    if (expected.kind == expect_kind::exact && expected.ty != tt_->unit()) {
      return error("expected expression of non-unit type, but block is empty",
                   node->loc);
    }

    auto* block = hir_arena::alloc<typed_block_expr>();
    block->kind = node->kind;
    block->loc = node->loc;
    block->type = tt_->unit();
    block->body = {};
    return block;
  }

  scope_guard scope{st_};
  usz scratch_checkpoint{scratch_buffer_.size()};

  for (usz i = 0; i < node->body.size() - 1; ++i) {
    scratch_buffer_.push_back(analyze_statement(node->body[i]));
  }

  untyped_node* tail = node->body.back();
  type* actual_type = tt_->unit();

  if (tail->kind == node_kind::expression_statement) {
    auto* stmt = tail->as<untyped_expr_stmt>();

    const auto expr_expected = stmt->discarded ? type_expect::any() : expected;
    auto* typed_expr = analyze_expression(stmt->expr, expr_expected);

    auto* typed_stmt = hir_arena::alloc<typed_expr_stmt>();
    typed_stmt->kind = stmt->kind;
    typed_stmt->loc = stmt->loc;
    typed_stmt->discarded = stmt->discarded;
    typed_stmt->expr = typed_expr;
    scratch_buffer_.push_back(typed_stmt);

    if (!stmt->discarded) {
      actual_type = as_expr(typed_expr)->type;
    }
  } else {
    scratch_buffer_.push_back(analyze_statement(tail));
  }

  if (actual_type != tt_->error()) {
    switch (expected.kind) {
    case expect_kind::any:
      break;

    case expect_kind::not_unit:
      if (actual_type == tt_->unit()) {
        report("expected a value, but block evaluates to unit", tail->loc);
      }
      break;

    case expect_kind::exact:
      if (actual_type != expected.ty) {
        if (expected.ty == tt_->unit()) {
          report("expected unit, consider adding ';' to discard expression",
                 tail->loc);
        } else if (actual_type == tt_->unit()) {
          report("block does not return a value along this path", tail->loc);
        } else {
          report("mismatched block return type", tail->loc);
        }
      }
      break;
    }
  }

  auto* block = hir_arena::alloc<typed_block_expr>();
  block->kind = node->kind;
  block->loc = node->loc;
  block->type = actual_type;
  block->body =
      hir_arena::alloc_span(span{scratch_buffer_}.subspan(scratch_checkpoint));

  scratch_buffer_.resize(scratch_checkpoint);
  return block;
}

[[nodiscard]]
auto sema::analyze_expression(untyped_node* node, type_expect expected)
    -> typed_node* {
  typed_node* expr{nullptr};
  switch (node->kind) {
  case node_kind::error:
    expr = error(node->loc);
    break;
  case node_kind::number:
    expr = analyze_number(node->as<untyped_number_lit>());
    break;
  case node_kind::variable:
    expr = analyze_variable(node->as<untyped_variable_expr>());
    break;
  case node_kind::binary:
    expr = analyze_binary(node->as<untyped_binary_expr>(), expected);
    break;
  case node_kind::if_expression:
    expr = analyze_if(node->as<untyped_if_expr>(), expected);
    break;
  case node_kind::block:
    expr = analyze_block(node->as<untyped_block_expr>(), expected);
    break;
  default:
    UNREACHABLE(
        "analyze_expression(untyped_node*, type_expect), where node.kind is {}",
        to_string(node->kind));
  }

  return check_expectation(expr, expected);
}

[[nodiscard]]
auto sema::analyze_binary(untyped_binary_expr* node, type_expect expected)
    -> typed_node* {
  auto* binary = hir_arena::alloc<typed_binary_expr>();
  binary->kind = node->kind;
  binary->op = node->op;
  binary->loc = node->loc;

  if (node->op == operation_kind::eqeq) {
    binary->left = analyze_expression(node->left, type_expect::not_unit());
    binary->right =
        analyze_expression(node->right,
                           (as_expr(binary->left)->type != tt_->error())
                               ? type_expect::exact(as_expr(binary->left)->type)
                               : type_expect::not_unit());
    binary->type = (as_expr(binary->left)->type != tt_->error() &&
                    as_expr(binary->right)->type != tt_->error())
                       ? tt_->boolean()
                       : tt_->error();
    return binary;
  }

  const auto left_expectation = (expected.kind == expect_kind::exact)
                                    ? expected
                                    : type_expect::not_unit();

  binary->left = analyze_expression(node->left, left_expectation);

  const auto right_expectation =
      (as_expr(binary->left)->type != tt_->error())
          ? type_expect::exact(as_expr(binary->left)->type)
          : left_expectation;

  binary->right = analyze_expression(node->right, right_expectation);
  binary->type = (as_expr(binary->left)->type != tt_->error() &&
                  as_expr(binary->right)->type != tt_->error())
                     ? as_expr(binary->left)->type
                     : tt_->error();
  return binary;
}

[[nodiscard]]
auto sema::analyze_variable(untyped_variable_expr* node) -> typed_node* {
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
auto sema::analyze_number(untyped_number_lit* node) -> typed_node* {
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
auto sema::check_expectation(typed_node* expr, type_expect expected)
    -> typed_node* {
  if (as_expr(expr)->type == tt_->error()) {
    return expr;
  }

  switch (expected.kind) {
  case expect_kind::any:
    break;

  case expect_kind::not_unit:
    if (as_expr(expr)->type == tt_->unit()) {
      report("expected a value, found unit", expr->loc);
      as_expr(expr)->type = tt_->error();
    }
    break;

  case expect_kind::exact:
    if (as_expr(expr)->type != expected.ty) {
      report("type mismatch", expr->loc);
      as_expr(expr)->type = tt_->error();
    }
    break;
  }

  return expr;
}

[[nodiscard]]
auto sema::error(string message, source_span loc) -> typed_node* {
  report(std::move(message), loc);
  return error(loc);
}

[[nodiscard]]
auto sema::error(source_span loc) -> typed_node* {
  auto* node = hir_arena::alloc<typed_error_node>();
  node->kind = node_kind::error;
  node->type = tt_->error();
  node->loc = loc;
  return node;
}

void sema::report(string message, source_span loc) {
  if (reporter_) {
    reporter_(diagnostic{.message = std::move(message), .loc = loc});
  }
}
