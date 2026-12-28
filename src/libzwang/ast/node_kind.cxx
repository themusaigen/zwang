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

#include <ast/node_kind.hh>

#include <core/macro.hh>

using namespace zwang;

[[nodiscard]]
auto ast::to_string(node_kind kind) -> string {
  switch (kind) {
  case node_kind::error:
    return "<error>";
  case node_kind::number:
    return "number";
  case node_kind::variable:
    return "variable";
  case node_kind::if_expression:
    return "if_expression";
  case node_kind::binary:
    return "binary";
  case node_kind::expression_statement:
    return "expression_statement";
  case node_kind::variable_declaration:
    return "variable_declaration";
  case node_kind::block:
    return "block";
  case node_kind::function_declaration:
    return "function_declaration";
  default:
    UNREACHABLE("to_string(node_kind)");
  }
}
