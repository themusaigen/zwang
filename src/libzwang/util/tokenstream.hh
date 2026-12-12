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

#include <core/macro.hh>
#include <core/types/optional.hh>
#include <core/types/primitives.hh>
#include <core/types/vector.hh>

#include <lexer/token.hh>

#include <concepts>
#include <utility>

namespace zwang {
class tokenstream {
private:
  vector<token> m_tokens{};
  usz m_offset{};

public:
  tokenstream() noexcept = default;
  tokenstream(vector<token> tokens)
      : m_tokens(std::move(tokens)) {}

  [[nodiscard]]
  auto eof() const noexcept -> bool {
    return m_offset >= m_tokens.size();
  }

  [[nodiscard]]
  auto peek(i64 offset = 0) const noexcept -> const token& {
    ASSERT(!m_tokens.empty(), "expected at least <eof> token");

    const i64 index{static_cast<i64>(m_offset) + offset};
    if (index < 0 || index >= static_cast<i64>(m_tokens.size())) {
      return m_tokens.back();
    }

    return m_tokens[static_cast<usz>(index)];
  }

  [[nodiscard]]
  auto pop() noexcept -> const token& {
    advance();
    return peek(-1);
  }

  void advance(u32 tokens = 1) noexcept {
    m_offset += std::min<usz>(tokens, m_tokens.size() - m_offset);
  }

  [[nodiscard]]
  auto check(std::same_as<token_kind> auto... kinds) const noexcept -> bool {
    const auto kind = peek().kind;
    return ((kind == kinds) || ...);
  }

  [[nodiscard]]
  auto check(std::same_as<token_group> auto... groups) const noexcept -> bool {
    const auto group = peek().group;
    return ((group == groups) || ...);
  }

  [[nodiscard]]
  auto match(std::same_as<token_kind> auto... kinds) noexcept -> bool {
    if (check(kinds...)) {
      advance();
      return true;
    }
    return false;
  }

  [[nodiscard]]
  auto match(std::same_as<token_group> auto... groups) noexcept -> bool {
    if (check(groups...)) {
      advance();
      return true;
    }
    return false;
  }
};
} // namespace zwang
