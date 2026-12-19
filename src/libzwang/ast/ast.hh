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

#include <ast/node_kind.hh>
#include <core/macro.hh>
#include <core/types/primitives.hh>
#include <core/types/string.hh>
#include <lexer/token_kind.hh>
#include <sema/symbol.hh>
#include <sema/type.hh>
#include <source/span.hh>

#define ZWANG_DEFINE_CLASSOF(Kind)                                             \
  [[nodiscard]]                                                                \
  static auto classof() -> node_kind {                                         \
    return Kind;                                                               \
  }                                                                            \
                                                                               \
  template <typename PhaseT>                                                   \
  [[nodiscard]]                                                                \
  static auto classof(node<PhaseT>* node) -> bool {                            \
    return node->kind == classof();                                            \
  }

namespace zwang::ast {
struct typed {};
struct untyped {};

struct identifier_literal {
  string_view text{};
  source_span loc{};
};

template <typename Phase>
struct node_traits;

template <>
struct node_traits<untyped> {
  struct expression_base {};
  struct declaration_base {
    identifier_literal name{};
  };

  using number_t = string_view;
};

template <>
struct node_traits<typed> {
  struct expression_base {
    struct type* type{nullptr};
  };
  struct declaration_base {
    struct symbol* symbol{nullptr};
  };

  using number_t = i64;
};

template <typename Phase>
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

template <typename Phase>
struct expression : node<Phase>, node_traits<Phase>::expression_base {};

template <typename Phase>
struct statement : node<Phase> {};

template <typename Phase>
struct declaration : node<Phase>, node_traits<Phase>::declaration_base {};

template <typename Phase>
struct error_node : expression<Phase> {
  ZWANG_DEFINE_CLASSOF(node_kind::error)
};

template <typename Phase>
struct number_literal : expression<Phase> {
  node_traits<Phase>::number_t value{};

  ZWANG_DEFINE_CLASSOF(node_kind::number)
};

enum class operation_kind : u8 { none, add, sub, div, mul };

template <typename Phase>
struct binary_expression : expression<Phase> {
  node<Phase>* left{nullptr};
  node<Phase>* right{nullptr};
  operation_kind op{operation_kind::none};

  ZWANG_DEFINE_CLASSOF(node_kind::binary)
};

template <typename Phase>
struct expression_statement : statement<Phase> {
  node<Phase>* expr{nullptr};
  bool discarded{false};

  ZWANG_DEFINE_CLASSOF(node_kind::expr_stmt)
};

template <typename Phase>
struct variable_declaration : declaration<Phase> {
  // type_expression<Phase*> type{nullptr}; // maybe?
  // or type_expression* type{nullptr};
  node<Phase>* initializer{nullptr};

  ZWANG_DEFINE_CLASSOF(node_kind::variable_decl)
};

template <typename Phase, typename F>
[[nodiscard]]
auto visit(node<Phase>* node, F&& visitor) {
  ASSERT(node != nullptr);

#define ZWANG_HANDLE_CASE(Kind, Type)                                          \
  case Kind:                                                                   \
    return std::forward<F>(visitor)(node->template as<Type<Phase>>())

  switch (node->kind) {
    ZWANG_HANDLE_CASE(node_kind::error, error_node);
    ZWANG_HANDLE_CASE(node_kind::number, number_literal);
    ZWANG_HANDLE_CASE(node_kind::binary, binary_expression);
    ZWANG_HANDLE_CASE(node_kind::expr_stmt, expression_statement);
    ZWANG_HANDLE_CASE(node_kind::variable_decl, variable_declaration);
  default:
    UNREACHABLE("visit(node<Phase>*, F&&)");
  }

#undef ZWANG_HANDLE_CASE
}

[[nodiscard]]
auto to_string(operation_kind kind) -> string;

[[nodiscard]]
auto to_operator(operation_kind kind) -> string;

[[nodiscard]]
auto to_operation_kind(token_kind kind) -> operation_kind;
} // namespace zwang::ast

namespace zwang::ast {
using untyped_node = node<untyped>;
using untyped_error_node = error_node<untyped>;
using untyped_number_literal = number_literal<untyped>;
using untyped_binary_expression = binary_expression<untyped>;
using untyped_expression_statement = expression_statement<untyped>;
using untyped_variable_declaration = variable_declaration<untyped>;

using typed_node = node<typed>;
using typed_error_node = error_node<typed>;
using typed_number_literal = number_literal<typed>;
using typed_binary_expression = binary_expression<typed>;
using typed_expression_statement = expression_statement<typed>;
using typed_variable_declaration = variable_declaration<typed>;
} // namespace zwang::ast

#undef ZWANG_DEFINE_CLASSOF
