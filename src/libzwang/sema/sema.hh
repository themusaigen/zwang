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
#include <core/types/vector.hh>

#include <source/span.hh>

#include <ast/ast.hh>

#include <sema/symbol_table.hh>
#include <sema/type_expect.hh>
#include <sema/type_table.hh>

namespace zwang {
class sema {
public:
  struct diagnostic {
    string message;
    source_span loc{};
  };

  using reporter_type = function<void(diagnostic)>;

private:
  struct scope_guard {
    symbol_table* st{nullptr};

    scope_guard(symbol_table* table)
        : st(table) {
      if (st != nullptr) {
        st->enter_scope();
      }
    }
    ~scope_guard() {
      if (st != nullptr) {
        st->exit_scope();
      }
    }
  };

  reporter_type reporter_{nullptr};
  vector<ast::typed_node*> scratch_buffer_;
  symbol_table* st_{nullptr};
  type_table* tt_{nullptr};

public:
  sema(symbol_table* st, type_table* tt, reporter_type reporter = nullptr)
      : reporter_(std::move(reporter))
      , st_(st)
      , tt_(tt) {}

  [[nodiscard]]
  auto analyze(ast::untyped_node* node) -> ast::typed_node*;

private:
  [[nodiscard]]
  auto analyze_declaration(ast::untyped_node* node) -> ast::typed_node*;

  [[nodiscard]]
  auto analyze_function(ast::untyped_function_decl* node) -> ast::typed_node*;

  [[nodiscard]]
  auto analyze_statement(ast::untyped_node* node) -> ast::typed_node*;

  [[nodiscard]]
  auto analyze_let(ast::untyped_variable_decl* node) -> ast::typed_node*;

  [[nodiscard]]
  auto analyze_if(ast::untyped_if_expr* node, type_expect expected)
      -> ast::typed_node*;

  [[nodiscard]]
  auto analyze_expr_stmt(ast::untyped_expr_stmt* node) -> ast::typed_node*;

  [[nodiscard]]
  auto analyze_block(ast::untyped_block_expr* node, type_expect expected)
      -> ast::typed_node*;

  [[nodiscard]]
  auto analyze_expression(ast::untyped_node* node, type_expect expected)
      -> ast::typed_node*;

  [[nodiscard]]
  auto analyze_binary(ast::untyped_binary_expr* node, type_expect expected)
      -> ast::typed_node*;

  [[nodiscard]]
  auto analyze_variable(ast::untyped_variable_expr* node) -> ast::typed_node*;

  [[nodiscard]]
  auto analyze_number(ast::untyped_number_lit* node) -> ast::typed_node*;

  [[nodiscard]]
  auto check_expectation(ast::typed_node* expr, type_expect expected)
      -> ast::typed_node*;

  [[nodiscard]]
  auto error(string message, source_span loc) -> ast::typed_node*;

  [[nodiscard]]
  auto error(source_span loc) -> ast::typed_node*;

  void report(string message, source_span loc);
};

[[nodiscard]]
inline auto analyze(ast::untyped_node* node,
                    symbol_table* st,
                    type_table* tt,
                    sema::reporter_type reporter = nullptr)
    -> ast::typed_node* {
  return sema{st, tt, std::move(reporter)}.analyze(node);
}
} // namespace zwang
