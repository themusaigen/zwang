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
  println("#include <stdio.h>");
  new_line();

  dispatch(node);
  return std::move(output_).str();
}

void generator::dispatch(typed_node* node) {
  visit(node, [this](auto* node) { accept(node); });
}

void generator::accept(typed_error_node* /*node*/) {
  UNREACHABLE("got an error node in generator");
}

void generator::accept(typed_number_lit* node) {
  output_ << std::to_string(node->value);
}

void generator::accept(ast::typed_variable_expr* node) {
  output_ << node->symbol->name;
}

void generator::accept(typed_binary_expr* node) {
  fmt::print(output_, "(");
  dispatch(node->left);
  fmt::print(output_, " {} ", to_operator(node->op));
  dispatch(node->right);
  fmt::print(output_, ")");
}

void generator::accept(typed_expr_stmt* node) {
  print("return ");
  dispatch(node->expr);
  fmt::println(output_, ";");
}

void generator::accept(typed_variable_decl* node) {
  print("int {} = ", node->symbol->name);
  dispatch(node->initializer);
  fmt::println(output_, ";");
}

void generator::accept(typed_block_stmt* node) {
  println("{");

  push_indent();
  {
    for (auto* child : node->body) {
      dispatch(child);
    }
  }
  pop_indent();
  println("}");
}

void generator::accept(typed_function_decl* node) {
  println("int {}()", node->symbol->name);
  dispatch(node->body);
}
