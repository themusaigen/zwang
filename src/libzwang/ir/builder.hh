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

#include <ir/ir.hh>
#include <memory/ir_arena.hh>
#include <sema/type_table.hh>

#include <initializer_list>

namespace zwang::ir {
class builder {
public:
  struct loc_guard {
    builder* b;
    source_span prev;

    constexpr loc_guard(builder* b, source_span prev) noexcept
        : b(b)
        , prev(prev) {}
    constexpr ~loc_guard() noexcept {
      if (b != nullptr) {
        b->loc_ = prev;
      }
    }
    constexpr loc_guard(const loc_guard&) noexcept = delete;
    constexpr loc_guard(loc_guard&& other) noexcept
        : b(std::exchange(other.b, nullptr))
        , prev(other.prev) {}
    constexpr auto operator=(const loc_guard&) noexcept -> loc_guard& = delete;
    constexpr auto operator=(loc_guard&& other) noexcept -> loc_guard& {
      b = std::exchange(other.b, nullptr);
      prev = other.prev;
      return *this;
    }
  };

private:
  type_table* tt_{nullptr};
  basic_block* bb_{nullptr};
  source_span loc_{};

public:
  builder() = default;
  builder(type_table* tt)
      : tt_(tt) {}

  auto with_loc(source_span loc) noexcept -> loc_guard {
    return loc_guard{this, std::exchange(loc_, loc)};
  }

  void insert_at(basic_block* bb);

  [[nodiscard]]
  auto insert_point() const noexcept -> basic_block* {
    return bb_;
  }

  [[nodiscard]]
  static auto constant(i32 val) -> value*;

  [[nodiscard]]
  static auto func(symbol* sym = nullptr) -> function*;

  [[nodiscard]]
  auto block(function* fn = nullptr) -> basic_block*;

  auto alloc(type* ty, symbol* sym = nullptr) -> value*;
  auto load(value* ptr) -> value*;
  auto store(value* val, value* ptr) -> value*;
  auto add(value* lhs, value* rhs) -> value*;
  auto sub(value* lhs, value* rhs) -> value*;
  auto mul(value* lhs, value* rhs) -> value*;
  auto div(value* lhs, value* rhs) -> value*;
  auto icmp(icmp_predicate pred, value* lhs, value* rhs) -> value*;
  auto br(value* cond, value* then_br, value* else_br) -> value*;
  auto jmp(value* block) -> value*;
  auto ret(value* val = nullptr) -> value*;

private:
  template <typename T = instruction>
  [[nodiscard]]
  auto emit(value_kind kind, type* ty, std::initializer_list<value*> operands)
      -> T* {
    auto* ins = ir_arena::alloc<T>();
    ins->kind = kind;
    ins->type = ty;
    ins->loc = loc_;

    ins->operands =
        span<use>{ir_arena::alloc_array<use>(operands.size()), operands.size()};

    usz i{0};
    for (value* operand : operands) {
      ins->operands[i].parent = ins;
      ins->operands[i].set(operand);

      ++i;
    }

    if (bb_ != nullptr) {
      bb_->push_back(ins);
    }
    return ins;
  }
};
} // namespace zwang::ir
