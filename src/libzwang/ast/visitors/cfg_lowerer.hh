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

#pragma once

#include <core/types/unordered_map.hh>
#include <ir/builder.hh>
#include <sema/symbol.hh>
#include <sema/type_table.hh>

#include <ast/ast.hh>

namespace zwang::ast {
class cfg_lowerer {
private:
  unordered_map<symbol*, ir::value*> locals_;
  ir::builder builder_;
  ir::function* current_fn_{nullptr};

public:
  cfg_lowerer(type_table* tt)
      : builder_(tt) {}

  [[nodiscard]]
  auto lower(typed_node* node) -> ir::value*;

private:
  [[nodiscard]]
  static auto lower(typed_number_lit* node) -> ir::value*;

  [[nodiscard]]
  auto lower(typed_binary_expr* node) -> ir::value*;

  [[nodiscard]]
  auto lower(typed_expr_stmt* node) -> ir::value*;

  [[nodiscard]]
  auto lower(typed_variable_expr* node) -> ir::value*;

  [[nodiscard]]
  auto lower(typed_block_expr* node) -> ir::value*;

  [[nodiscard]]
  auto lower(typed_if_expr* node) -> ir::value*;

  [[nodiscard]]
  auto lower(typed_variable_decl* node) -> ir::value*;

  [[nodiscard]]
  auto lower(typed_function_decl* node) -> ir::value*;

  [[nodiscard]]
  auto mkalloca(struct type* type, struct symbol** symbol = nullptr)
      -> ir::value*;
};

[[nodiscard]]
inline auto lower(typed_node* node, type_table* tt) -> ir::value* {
  return cfg_lowerer{tt}.lower(node);
}
} // namespace zwang::ast
