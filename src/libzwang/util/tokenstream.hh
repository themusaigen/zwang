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

#include <utility>

namespace zwang {
class tokenstream {
private:
  vector<token> tokens_;
  usz offset_{};

public:
  tokenstream() noexcept = default;
  tokenstream(vector<token> tokens)
      : tokens_(std::move(tokens)) {}

  [[nodiscard]]
  auto eof() const noexcept -> bool {
    return offset_ >= tokens_.size();
  }

  [[nodiscard]]
  auto offset() const noexcept -> usz {
    return offset_;
  }

  [[nodiscard]]
  auto peek(i64 offset = 0) const noexcept -> const token& {
    ASSERT(!tokens_.empty(), "expected at least <eof> token");

    const i64 index{static_cast<i64>(offset_) + offset};
    if (index < 0 || index >= static_cast<i64>(tokens_.size())) { // NOLINT
      return tokens_.back();
    }

    return tokens_[static_cast<usz>(index)];
  }

  [[nodiscard]]
  auto pop() noexcept -> const token& {
    advance();
    return peek(-1);
  }

  void advance(u32 tokens = 1) noexcept {
    offset_ += std::min<usz>(tokens, tokens_.size() - offset_);
  }

  template <typename... Args>
  [[nodiscard]]
  auto check_at(usz offset, Args... expected) const noexcept -> bool {
    const auto& tok = peek(static_cast<i64>(offset));
    return (matches(tok, expected) || ...);
  }

  template <typename... Args>
  auto consume_one_before(Args... expected) noexcept -> bool {
    if (check_at(1, expected...)) {
      advance();
      return true;
    }
    return false;
  }

  template <typename... Args>
  [[nodiscard]]
  auto check(Args... expected) const noexcept -> bool {
    return check_at(0, expected...);
  }

  template <typename... Args>
  [[nodiscard]]
  auto match(Args... expected) noexcept -> bool {
    if (check(expected...)) {
      advance();
      return true;
    }
    return false;
  }

private:
  [[nodiscard]]
  static constexpr auto matches(const token& tok, token_kind kind) noexcept
      -> bool {
    return tok.kind == kind;
  }

  [[nodiscard]]
  static constexpr auto matches(const token& tok, token_group group) noexcept
      -> bool {
    return tok.group == group;
  }
};
} // namespace zwang
