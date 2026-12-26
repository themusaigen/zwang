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

#include <ast/visitors/cfg_lowerer.hh>

#include <core/macro.hh>
#include <core/match.hh>
#include <memory/ir_arena.hh>

using namespace zwang;
using namespace zwang::ast;
using namespace zwang::ir;

[[nodiscard]]
auto cfg_lowerer::lower(typed_node* node) -> value* {
  auto guard = builder_.with_loc(node->loc);
  return visit(
      node,
      // clang-format off
               match {
               [this](typed_function_decl* node) -> value* { return lower(node); },
               [this](typed_binary_expr* node) -> value* { return lower(node); },
               [this](typed_number_lit* node) -> value* { return lower(node); },
               [this](typed_expr_stmt* node) -> value* { return lower(node); },
               [this](typed_block_expr* node) -> value* { return lower(node); },
               [this](typed_variable_expr* node) -> value* { return lower(node); },
               [this](typed_variable_decl* node) -> value* { return lower(node); },
               [this](auto* node) -> value* { TODO("lower node {}", to_string(node->kind)); }
               });
  // clang-format on
}

[[nodiscard]]
auto cfg_lowerer::lower(typed_number_lit* node) -> value* {
  auto* c = builder_.constant(node->value);
  c->type = node->type;
  return c;
}

[[nodiscard]]
auto cfg_lowerer::lower(typed_binary_expr* node) -> value* {
  value* lhs = lower(node->left);
  value* rhs = lower(node->right);

  switch (node->op) {
  case operation_kind::add:
    return builder_.add(lhs, rhs);
  case operation_kind::sub:
    return builder_.sub(lhs, rhs);
  case operation_kind::div:
    return builder_.div(lhs, rhs);
  case operation_kind::mul:
    return builder_.mul(lhs, rhs);
  default:
    UNREACHABLE("lower(typed_binary_expr*)");
  }
}

[[nodiscard]]
auto cfg_lowerer::lower(typed_variable_expr* node) -> ir::value* {
  return builder_.load(locals_[node->symbol]);
}

[[nodiscard]]
auto cfg_lowerer::lower(typed_expr_stmt* node) -> value* {
  return lower(node->expr);
}

[[nodiscard]]
auto cfg_lowerer::lower(typed_block_expr* node) -> value* {
  value* last{nullptr};

  for (auto* child : node->body) {
    last = lower(child);
  }

  return last;
}

[[nodiscard]]
auto cfg_lowerer::lower(typed_variable_decl* node) -> ir::value* {
  auto* bb = builder_.insert_point();
  builder_.insert_at(nullptr);

  // Now `alloca` won’t be added anywhere.
  auto* alloca =
      builder_.alloc(node->symbol->type, node->symbol)->as<instruction>();
  locals_[node->symbol] = alloca;

  // Insert `alloca` before terminator.
  auto* entry_bb = current_fn_->blocks().front();
  if (auto term = entry_bb->terminator(); term != nullptr) {
    entry_bb->insert_before(term, alloca);
  } else {
    entry_bb->push_back(alloca);
  }

  builder_.insert_at(bb);
  builder_.store(lower(node->initializer), alloca);
  return alloca;
}

[[nodiscard]]
auto cfg_lowerer::lower(typed_function_decl* node) -> value* {
  locals_.clear();

  auto* fn = builder_.func(node->symbol);
  fn->loc = node->loc;

  builder_.insert_at(builder_.block(fn));

  current_fn_ = fn;

  auto* result = lower(node->body);
  // TODO: check for return type of function
  if (!builder_.insert_point()->is_terminated()) {
    // hack maybe
    auto* block = node->body->as<typed_block_expr>();
    if (block->body.back() != nullptr) {
      auto guard = builder_.with_loc(block->body.back()->loc);
      builder_.ret(result);
    } else {
      builder_.ret(result);
    }
  }

  return fn;
}
