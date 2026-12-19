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

#include <codegen/c/generator.hh>

#include <core/macro.hh>
#include <core/match.hh>

#include <fmt/base.h>

using namespace zwang;
using namespace zwang::ast;
using namespace zwang::c;

[[nodiscard]]
auto generator::generate(typed_node* node) -> string {
  string str;
  str += "#include <stdio.h>\n";
  str += '\n';
  str += "int main() {\n";
  str += fmt::format("  {}\n", dispatch(node));
  str += fmt::format("  printf(\"%d\\n\", result);\n");
  str += "  return 0;\n";
  str += "}\n";
  return str;
}

[[nodiscard]]
auto generator::dispatch(typed_node* node) -> string {
  return visit(node, [this](auto* node) { return accept(node); });
}

[[nodiscard]]
auto generator::accept(typed_error_node* /*node*/) -> string {
  UNREACHABLE("got an error node in generator");
}

[[nodiscard]]
auto generator::accept(typed_binary_expression* node) -> string {
  return fmt::format("({} {} {})",
                     dispatch(node->left),
                     to_operator(node->op),
                     dispatch(node->right));
}

[[nodiscard]]
auto generator::accept(typed_expression_statement* node) -> string {
  return fmt::format("int result = {};", dispatch(node->expr));
}

[[nodiscard]]
auto generator::accept(typed_variable_declaration* node) -> string {
  return fmt::format(
      "int {} = {};", node->symbol->name, dispatch(node->initializer));
}

[[nodiscard]]
auto generator::accept(typed_number_literal* node) -> string {
  return std::to_string(node->value);
}
