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

#pragma once

#include <core/types/primitives.hh>
#include <core/types/string.hh>
#include <core/types/unordered_map.hh>
#include <ir/ir.hh>

namespace zwang::c {
class ir_generator {
private:
  u64 counter_{};
  u64 bb_counter_{};
  unordered_map<ir::value*, u64> values_{};
  unordered_map<ir::value*, u64> blocks_{};

public:
  [[nodiscard]]
  auto generate(ir::value* val) noexcept -> string;

private:
  [[nodiscard]]
  auto generate(ir::constant_integer* val) noexcept -> string;

  [[nodiscard]]
  auto generate(ir::alloca_instruction* ins) noexcept -> string;

  [[nodiscard]]
  auto generate(ir::load_instruction* ins) noexcept -> string;

  [[nodiscard]]
  auto generate(ir::store_instruction* ins) noexcept -> string;

  [[nodiscard]]
  auto generate(ir::add_instruction* ins) noexcept -> string;

  [[nodiscard]]
  auto generate(ir::sub_instruction* ins) noexcept -> string;

  [[nodiscard]]
  auto generate(ir::mul_instruction* ins) noexcept -> string;

  [[nodiscard]]
  auto generate(ir::div_instruction* ins) noexcept -> string;

  [[nodiscard]]
  auto generate(ir::ret_instruction* ins) noexcept -> string;

  [[nodiscard]]
  auto generate(ir::basic_block* block) noexcept -> string;

  [[nodiscard]]
  auto generate(ir::function* fn) noexcept -> string;

  [[nodiscard]]
  auto lookup(ir::value* val) noexcept -> string;

  auto id(ir::value* val) noexcept -> u64 {
    auto [it, was_inserted] = values_.try_emplace(val, counter_);
    if (was_inserted) {
      counter_++;
    }
    return it->second;
  }

  auto id(ir::basic_block* val) noexcept -> u64 {
    auto [it, was_inserted] = blocks_.try_emplace(val, bb_counter_);
    if (was_inserted) {
      bb_counter_++;
    }
    return it->second;
  }
};

[[nodiscard]]
inline auto generate(ir::value* node) -> string {
  return ir_generator{}.generate(node);
}
} // namespace zwang::c
