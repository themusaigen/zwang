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

#include <core/types/unordered_map.hh>

#include <ir/ir.hh>

namespace zwang::ir {
class printer {
private:
  u64 counter_{};
  u64 bb_counter_{};
  unordered_map<value*, u64> values_;
  unordered_map<value*, u64> blocks_;

public:
  [[nodiscard]]
  auto print(value* val) noexcept -> string;

private:
  [[nodiscard]]
  static auto print(constant_integer* val) noexcept -> string;

  [[nodiscard]]
  auto print(alloca_instruction* ins) noexcept -> string;

  [[nodiscard]]
  auto print(load_instruction* ins) noexcept -> string;

  [[nodiscard]]
  auto print(store_instruction* ins) noexcept -> string;

  [[nodiscard]]
  auto print(add_instruction* ins) noexcept -> string;

  [[nodiscard]]
  auto print(sub_instruction* ins) noexcept -> string;

  [[nodiscard]]
  auto print(mul_instruction* ins) noexcept -> string;

  [[nodiscard]]
  auto print(div_instruction* ins) noexcept -> string;

  [[nodiscard]]
  auto print(icmp_instruction* ins) noexcept -> string;

  [[nodiscard]]
  auto print(br_instruction* ins) noexcept -> string;

  [[nodiscard]]
  auto print(jmp_instruction* ins) noexcept -> string;

  [[nodiscard]]
  auto print(ret_instruction* ins) noexcept -> string;

  [[nodiscard]]
  auto print(basic_block* block) noexcept -> string;

  [[nodiscard]]
  auto print(function* fn) noexcept -> string;

  [[nodiscard]]
  auto lookup(value* val) noexcept -> string;

  auto id(value* val) noexcept -> u64 {
    auto [it, was_inserted] = values_.try_emplace(val, counter_);
    if (was_inserted) {
      counter_++;
    }
    return it->second;
  }

  auto bb_id(value* val) noexcept -> u64 {
    auto [it, was_inserted] =
        blocks_.try_emplace(static_cast<basic_block*>(val), bb_counter_);
    if (was_inserted) {
      bb_counter_++;
    }
    return it->second;
  }
};

[[nodiscard]]
inline auto to_string(value* value) -> string {
  printer printer{};
  return printer.print(value);
}
} // namespace zwang::ir
