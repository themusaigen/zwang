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
#include <core/types/vector.hh>

#include <sema/type.hh>

namespace zwang {
class type_table {
private:
  usz m_next_id{};

  type* m_error_type{nullptr};
  type* m_int32_type{nullptr};

public:
  type_table();

  [[nodiscard]]
  auto error() -> type* {
    return m_error_type;
  }

  [[nodiscard]]
  auto int32() -> type* {
    return m_int32_type;
  }

private:
  [[nodiscard]]
  auto new_type() -> type*;
};
} // namespace zwang
