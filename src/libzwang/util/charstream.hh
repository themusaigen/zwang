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

#include <core/types/optional.hh>
#include <core/types/primitives.hh>
#include <core/types/string.hh>

#include <util/utf8.hh>

namespace zwang {
struct decoded_char {
  char32_t codepoint{};
  u8 len{};
  bool valid{false};
};

class charstream {
private:
  string_view m_content{};
  u32 m_offset{};

public:
  constexpr charstream() noexcept = default;
  constexpr charstream(string_view content) noexcept
      : m_content(content) {}

  [[nodiscard]]
  constexpr auto content() const noexcept -> string_view {
    return m_content;
  }

  [[nodiscard]]
  constexpr auto size() const noexcept -> usz {
    return m_content.size();
  }

  [[nodiscard]]
  constexpr auto offset() const noexcept -> u32 {
    return m_offset;
  }

  [[nodiscard]]
  constexpr auto eof() const noexcept -> bool {
    return m_offset >= m_content.size();
  }

  [[nodiscard]]
  constexpr auto peek(u32 lookahead = 0) const noexcept -> maybe<u8> {
    if ((m_offset + lookahead) >= m_content.size()) {
      return nothing();
    }

    return some(static_cast<u8>(m_content[m_offset + lookahead]));
  }

  [[nodiscard]]
  auto decode() const noexcept -> maybe<decoded_char>;

  [[nodiscard]]
  constexpr auto pop() noexcept -> maybe<u8> {
    auto now = peek();
    if (now.has_value()) {
      advance();
      return now;
    }
    return nothing();
  }

  constexpr void advance(u32 bytes = 1) noexcept {
    m_offset +=
        std::min<u32>(bytes, static_cast<u32>(m_content.size()) - m_offset);
  }

  template <typename Pred>
  constexpr void eat_while(Pred&& pred) noexcept {
    while (!eof() && std::forward<Pred>(pred)(peek().value())) {
      advance();
    }
  }

  template <typename Pred>
  constexpr auto collect_while(Pred&& pred) noexcept -> string_view {
    usz start{offset()};
    usz end{start};
    while (!eof() && std::forward<Pred>(pred)(peek().value())) {
      ++end;

      advance();
    }
    return m_content.substr(start, end - start);
  }
};
} // namespace zwang
