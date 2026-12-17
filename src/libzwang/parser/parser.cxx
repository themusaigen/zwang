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

#include <parser/parser.hh>

#include <core/types/pair.hh>
#include <core/types/unordered_map.hh>

#include <cstdlib>

using namespace zwang;
using namespace zwang::ast;

[[nodiscard]]
auto parser::parse_program() -> untyped_node* {
  return parse_expression();
}

[[nodiscard]]
auto parser::parse_expression(usz precedence) -> untyped_node* {
  static unordered_map<token_kind, pair<usz, usz>> precedences = {
      {token_kind::plus, {1, 2}},
      {token_kind::minus, {1, 2}},
      {token_kind::asterisk, {2, 3}},
      {token_kind::slash, {2, 3}}};

  untyped_node* lhs = parse_primary();

  while (true) {
    auto prec = precedences.find(m_stream.peek().kind);
    if (prec == precedences.end()) {
      break;
    }

    if (prec->second.first < precedence) {
      break;
    }

    m_stream.advance();

    auto* binary = ast_arena::alloc<untyped_binary_expression>();
    binary->kind = node_kind::binary;
    binary->op = to_operation_kind(m_stream.peek(-1).kind);
    binary->left = lhs;
    binary->right = parse_expression(prec->second.second);
    binary->loc = {.start = binary->left->loc.start,
                   .end = binary->right->loc.end};

    lhs = binary;
  }

  return lhs;
}

[[nodiscard]]
auto parser::parse_primary() -> untyped_node* {
  if (m_stream.match(token_group::number)) {
    auto* literal = ast_arena::alloc<untyped_number_literal>();
    literal->kind = node_kind::number;
    literal->value = m_stream.peek(-1).data;
    literal->loc = m_stream.peek(-1).loc;
    return literal;
  }

  if (m_stream.match(token_kind::lparen)) {
    untyped_node* expr = parse_expression();
    if (!m_stream.match(token_kind::rparen)) {
      return report("expected ')'");
    }
    return expr;
  }

  return report("expected primary expression");
}

auto parser::parse(vector<token> tokens, reporter_type reporter)
    -> ast::untyped_node* {
  parser parser{std::move(tokens), reporter};
  return parser.parse_program();
}
