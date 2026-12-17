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

namespace zwang::utf8 {
constexpr inline auto accept = 0;
constexpr inline auto reject = 1;

[[nodiscard]]
auto decode(u8& state, char32_t& codep, u8 byte) noexcept -> u8;

[[nodiscard]]
auto count(string_view str) noexcept -> u32;

[[nodiscard]]
auto len(u8 ch) noexcept -> usz;
} // namespace zwang::utf8
