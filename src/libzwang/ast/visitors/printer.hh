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

#include <ast/ast.hh>

namespace zwang::ast {
class printer {
private:
  int indent_{};

public:
  [[nodiscard]]
  auto print(untyped_node* node) -> string;

  [[nodiscard]]
  auto print(typed_node* node) -> string;

private:
  [[nodiscard]]
  auto accept(untyped_error_node* node) -> string;

  [[nodiscard]]
  auto accept(typed_error_node* node) -> string;

  [[nodiscard]]
  auto accept(untyped_number_lit* node) -> string;

  [[nodiscard]]
  auto accept(typed_number_lit* node) -> string;

  [[nodiscard]]
  auto accept(untyped_if_expr* node) -> string;

  [[nodiscard]]
  auto accept(typed_if_expr* node) -> string;

  [[nodiscard]]
  auto accept(untyped_variable_expr* node) -> string;

  [[nodiscard]]
  auto accept(typed_variable_expr* node) -> string;

  [[nodiscard]]
  auto accept(untyped_binary_expr* node) -> string;

  [[nodiscard]]
  auto accept(typed_binary_expr* node) -> string;

  [[nodiscard]]
  auto accept(untyped_expr_stmt* node) -> string;

  [[nodiscard]]
  auto accept(typed_expr_stmt* node) -> string;

  [[nodiscard]]
  auto accept(untyped_variable_decl* node) -> string;

  [[nodiscard]]
  auto accept(typed_variable_decl* node) -> string;

  template <typename Phase>
  [[nodiscard]]
  auto accept(block_expr<Phase>* node) -> string {
    string output;

    if constexpr (std::same_as<Phase, typed>) {
      output += format("{} [{}..{}) {}\n",
                       to_string(node->kind),
                       node->loc.start,
                       node->loc.end,
                       to_string(node->type));
    } else {
      output += format("{} [{}..{})\n",
                       to_string(node->kind),
                       node->loc.start,
                       node->loc.end);
    }

    push_indent();
    {
      for (usz i = 0; i < node->body.size(); i++) {
        output += print(node->body[i]);

        if (i < node->body.size() - 1) {
          output += '\n';
        }
      }
    }
    pop_indent();
    return output;
  }

  [[nodiscard]]
  auto accept(untyped_function_decl* node) -> string;

  [[nodiscard]]
  auto accept(typed_function_decl* node) -> string;

  void push_indent() { indent_ += 2; }
  void pop_indent() {
    if (indent_ >= 2) {
      indent_ -= 2;
    }
  }

  template <typename... Args>
  [[nodiscard]]
  auto format(fmt::format_string<Args...> str, Args&&... args) -> string {
    return fmt::format(
        "{:>{}}{}", "", indent_, fmt::format(str, std::forward<Args>(args)...));
  }
};

template <typename Phase>
[[nodiscard]]
inline auto to_string(node<Phase>* node) -> string {
  printer printer{};
  return printer.print(node);
}
} // namespace zwang::ast
