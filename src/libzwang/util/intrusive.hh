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

#include <iterator>

namespace zwang {
template <typename T>
struct intrusive_node {
  T* next{nullptr};
  T* prev{nullptr};
};

template <typename T>
class intrusive_list {
private:
  T* head_{nullptr};
  T* tail_{nullptr};

public:
  struct iterator {
    using iterator_category = std::bidirectional_iterator_tag;
    using value_type = T*;
    using difference_type = std::ptrdiff_t;

    T* current{nullptr};

    [[nodiscard]]
    auto operator*() const {
      return current;
    }

    auto operator++() -> iterator& {
      current = current->next;
      return *this;
    }

    auto operator--() -> iterator& {
      current = current->prev;
      return *this;
    }

    [[nodiscard]]
    auto operator==(const iterator& other) const noexcept -> bool {
      return current == other.current;
    }

    [[nodiscard]]
    auto operator!=(const iterator& other) const noexcept -> bool {
      return current != other.current;
    }
  };

  [[nodiscard]]
  auto begin() const -> iterator {
    return {head_};
  }

  [[nodiscard]]
  auto end() const -> iterator {
    return {nullptr};
  }

  [[nodiscard]]
  auto front() const noexcept -> T* {
    return head_;
  }

  [[nodiscard]]
  auto back() const noexcept -> T* {
    return tail_;
  }

  [[nodiscard]]
  auto empty() const noexcept {
    return head_ == nullptr;
  }

  void push_back(T* node) {
    ASSERT(node != nullptr);

    node->next = nullptr;
    if (head_ == nullptr) {
      node->prev = nullptr;

      head_ = node;
      tail_ = node;
    } else {
      node->prev = tail_;
      tail_->next = node;
      tail_ = node;
    }
  }

  void insert_before(T* pos, T* node) {
    ASSERT(pos != nullptr);
    ASSERT(node != nullptr);

    node->next = pos;
    node->prev = pos->prev;

    if (pos->prev != nullptr) {
      pos->prev->next = node;
    } else {
      head_ = node;
    }

    pos->prev = node;
  }

  void remove(T* node) {
    ASSERT(node != nullptr);

    if (node->prev != nullptr) {
      node->prev->next = node->next;
    } else {
      head_ = node->next;
    }

    if (node->next != nullptr) {
      node->next->prev = node->prev;
    } else {
      tail_ = node->prev;
    }

    node->next = nullptr;
    node->prev = nullptr;
  }
};
} // namespace zwang
