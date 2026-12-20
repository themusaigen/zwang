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

  using reporter_type = function<void(error)>;

private:
  charstream stream_{};
  reporter_type reporter_{nullptr};

public:
  lexer(string_view data, reporter_type reporter = nullptr)
      : stream_(data)
      , reporter_(std::move(reporter)) {}

  [[nodiscard]]
  auto next() -> token;

private:
  [[nodiscard]]
  auto read(bool at_line_start) -> token;

  [[nodiscard]] auto pos() const noexcept -> u32 { return stream_.offset(); }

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
  auto report(string_view cause, string message, bool bol) -> token {
    token tok{.data = cause,
              .loc = loc(cause),
              .group = token_group::none,
              .kind = token_kind::error,
              .bol = bol};

    if (reporter_ && !message.empty()) {
      reporter_(error{
          .message = std::move(message), .loc = tok.loc, .cause = tok.data});
    }

    return tok;
  }
};

[[nodiscard]]
auto lex(string_view data, lexer::reporter_type reporter = nullptr)
    -> vector<token>;
} // namespace zwang
