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

#include <core/types/function.hh>
#include <core/types/string.hh>
#include <memory/hir_arena.hh>
#include <sema/symbol_table.hh>
#include <sema/type_table.hh>
#include <source/span.hh>

#include <ast/ast.hh>

namespace zwang {
class sema {
public:
  struct diagnostic {
    string message;
    source_span loc{};
  };

  using reporter_type = function<void(diagnostic)>;

private:
  symbol_table* st_{nullptr};
  type_table* tt_{nullptr};
  reporter_type reporter_{nullptr};
  vector<ast::typed_node*> scratch_buffer_;

public:
  sema(symbol_table* st, type_table* tt, reporter_type reporter = nullptr)
      : st_(st)
      , tt_(tt)
      , reporter_(std::move(reporter)) {}

  [[nodiscard]]
  auto analyze(ast::untyped_node* node) -> ast::typed_node*;

private:
  [[nodiscard]]
  auto accept(ast::untyped_error_node* node) -> ast::typed_node*;

  [[nodiscard]]
  auto accept(ast::untyped_number_lit* node) -> ast::typed_node*;

  [[nodiscard]]
  auto accept(ast::untyped_variable_expr* node) -> ast::typed_node*;

  [[nodiscard]]
  auto accept(ast::untyped_binary_expr* node) -> ast::typed_node*;

  [[nodiscard]]
  auto accept(ast::untyped_expr_stmt* node) -> ast::typed_node*;

  [[nodiscard]]
  auto accept(ast::untyped_variable_decl* node) -> ast::typed_node*;

  [[nodiscard]]
  auto accept(ast::untyped_if_expr* node) -> ast::typed_node*;

  [[nodiscard]]
  auto accept(ast::untyped_block_expr* node) -> ast::typed_node*;

  [[nodiscard]]
  auto accept(ast::untyped_function_decl* node) -> ast::typed_node*;

  [[nodiscard]]
  auto error(string message, source_span loc) -> ast::typed_node*;

  [[nodiscard]]
  auto error(source_span loc) -> ast::typed_node*;

  void report(string message, source_span loc);
};

[[nodiscard]]
auto analyze(ast::untyped_node* node,
             symbol_table* st,
             type_table* tt,
             sema::reporter_type reporter = nullptr) -> ast::typed_node*;
} // namespace zwang
