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
  error_type_ = new_type();
  error_type_->info = monostate{};

  int32_type_ = new_type();
  int32_type_->info = type::integer{.bits = 32, .is_signed = true};
  int32_type_->size = 4;
  int32_type_->alignment = 4;
}

[[nodiscard]]
auto type_table::new_type() -> type* {
  return hir_arena::alloc<type>(type{.id = static_cast<u32>(next_id_++)});
}
