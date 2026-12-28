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

void builder::insert_at(basic_block* bb) { bb_ = bb; }

[[nodiscard]]
auto builder::constant(i32 val) -> value* {
  auto* c = ir_arena::alloc<constant_integer>();
  c->kind = value_kind::constant_integer;
  c->value = val;
  return c;
}

[[nodiscard]]
auto builder::func(symbol* sym) -> function* {
  auto* fun = ir_arena::alloc<function>(sym);
  fun->kind = value_kind::function;

  if (sym != nullptr) {
    fun->type = sym->type;
  }

  return fun;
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

auto builder::alloc(type* ty, symbol* sym) -> value* {
  auto* ins = emit<alloca_instruction>(value_kind::alloca, tt_->ptr(), {});
  ins->sym = sym;
  ins->allocated_type = ty;
  return ins;
}

auto builder::load(value* ptr) -> value* {
  return emit(
      value_kind::load, ptr->as<alloca_instruction>()->allocated_type, {ptr});
}

auto builder::store(value* val, value* ptr) -> value* {
  return emit(value_kind::store, tt_->unit(), {val, ptr});
}

auto builder::add(value* lhs, value* rhs) -> value* {
  return emit(value_kind::add, lhs->type, {lhs, rhs});
}

auto builder::sub(value* lhs, value* rhs) -> value* {
  return emit(value_kind::sub, lhs->type, {lhs, rhs});
}

auto builder::mul(value* lhs, value* rhs) -> value* {
  return emit(value_kind::mul, lhs->type, {lhs, rhs});
}

auto builder::div(value* lhs, value* rhs) -> value* {
  return emit(value_kind::div, lhs->type, {lhs, rhs});
}

auto builder::icmp(icmp_predicate pred, value* lhs, value* rhs) -> value* {
  auto* ins = emit<icmp_instruction>(value_kind::icmp, lhs->type, {lhs, rhs});
  ins->pred = pred;
  return ins;
}

auto builder::br(value* cond, value* then_br, value* else_br) -> value* {
  return emit(value_kind::br, tt_->unit(), {cond, then_br, else_br});
}

auto builder::jmp(value* block) -> value* {
  return emit(value_kind::jmp, tt_->unit(), {block});
}

auto builder::ret(value* val) -> value* {
  if (val != nullptr) {
    return emit(value_kind::ret, tt_->unit(), {val});
  }
  return emit(value_kind::ret, tt_->unit(), {});
}
