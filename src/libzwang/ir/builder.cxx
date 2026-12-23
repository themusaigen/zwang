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

#include <ir/builder.hh>

#include <core/macro.hh>
#include <memory/ir_arena.hh>

using namespace zwang;
using namespace zwang::ir;

void builder::insert_at(basic_block* bb) {
  ASSERT(bb != nullptr);

  bb_ = bb;
}

[[nodiscard]]
auto builder::emit(value_kind kind,
                   type* ty,
                   std::initializer_list<value*> operands) -> instruction* {
  ASSERT(bb_ != nullptr);

  auto* ins = ir_arena::alloc<instruction>();
  ins->kind = kind;
  ins->type = ty;
  ins->operands = ir_arena::alloc_span(operands);

  bb_->push_back(ins);
  return ins;
}

[[nodiscard]]
auto builder::block(function* fn) -> basic_block* {
  auto* bb = ir_arena::alloc<basic_block>();
  bb->kind = value_kind::basic_block;
  bb->type = tt_->label();
  if (fn != nullptr) {
    fn->push_back(bb);
  }
  return bb;
}

[[nodiscard]]
auto builder::add(value* lhs, value* rhs) -> value* {
  return emit(value_kind::add, lhs->type, {lhs, rhs});
}

[[nodiscard]]
auto builder::sub(value* lhs, value* rhs) -> value* {
  return emit(value_kind::sub, lhs->type, {lhs, rhs});
}

[[nodiscard]]
auto builder::mul(value* lhs, value* rhs) -> value* {
  return emit(value_kind::mul, lhs->type, {lhs, rhs});
}

[[nodiscard]]
auto builder::div(value* lhs, value* rhs) -> value* {
  return emit(value_kind::div, lhs->type, {lhs, rhs});
}

[[nodiscard]]
auto builder::ret(value* val) -> value* {
  if (val != nullptr) {
    return emit(value_kind::ret, tt_->unit(), {val});
  }
  return emit(value_kind::ret, tt_->unit(), {});
}
