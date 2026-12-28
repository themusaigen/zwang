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

#include <memory/arena.hh>

using namespace zwang;

type_table::type_table()
    : error_type_(new_type())
    , unit_type_(new_type())
    , label_type_(new_type())
    , ptr_type_(new_type())
    , int32_type_(new_type())
    , true_type_(new_type())
    , false_type_(new_type()) {
  error_type_->info = type::error{};
  unit_type_->info = type::unit{};
  label_type_->info = type::label{};
  ptr_type_->info = type::ptr{};

  int32_type_->info = type::integer{.bits = 32, .is_signed = true};
  int32_type_->size = 4;
  int32_type_->alignment = 4;

  true_type_->info = type::boolean{.value = true};
  true_type_->size = 1;
  true_type_->alignment = 1;

  false_type_->info = type::boolean{.value = false};
  false_type_->size = 1;
  false_type_->alignment = 1;
}

[[nodiscard]]
auto type_table::new_type() -> type* {
  return arena::alloc<type>(
      type{.info = {}, .id = static_cast<u32>(next_id_++)});
}
