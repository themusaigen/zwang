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

#include <fmt/format.h>
#include <lexer/lexer.hh>

#include <core/types/pair.hh>
#include <core/types/unordered_map.hh>

#include <ctype.h> // NOLINT(modernize-deprecated-headers)

using namespace zwang;

[[nodiscard]]
auto lexer::next() -> token {
  static unordered_map<string, token_kind> symbols{
      {"+", token_kind::plus},
      {"-", token_kind::minus},
      {"*", token_kind::asterisk},
      {"/", token_kind::slash},
      {"(", token_kind::lparen},
      {")", token_kind::rparen},
      {"{", token_kind::lcurly},
      {"}", token_kind::rcurly},
      {"=", token_kind::eq},
      {"==", token_kind::eqeq},
      {":", token_kind::colon},
      {";", token_kind::semi}
      //
  };
  static unordered_map<string, pair<token_group, token_kind>> keywords{
      {"let", {token_group::keyword, token_kind::let}},
      {"fn", {token_group::keyword, token_kind::fn}},
      {"if", {token_group::keyword, token_kind::if_}},
      {"else", {token_group::keyword, token_kind::else_}},
      //
  };

  constexpr auto max_symbol_len{2U};

  bool bol{stream_.offset() == 0};
  while (!stream_.eof()) {
    u8 ch = stream_.peek().value();
    if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
      stream_.advance();

      if (ch == '\n') {
        bol = true;
      }

      continue;
    }

    if (ch == '/' && stream_.peek(1) == '/') {
      stream_.advance(2);

      while (!stream_.eof() && stream_.peek() != '\n') {
        stream_.advance();
      }

      continue;
    }

    break;
  }

  if (stream_.eof()) {
    return token{.data = "",
                 .loc = loc(),
                 .group = token_group::none,
                 .kind = token_kind::eof,
                 .bol = bol};
  }

  u8 ch = stream_.peek().value();
  if (isdigit(ch) != 0) {
    string_view data = stream_.collect_while(isdigit);
    return token{.data = data,
                 .loc = loc(data),
                 .group = token_group::number,
                 .kind = token_kind::none,
                 .bol = bol};
  }

  if (isalpha(ch) != 0 || ch == '_') {
    string_view data = stream_.collect_while(
        [](u8 ch) -> bool { return isalnum(ch) != 0 || ch == '_'; });

    auto group{token_group::identifier};
    auto kind{token_kind::none};
    if (auto it = keywords.find(string{data}); it != keywords.end()) {
      group = it->second.first;
      kind = it->second.second;
    }

    return token{.data = data,
                 .loc = loc(data),
                 .group = group,
                 .kind = kind,
                 .bol = bol};
  }

  /**
   * string: 2 + 2 (size = 5)
   *           ^ (offset = 2)
   * Stream don't advanced yet, so remaining = size - offset;
   * But we need to match an symbol with max_symbol_len or smaller, so remaining
   * = min(max_symbol_len, size - pos());
   */

  const string_view content = stream_.content();
  usz remaining = std::min<usz>(max_symbol_len, content.size() - pos());

  while (remaining > 0) {
    string_view str = content.substr(pos(), remaining);
    if (auto it = symbols.find(string{str}); it != symbols.end()) {
      stream_.advance(remaining);
      return token{.data = str,
                   .loc = loc(str),
                   .group = token_group::symbol,
                   .kind = it->second,
                   .bol = bol};
    }

    --remaining;
  }

  stream_.advance();
  return report(stream_.content().substr(pos() - 1, 1),
                fmt::format("unknown character {:c}", ch),
                bol);
}

[[nodiscard]]
auto zwang::lex(string_view data, lexer::reporter_type reporter)
    -> vector<token> {
  vector<token> result{};
  lexer lexer{data, std::move(reporter)};

  while (true) {
    token tok = lexer.next();
    result.push_back(tok);
    if (tok.kind == token_kind::eof) {
      break;
    }
  }

  return result;
}
