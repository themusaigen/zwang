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

#include <core/types/expected.hh>
#include <core/types/function.hh>
#include <core/types/string.hh>
#include <lexer/token.hh>
#include <util/charstream.hh>

#include <diag/engine.hh>
#include <source/manager.hh>

namespace zwang {
class lexer {
public:
  struct error {
    string message{};
    source_span loc{};
    string_view cause;
  };

private:
  using reporter_type = function<void(error)>;

  charstream m_stream{};
  reporter_type m_reporter{nullptr};

public:
  lexer(string_view data, reporter_type reporter = nullptr)
      : m_stream(data)
      , m_reporter(std::move(reporter)) {}

  [[nodiscard]]
  auto next() -> token;

  [[nodiscard]]
  static auto lex(string_view data, reporter_type reporter = nullptr)
      -> vector<token>;

private:
  [[nodiscard]] auto pos() const noexcept -> u32 { return m_stream.offset(); }

  [[nodiscard]]
  auto loc(u32 start, u32 end) const noexcept -> source_span {
    return {.start = start, .end = end};
  }

  [[nodiscard]]
  auto loc() const noexcept -> source_span {
    return loc(pos(), pos());
  }

  [[nodiscard]]
  auto loc(string_view str) const noexcept -> source_span {
    /**
     * aaa
     * 012
     *  ^ pos, str.size() = 1
     * start = 1 - 1 = 0
     * end = 1
     * Forms a semi-open interval [start, end).
     */
    return loc(pos() - static_cast<u32>(str.size()), pos());
  }

  [[nodiscard]]
  auto report(string_view cause, string message = "") -> token {
    token tok{
        .data = cause,
        .group = token_group::none,
        .kind = token_kind::error,
        .loc = loc(cause),
    };

    if (m_reporter && !message.empty()) {
      m_reporter(error{
          .message = std::move(message), .loc = tok.loc, .cause = tok.data});
    }

    return tok;
  }
};
} // namespace zwang
