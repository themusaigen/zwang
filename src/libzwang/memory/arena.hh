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

#include <core/types/memory_resource.hh>
#include <core/types/primitives.hh>
#include <core/types/span.hh>

#include <cstring>
#include <initializer_list>
#include <memory>
#include <utility>

namespace zwang {
template <typename Tag>
class base_arena {
private:
  static inline thread_local monotonic_buffer_resource arena_{};

public:
  template <typename T, typename... Args>
  [[nodiscard]]
  static auto alloc(Args&&... args) -> T* {
    void* ptr = arena_.allocate(sizeof(T), alignof(T));
    return std::construct_at(static_cast<T*>(ptr), std::forward<Args>(args)...);
  }

  template <typename T>
  [[nodiscard]]
  static auto alloc_span(span<T> items) -> span<T> {
    if (items.empty()) {
      return {};
    }

    auto* ptr =
        static_cast<T*>(arena_.allocate(sizeof(T) * items.size(), alignof(T)));
    std::uninitialized_copy(items.begin(), items.end(), ptr);
    return span<T>{ptr, items.size()};
  };

  template <typename T>
  [[nodiscard]]
  static auto alloc_array(usz count) -> T* {
    if (count == 0) {
      return nullptr;
    }

    auto* ptr = static_cast<T*>(arena_.allocate(sizeof(T) * count, alignof(T)));
    std::uninitialized_default_construct_n(ptr, count);
    return ptr;
  }
};

class arena : public base_arena<arena> {};
} // namespace zwang
