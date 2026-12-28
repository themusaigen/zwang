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
  usz next_id_{};

  type* error_type_{nullptr};
  type* unit_type_{nullptr};
  type* label_type_{nullptr};
  type* ptr_type_{nullptr};
  type* int32_type_{nullptr};
  type* true_type_{nullptr};
  type* false_type_{nullptr};

public:
  type_table();

  [[nodiscard]]
  auto error() -> type* {
    return error_type_;
  }

  [[nodiscard]]
  auto unit() -> type* {
    return unit_type_;
  }

  [[nodiscard]]
  auto label() -> type* {
    return label_type_;
  }

  [[nodiscard]]
  auto ptr() -> type* {
    return ptr_type_;
  }

  [[nodiscard]]
  auto int32() -> type* {
    return int32_type_;
  }

  [[nodiscard]]
  auto true_ty() -> type* {
    return true_type_;
  }

  [[nodiscard]]
  auto false_ty() -> type* {
    return false_type_;
  }

private:
  [[nodiscard]]
  auto new_type() -> type*;
};
} // namespace zwang
