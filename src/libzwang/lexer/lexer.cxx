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

#include <cctype>

using namespace zwang;

[[nodiscard]]
auto lexer::next() -> result<token, lexer::error> {
  m_stream.eat_while(std::isspace);

  if (m_stream.eof()) {
    return ok(token{.data = "",
                    .group = token_group::none,
                    .kind = token_kind::eof,
                    .loc = loc()});
  }

  u8 ch = m_stream.peek().value();
  if (std::isdigit(ch) != 0) {
    string_view data = m_stream.collect_while(std::isdigit);
    return ok(token{.data = data,
                    .group = token_group::number,
                    .kind = token_kind::none,
                    .loc = loc(data)});
  }

  m_stream.advance();
  return err(error{.message = fmt::format("unknown character {:c}", ch),
                   .loc = loc(" "),
                   .cause = m_stream.content().substr(pos() - 1, 1)});
}

[[nodiscard]]
auto lexer::lex(string_view data, const function<void(error)>& reporter)
    -> vector<token> {
  vector<token> result{};
  lexer lexer{data};

  while (true) {
    if (auto maybe_token = lexer.next()) {
      bool eof = maybe_token->kind == token_kind::eof;

      result.push_back(std::move(*maybe_token));

      if (eof) {
        break;
      }
    } else {
      result.push_back(token{.data = maybe_token.error().cause,
                             .group = token_group::none,
                             .kind = token_kind::error,
                             .loc = maybe_token.error().loc});

      if (reporter) {
        reporter(std::move(maybe_token).error());
      }
    }
  }

  return result;
}
