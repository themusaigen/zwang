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

#include <core/types/primitives.hh>
#include <core/types/string.hh>

#include <libtcc.h>

#include <utility>

namespace zwang::backend {
class tcc {
private:
  TCCState* state_{nullptr};

public:
  constexpr tcc() noexcept = default;
  ~tcc() noexcept {
    if (state_ != nullptr) {
      tcc_delete(state_);
    }
  }

  tcc(const tcc&) = delete;
  constexpr tcc(tcc&& other) noexcept
      : state_(std::exchange(other.state_, nullptr)) {}

  auto operator=(const tcc&) noexcept -> tcc& = delete;
  constexpr auto operator=(tcc&& other) noexcept -> tcc& {
    state_ = std::exchange(other.state_, nullptr);
    return *this;
  }

  [[nodiscard]]
  auto initialize(u32 output_type = TCC_OUTPUT_EXE) -> bool;

  [[nodiscard]]
  auto compile(const string& code) -> bool;

  [[nodiscard]]
  auto output(const string& path) -> bool;
};
} // namespace zwang::backend
