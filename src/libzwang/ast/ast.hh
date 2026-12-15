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
#include <core/types/primitives.hh>
#include <core/types/string.hh>

#include <ast/node_kind.hh>

#include <source/span.hh>

#define ZWANG_DEFINE_CLASSOF(Kind)                                             \
  [[nodiscard]]                                                                \
  static auto classof() -> node_kind {                                         \
    return Kind;                                                               \
  }                                                                            \
                                                                               \
  [[nodiscard]]                                                                \
  static auto classof(node* node) -> bool {                                    \
    return node->kind == classof();                                            \
  }

namespace zwang::ast {
struct node {
  source_span loc{};
  node_kind kind{};

  template <typename T>
  [[nodiscard]]
  auto as() const noexcept -> T* {
    ASSERT(T::classof(this),
           "node type mismatch: expected {}, got {}",
           to_string(T::classof()),
           to_string(kind));
    return static_cast<const T*>(this);
  }

  template <typename T>
  [[nodiscard]]
  auto as() noexcept -> T* {
    ASSERT(T::classof(this),
           "node type mismatch: expected {}, got {}",
           to_string(T::classof()),
           to_string(kind));
    return static_cast<T*>(this);
  }
};

struct expression : node {};

template <typename T>
struct literal : expression {
  T value{};
};

struct statement : node {};
struct declaration : node {};

struct error_node : node {
  ZWANG_DEFINE_CLASSOF(node_kind::error)
};

struct number_literal : literal<string_view> {
  ZWANG_DEFINE_CLASSOF(node_kind::number)
};

template <typename F>
[[nodiscard]]
auto visit(node* node, F&& visitor) {
  ASSERT(node != nullptr);

#define ZWANG_HANDLE_CASE(Kind, Type)                                          \
  case Kind:                                                                   \
    return std::forward<F>(visitor)(node->as<Type>())

  switch (node->kind) {
    ZWANG_HANDLE_CASE(node_kind::error, error_node);
    ZWANG_HANDLE_CASE(node_kind::number, number_literal);
  default:
    UNREACHABLE("visit(node*, F&&)");
  }

#undef ZWANG_HANDLE_CASE
}

} // namespace zwang::ast

#undef ZWANG_DEFINE_CLASSOF
