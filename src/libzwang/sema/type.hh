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
#include <core/types/variant.hh>

namespace zwang {
enum class type_kind : u8 { error, unit, label, ptr, boolean, integer };

struct type {
  struct error {};
  struct unit {};
  struct label {};
  struct ptr {};
  struct boolean {
    bool value{};
  };
  struct integer {
    u8 bits{0};
    bool is_signed{false};
  };

  variant<error, unit, label, ptr, boolean, integer> info;
  u32 id{};
  u32 size{};
  u32 alignment{};

  [[nodiscard]]
  auto kind() const noexcept -> type_kind {
    return static_cast<type_kind>(info.index());
  }

  [[nodiscard]]
  auto as_int() const noexcept -> const integer* {
    return std::get_if<integer>(&info);
  }
};

[[nodiscard]]
auto to_string(const type* type) -> string;
} // namespace zwang
