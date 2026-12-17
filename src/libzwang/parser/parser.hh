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
  struct error {
    string message{};
    source_span loc{};
  };

  using reporter_type = function<void(error)>;

private:
  tokenstream m_stream{};
  reporter_type m_reporter{nullptr};

public:
  parser(vector<token> tokens, reporter_type reporter = nullptr)
      : m_stream(std::move(tokens))
      , m_reporter(reporter) {}

  [[nodiscard]]
  auto parse_program() -> ast::untyped_node*;

  [[nodiscard]]
  static auto parse(vector<token> tokens, reporter_type reporter = nullptr)
      -> ast::untyped_node*;

private:
  [[nodiscard]] auto parse_expression(usz precedence = 0) -> ast::untyped_node*;
  [[nodiscard]] auto parse_primary() -> ast::untyped_node*;

  [[nodiscard]]
  auto report(string message) -> ast::untyped_node* {
    auto* node = ast_arena::alloc<ast::untyped_error_node>();

    node->kind = ast::node_kind::error;
    node->loc = m_stream.peek().loc;

    if (m_reporter != nullptr) {
      m_reporter(error{.message = std::move(message), .loc = node->loc});
    }

    return node;
  }
};
} // namespace zwang
