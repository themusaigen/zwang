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

#include <ast/ast.hh>

#include <core/macro.hh>

using namespace zwang;

[[nodiscard]]
auto ast::to_string(operation_kind kind) -> string_view {
  switch (kind) {
  case operation_kind::none:
    return "<none>";
  case operation_kind::add:
    return "add";
  case operation_kind::sub:
    return "sub";
  case operation_kind::mul:
    return "mul";
  case operation_kind::div:
    return "div";
  case operation_kind::eqeq:
    return "equals";
  default:
    UNREACHABLE("to_string(operation_kind)");
  }
}

[[nodiscard]]
auto ast::to_operator(operation_kind kind) -> string_view {
  switch (kind) {
  case operation_kind::add:
    return "+";
  case operation_kind::sub:
    return "-";
  case operation_kind::mul:
    return "*";
  case operation_kind::div:
    return "/";
  case operation_kind::eqeq:
    return "==";
  default:
    UNREACHABLE("to_operator(operation_kind)");
  }
}

[[nodiscard]]
auto ast::to_operation_kind(token_kind kind) -> operation_kind {
  switch (kind) {
  case token_kind::plus:
    return operation_kind::add;
  case token_kind::minus:
    return operation_kind::sub;
  case token_kind::asterisk:
    return operation_kind::mul;
  case token_kind::slash:
    return operation_kind::div;
  case token_kind::eqeq:
    return operation_kind::eqeq;
  default:
    UNREACHABLE("to_operation_kind(token_kind)");
  }
}
