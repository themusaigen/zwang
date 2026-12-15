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

#include <ast/visitors/printer.hh>

#include <fmt/base.h>

using namespace zwang;
using namespace zwang::ast;

[[nodiscard]]
auto printer::print(node* node) -> string {
  return visit(node, [this](auto* node) -> string { return print(node); });
}

[[nodiscard]]
auto printer::print(error_node* node) -> string {
  return fmt::format(
      "{} [{}..{})", to_string(node->kind), node->loc.start, node->loc.end);
}

[[nodiscard]]
auto printer::print(number_literal* node) -> string {
  return fmt::format("{} [{}..{}) {:?}",
                     to_string(node->kind),
                     node->loc.start,
                     node->loc.end,
                     node->value);
}
