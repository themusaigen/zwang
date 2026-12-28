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

#include <core/macro.hh>
#include <core/types/primitives.hh>
#include <lexer/token_dumper.hh>

#include <fmt/format.h>

using namespace zwang;

[[nodiscard]]
auto zwang::to_string(token_group group) -> string {
  switch (group) {
  case token_group::none:
    return "none";
  case token_group::number:
    return "number";
  case token_group::string:
    return "string";
  case token_group::identifier:
    return "identifier";
  case token_group::keyword:
    return "keyword";
  case token_group::symbol:
    return "symbol";
  default:
    UNREACHABLE("to_string(token_group)");
  }
}

[[nodiscard]]
auto zwang::to_string(token_kind kind) -> string {
  switch (kind) {
  case token_kind::none:
    return "none";
  case token_kind::eof:
    return "<eof>";
  case token_kind::error:
    return "<error>";
  case token_kind::plus:
    return "plus";
  case token_kind::minus:
    return "minus";
  case token_kind::asterisk:
    return "asterisk";
  case token_kind::slash:
    return "slash";
  case token_kind::lparen:
    return "lparen";
  case token_kind::rparen:
    return "rparen";
  case token_kind::lcurly:
    return "lcurly";
  case token_kind::rcurly:
    return "rcurly";
  case token_kind::eq:
    return "eq";
  case token_kind::eqeq:
    return "eqeq";
  case token_kind::colon:
    return "colon";
  case token_kind::semi:
    return "semi";
  // Keywords
  case token_kind::let:
    return "let";
  case token_kind::fn:
    return "fn";
  case token_kind::if_:
    return "if";
  case token_kind::else_:
    return "else";
  default:
    UNREACHABLE("to_string(token_kind)");
  }
}

[[nodiscard]]
auto zwang::to_string(const token& token) -> string {
  // NOLINTBEGIN(readability-avoid-nested-conditional-operator)
  return fmt::format("[{}..{}) {} {:?}\n",
                     token.loc.start,
                     token.loc.end,
                     (token.kind == token_kind::eof)     ? "<EOF>"
                     : (token.kind == token_kind::error) ? "<ERROR>"
                     : (token.kind == token_kind::none)
                         ? (to_string(token.group))
                         : (fmt::format("{}::{}",
                                        to_string(token.group),
                                        to_string(token.kind))),
                     token.data);
  // NOLINTEND(readability-avoid-nested-conditional-operator)
}

[[nodiscard]]
auto zwang::to_string(const vector<token>& tokens) -> string {
  string output{};

  for (const auto& token : tokens) {
    output += to_string(token);
  }

  return output;
}
