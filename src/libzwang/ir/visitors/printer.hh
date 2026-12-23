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
  unordered_map<value*, u64> values_{};
  unordered_map<value*, u64> blocks_{};

public:
  [[nodiscard]]
  auto print(value* val) noexcept -> string;

private:
  [[nodiscard]]
  auto process(constant_integer* val) noexcept -> string;

  [[nodiscard]]
  auto process(add_instruction* ins) noexcept -> string;

  [[nodiscard]]
  auto process(sub_instruction* ins) noexcept -> string;

  [[nodiscard]]
  auto process(mul_instruction* ins) noexcept -> string;

  [[nodiscard]]
  auto process(div_instruction* ins) noexcept -> string;

  [[nodiscard]]
  auto process(ret_instruction* ins) noexcept -> string;

  [[nodiscard]]
  auto process(basic_block* block) noexcept -> string;

  [[nodiscard]]
  auto process(function* fn) noexcept -> string;

  [[nodiscard]]
  auto lookup(value* val) noexcept -> string;

  [[nodiscard]]
  auto id(value* val) noexcept -> u64 {
    auto [it, was_inserted] = values_.try_emplace(val, counter_);
    if (was_inserted) {
      counter_++;
    }
    return it->second;
  }

  [[nodiscard]]
  auto id(basic_block* val) noexcept -> u64 {
    auto [it, was_inserted] = blocks_.try_emplace(val, bb_counter_);
    if (was_inserted) {
      bb_counter_++;
    }
    return it->second;
  }
};

[[nodiscard]]
inline auto to_string(value* value) -> string {
  return printer{}.print(value);
}
} // namespace zwang::ir
