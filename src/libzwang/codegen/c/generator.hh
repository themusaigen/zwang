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

#include <fmt/base.h>
#include <fmt/ostream.h>

#include <sstream>
#include <utility>

namespace zwang::c {
class generator {
private:
  usz indent_{0};
  std::stringstream output_{};

public:
  [[nodiscard]]
  auto generate(ast::typed_node* node) -> string;

private:
  void dispatch(ast::typed_node* node);

  void accept(ast::typed_error_node* node);
  void accept(ast::typed_number_lit* node);
  void accept(ast::typed_variable_expr* node);
  void accept(ast::typed_binary_expr* node);
  void accept(ast::typed_expr_stmt* node);
  void accept(ast::typed_variable_decl* node);
  void accept(ast::typed_block_expr* node);
  void accept(ast::typed_function_decl* node);

  void new_line() { output_ << '\n'; }

  void print(string message) {
    if (indent_ > 0) {
      fmt::print(output_, "{:>{}}", "", indent_);
    }
    fmt::print(output_, "{}", std::move(message));
  }

  template <typename... Args>
  void print(fmt::format_string<Args...> format, Args&&... args) {
    if (indent_ > 0) {
      fmt::print(output_, "{:>{}}", "", indent_);
    }
    fmt::print(output_, format, std::forward<Args>(args)...);
  }

  void println(string message) {
    if (indent_ > 0) {
      fmt::print(output_, "{:>{}}", "", indent_);
    }
    fmt::println(output_, "{}", std::move(message));
  }

  template <typename... Args>
  void println(fmt::format_string<Args...> format, Args&&... args) {
    if (indent_ > 0) {
      fmt::print(output_, "{:>{}}", "", indent_);
    }
    fmt::println(output_, format, std::forward<Args>(args)...);
  }

  void push_indent() { indent_ += 2; }

  void pop_indent() {
    if (indent_ >= 2) {
      indent_ -= 2;
    }
  }
};

[[nodiscard]]
inline auto generate(ast::typed_node* node) -> string {
  return generator{}.generate(node);
}
} // namespace zwang::c
