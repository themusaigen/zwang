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

#include <core/types/primitives.hh>
#include <core/types/string.hh>

#include <ast/ast.hh>

namespace zwang::c {
class generator {
public:
  [[nodiscard]]
  auto generate(ast::typed_node* node) -> string;

private:
  [[nodiscard]]
  auto dispatch(ast::typed_node* node) -> string;

  [[nodiscard]]
  auto accept(ast::typed_error_node* node) -> string;

  [[nodiscard]]
  auto accept(ast::typed_number_literal* node) -> string;

  [[nodiscard]]
  auto accept(ast::typed_binary_expression* node) -> string;

  [[nodiscard]]
  auto accept(ast::typed_expression_statement* node) -> string;

  [[nodiscard]]
  auto accept(ast::typed_variable_declaration* node) -> string;
};

[[nodiscard]]
inline auto generate(ast::typed_node* node) -> string {
  return generator{}.generate(node);
}
} // namespace zwang::c
