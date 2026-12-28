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

#include <ast/ast.hh>
#include <core/types/function.hh>
#include <core/types/string.hh>
#include <core/types/vector.hh>
#include <lexer/token.hh>
#include <memory/ast_arena.hh>
#include <source/span.hh>
#include <util/tokenstream.hh>

#include <utility>

namespace zwang {
class parser {
public:
  struct diagnostic {
    string message;
    source_span loc{};
  };

  using reporter_type = function<void(diagnostic)>;

private:
  tokenstream stream_;
  reporter_type reporter_{nullptr};
  vector<ast::untyped_node*> scratch_buffer_;

public:
  parser(vector<token> tokens, reporter_type reporter = nullptr)
      : stream_(std::move(tokens))
      , reporter_(std::move(reporter)) {}

  [[nodiscard]]
  auto parse_program() -> ast::untyped_node*;

private:
  [[nodiscard]] auto parse_declaration() -> ast::untyped_node*;
  [[nodiscard]] auto parse_fn() -> ast::untyped_node*;
  [[nodiscard]] auto parse_block() -> ast::untyped_node*;
  [[nodiscard]] auto parse_if() -> ast::untyped_node*;
  [[nodiscard]] auto parse_variable_declaration() -> ast::untyped_node*;
  [[nodiscard]] auto parse_expr_stmt() -> ast::untyped_node*;
  [[nodiscard]] auto parse_statement() -> ast::untyped_node*;
  [[nodiscard]] auto parse_expression(usz precedence = 0) -> ast::untyped_node*;
  [[nodiscard]] auto parse_primary() -> ast::untyped_node*;
  [[nodiscard]] auto parse_identifier() -> maybe<ast::identifier_lit>;

  void synchronize();

  void report(string message);

  [[nodiscard]]
  auto error(string message) -> ast::untyped_node*;

  [[nodiscard]]
  static auto error(source_span loc) -> ast::untyped_node*;
};

[[nodiscard]]
auto parse(vector<token> tokens, parser::reporter_type reporter = nullptr)
    -> ast::untyped_node*;
} // namespace zwang
