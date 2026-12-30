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

#include <sema/type.hh>

namespace zwang {
enum class expect_kind : u8 { not_unit, any, exact };
struct type_expect {
  expect_kind kind{expect_kind::not_unit};
  type* ty{nullptr};

  [[nodiscard]]
  static auto not_unit() -> type_expect {
    return {expect_kind::not_unit, nullptr};
  }

  [[nodiscard]]
  static auto any() -> type_expect {
    return {expect_kind::any, nullptr};
  }

  [[nodiscard]]
  static auto exact(type* t) -> type_expect {
    return {expect_kind::exact, t};
  }
};
} // namespace zwang
