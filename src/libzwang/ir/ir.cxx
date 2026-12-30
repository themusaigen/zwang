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

#include <ir/ir.hh>

#include <core/macro.hh>

using namespace zwang;
using namespace zwang::ir;

void use::set(value* new_val) noexcept {
  if (val == new_val) {
    return;
  }

  if (val != nullptr) {
    if (prev != nullptr) {
      prev->next = next;
    } else {
      val->uses = next;
    }

    if (next != nullptr) {
      next->prev = prev;
    }
  }

  val = new_val;
  prev = nullptr;
  if (new_val != nullptr) {
    next = new_val->uses;
    if (new_val->uses != nullptr) {
      new_val->uses->prev = this;
    }
    new_val->uses = this;
  } else {
    next = nullptr;
  }
}

auto value::count_uses() const noexcept -> usz {
  usz count{0};
  for ([[maybe_unused]] const auto* user : all_uses()) {
    ++count;
  }
  return count;
}

void value::replace_all_uses_with(value* new_val) noexcept {
  ASSERT(new_val != this, "trying to replace value with itself");
  for (auto* user : all_uses()) {
    user->set(new_val);
  }
}

[[nodiscard]]
auto user::operand(size_t idx) const noexcept -> value* {
  ASSERT(idx < operands.size());
  return operands[idx].val;
}

void user::set_operand(size_t idx, value* new_val) const noexcept {
  ASSERT(idx < operands.size());
  operands[idx].set(new_val);
}

void basic_block::push_back(instruction* ins) {
  ASSERT(ins != nullptr);
  ins->bb = this;
  instructions_.push_back(ins);
}

void basic_block::insert_before(instruction* pos, instruction* ins) {
  ASSERT(pos != nullptr);
  ASSERT(ins != nullptr);
  ins->bb = this;
  instructions_.insert_before(pos, ins);
}

void basic_block::remove(instruction* ins) {
  ASSERT(ins != nullptr);
  ASSERT(ins->bb == this);
  ins->bb = nullptr;
  instructions_.remove(ins);
}

void basic_block::erase(instruction* ins) {
  ASSERT(ins != nullptr);
  ASSERT(ins->bb == this);
  ASSERT(!ins->has_uses(),
         "trying to erase instruction while it still has uses");

  for (auto& op : ins->operands) {
    op.set(nullptr);
  }

  remove(ins);
}

[[nodiscard]]
auto basic_block::terminator() const noexcept -> instruction* {
  auto* tail = instructions_.back();
  if (tail == nullptr) {
    return nullptr;
  }

  return is_terminator(tail->kind) ? tail : nullptr;
}

[[nodiscard]]
auto basic_block::is_terminated() const noexcept -> bool {
  if (instructions_.empty()) {
    return false;
  }

  return is_terminator(instructions_.back()->kind);
}

void function::push_back(basic_block* block) {
  ASSERT(block != nullptr);
  block->parent_ = this;
  blocks_.push_back(block);
}

void function::insert_before(basic_block* pos, basic_block* block) {
  ASSERT(pos != nullptr);
  ASSERT(block != nullptr);
  block->parent_ = this;
  blocks_.insert_before(pos, block);
}

void function::remove(basic_block* block) {
  ASSERT(block != nullptr);
  ASSERT(block->parent_ == this);
  block->parent_ = nullptr;
  blocks_.remove(block);
}

void function::erase(basic_block* block) {
  ASSERT(block != nullptr);
  ASSERT(block->parent_ == this);
  ASSERT(!block->has_uses(),
         "trying to erase basic block while it still has predecessors");

  for (auto* ins : block->instructions()) {
    for (auto& op : ins->operands) {
      op.set(nullptr);
    }
  }

  while (!block->instructions().empty()) {
    auto* ins = block->instructions().back();
    block->remove(ins);
  }

  remove(block);
}

auto ir::to_string(icmp_predicate pred) noexcept -> string_view {
  switch (pred) {
  case icmp_predicate::eq:
    return "eq";
  case icmp_predicate::ne:
    return "ne";
  case icmp_predicate::slt:
    return "slt";
  case icmp_predicate::sle:
    return "sle";
  case icmp_predicate::sgt:
    return "sgt";
  case icmp_predicate::sge:
    return "sge";
  case icmp_predicate::ult:
    return "ult";
  case icmp_predicate::ule:
    return "ule";
  case icmp_predicate::ugt:
    return "ugt";
  case icmp_predicate::uge:
    return "uge";
  default:
    UNREACHABLE("to_string(icmp_predicate)");
  }
}

[[nodiscard]]
auto ir::to_operator(icmp_predicate pred) noexcept -> string_view {
  switch (pred) {
  case icmp_predicate::eq:
    return "==";
  case icmp_predicate::ne:
    return "!=";
  case icmp_predicate::slt:
    return "<";
  case icmp_predicate::sle:
    return "<=";
  case icmp_predicate::sgt:
    return ">";
  case icmp_predicate::sge:
    return ">=";
  case icmp_predicate::ult:
    return "<";
  case icmp_predicate::ule:
    return "<=";
  case icmp_predicate::ugt:
    return ">";
  case icmp_predicate::uge:
    return ">=";
  default:
    UNREACHABLE("to_operator(icmp_predicate)");
  }
}
