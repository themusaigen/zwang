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
  usz m_indent{};

public:
  template <typename Phase>
  [[nodiscard]]
  auto print(node<Phase>* node) -> string {
    return visit(node, [this](auto* node) -> string { return print(node); });
  }

private:
  template <typename Phase>
  [[nodiscard]]
  auto print(error_node<Phase>* node) -> string {
    return fmt::format(
        "{} [{}..{})", to_string(node->kind), node->loc.start, node->loc.end);
  }

  [[nodiscard]]
  auto print(number_literal<untyped>* node) -> string;

  [[nodiscard]]
  auto print(number_literal<typed>* node) -> string;
};

template <typename Phase>
[[nodiscard]]
inline auto to_string(node<Phase>* node) -> string {
  printer printer{};
  return printer.print(node);
}
} // namespace zwang::ast
