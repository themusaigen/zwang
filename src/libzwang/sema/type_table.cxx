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

#include <sema/type_table.hh>

#include <memory/hir_arena.hh>

using namespace zwang;

type_table::type_table() {
  m_error_type = new_type();
  m_error_type->info = monostate{};

  m_int32_type = new_type();
  m_int32_type->info = type::integer{.bits = 32, .is_signed = true};
  m_int32_type->size = 4;
  m_int32_type->alignment = 4;
}

[[nodiscard]]
auto type_table::new_type() -> type* {
  return hir_arena::alloc<type>(type{.id = static_cast<u32>(m_next_id++)});
}
