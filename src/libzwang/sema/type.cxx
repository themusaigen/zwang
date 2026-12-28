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

#include <sema/type.hh>

#include <core/macro.hh>

#include <fmt/base.h>

using namespace zwang;

[[nodiscard]]
auto zwang::to_string(const type* type) -> string {
  switch (type->kind()) {
  case type_kind::error:
    return "<error>";
  case type_kind::unit:
    return "void";
  case type_kind::label:
    return "label";
  case type_kind::ptr:
    return "ptr";
  case type_kind::boolean:
    return "bool";
  case type_kind::integer:
    return fmt::format(
        "{}{}", type->as_int()->is_signed ? 'i' : 'u', type->as_int()->bits);
  default:
    UNREACHABLE("to_string(const type*)");
  }
}
