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
#include <lexer/token_dumper.hh>

#include <fmt/base.h>

using namespace zwang;
using namespace zwang::ast;

[[nodiscard]]
auto printer::print(untyped_node* node) -> string {
  return visit(node, [this](auto* node) -> string { return accept(node); });
}

[[nodiscard]]
auto printer::print(typed_node* node) -> string {
  return visit(node, [this](auto* node) -> string { return accept(node); });
}

[[nodiscard]]
auto printer::accept(untyped_error_node* node) -> string {
  return format(
      "{} [{}..{})", to_string(node->kind), node->loc.start, node->loc.end);
}

[[nodiscard]]
auto printer::accept(typed_error_node* node) -> string {
  return format("{} [{}..{}) <error type>",
                to_string(node->kind),
                node->loc.start,
                node->loc.end);
}
[[nodiscard]]
auto printer::accept(untyped_number_lit* node) -> string {
  return format("{} [{}..{}) {:?}",
                to_string(node->kind),
                node->loc.start,
                node->loc.end,
                node->value);
}

[[nodiscard]]
auto printer::accept(typed_number_lit* node) -> string {
  return format("{} [{}..{}) {} {}",
                to_string(node->kind),
                node->loc.start,
                node->loc.end,
                node->value,
                to_string(node->type));
}

[[nodiscard]]
auto printer::accept(untyped_variable_expr* node) -> string {
  return format("{} [{}..{}] {}",
                to_string(node->kind),
                node->loc.start,
                node->loc.end,
                node->name);
}

[[nodiscard]]
auto printer::accept(typed_variable_expr* node) -> string {
  return format("{} [{}..{}) {} {}",
                to_string(node->kind),
                node->loc.start,
                node->loc.end,
                node->symbol->name,
                to_string(node->symbol->type));
}

[[nodiscard]]
auto printer::accept(untyped_if_expr* node) -> string {
  string output;

  output += format(
      "{} [{}..{})\n", to_string(node->kind), node->loc.start, node->loc.end);

  push_indent();
  {
    output += print(node->condition) + '\n';
    output += print(node->then_branch);

    if (node->else_branch != nullptr) {
      output += '\n';
      output += print(node->else_branch);
    }
  }
  pop_indent();
  return output;
}

[[nodiscard]]
auto printer::accept(typed_if_expr* node) -> string {
  string output;

  output += format("{} [{}..{}) {}\n",
                   to_string(node->kind),
                   node->loc.start,
                   node->loc.end,
                   to_string(node->type));

  push_indent();
  {
    output += print(node->condition) + '\n';
    output += print(node->then_branch);

    if (node->else_branch != nullptr) {
      output += '\n';
      output += print(node->else_branch);
    }
  }
  pop_indent();
  return output;
}

[[nodiscard]]
auto printer::accept(untyped_binary_expr* node) -> string {
  string output;

  output += format("{} [{}..{}) {}\n",
                   to_string(node->kind),
                   node->loc.start,
                   node->loc.end,
                   to_string(node->op));
  push_indent();
  {
    output += print(node->left) + '\n';
    output += print(node->right);
  }
  pop_indent();
  return output;
}

[[nodiscard]]
auto printer::accept(typed_binary_expr* node) -> string {
  string output;

  output += format("{} [{}..{}) {} {}\n",
                   to_string(node->kind),
                   node->loc.start,
                   node->loc.end,
                   to_string(node->op),
                   to_string(node->type));
  push_indent();
  {
    output += print(node->left) + '\n';
    output += print(node->right);
  }
  pop_indent();
  return output;
}

[[nodiscard]]
auto printer::accept(untyped_expr_stmt* node) -> string {
  string output;

  output += format("{} [{}..{}) {}\n",
                   to_string(node->kind),
                   node->loc.start,
                   node->loc.end,
                   node->discarded ? "discarded" : "undiscarded");

  push_indent();
  {
    output += print(node->expr);
  }
  pop_indent();
  return output;
}

[[nodiscard]]
auto printer::accept(typed_expr_stmt* node) -> string {
  string output;

  output += format("{} [{}..{}) {}\n",
                   to_string(node->kind),
                   node->loc.start,
                   node->loc.end,
                   node->discarded ? "discarded" : "undiscarded");

  push_indent();
  {
    output += print(node->expr);
  }
  pop_indent();
  return output;
}

[[nodiscard]]
auto printer::accept(untyped_variable_decl* node) -> string {
  string output;

  output += format("{} [{}..{}) {} [{}..{})\n",
                   to_string(node->kind),
                   node->loc.start,
                   node->loc.end,
                   node->name.has_value() ? node->name->text : "<error>",
                   node->name.has_value() ? node->name->loc.start : 0,
                   node->name.has_value() ? node->name->loc.end : 0);

  push_indent();
  {
    output += print(node->initializer);
  }
  pop_indent();
  return output;
}

[[nodiscard]]
auto printer::accept(typed_variable_decl* node) -> string {
  string output;

  output += format("{} [{}..{}) {} {}\n",
                   to_string(node->kind),
                   node->loc.start,
                   node->loc.end,
                   node->symbol->name,
                   to_string(node->symbol->type));

  push_indent();
  {
    output += print(node->initializer);
  }
  pop_indent();
  return output;
}

[[nodiscard]]
auto printer::accept(untyped_function_decl* node) -> string {
  string output;

  output += format("{} [{}..{}) {} [{}..{})\n",
                   to_string(node->kind),
                   node->loc.start,
                   node->loc.end,
                   node->name.has_value() ? node->name->text : "<error>",
                   node->name.has_value() ? node->name->loc.start : 0,
                   node->name.has_value() ? node->name->loc.end : 0);

  push_indent();
  {
    output += print(node->body);
  }
  pop_indent();
  return output;
}

[[nodiscard]]
auto printer::accept(typed_function_decl* node) -> string {
  string output;

  output += format("{} [{}..{}) {}\n",
                   to_string(node->kind),
                   node->loc.start,
                   node->loc.end,
                   node->symbol->name);

  push_indent();
  {
    output += print(node->body);
  }
  pop_indent();
  return output;
}
