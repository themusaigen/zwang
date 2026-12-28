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

#include <ir/visitors/printer.hh>

#include <fmt/base.h>

using namespace zwang;
using namespace zwang::ir;

[[nodiscard]]
auto printer::print(value* val) noexcept -> string {
  return visit(
      val,
      [](constant_integer* val) -> string { return print(val); },
      [this](auto* val) -> string { return this->print(val); });
}

[[nodiscard]]
auto printer::print(constant_integer* val) noexcept -> string {
  return std::to_string(val->value);
}

[[nodiscard]]
auto printer::print(alloca_instruction* ins) noexcept -> string {
  return fmt::format(
      "  {} = alloca {}", lookup(ins), to_string(ins->allocated_type));
}

[[nodiscard]]
auto printer::print(load_instruction* ins) noexcept -> string {
  return fmt::format("  {} = load {}, {} {}",
                     lookup(ins),
                     to_string(ins->type),
                     to_string(ins->operand(0)->type),
                     lookup(ins->operand(0)));
}

[[nodiscard]]
auto printer::print(store_instruction* ins) noexcept -> string {
  return fmt::format("  store {} {}, {} {}",
                     to_string(ins->operand(0)->type),
                     lookup(ins->operand(0)),
                     to_string(ins->operand(1)->type),
                     lookup(ins->operand(1)));
}

[[nodiscard]]
auto printer::print(add_instruction* ins) noexcept -> string {
  return fmt::format("  {} = add {} {}, {}",
                     lookup(ins),
                     to_string(ins->type),
                     lookup(ins->operand(0)),
                     lookup(ins->operand(1)));
}

[[nodiscard]]
auto printer::print(sub_instruction* ins) noexcept -> string {
  return fmt::format("  {} = sub {} {}, {}",
                     lookup(ins),
                     to_string(ins->type),
                     lookup(ins->operand(0)),
                     lookup(ins->operand(1)));
}

[[nodiscard]]
auto printer::print(mul_instruction* ins) noexcept -> string {
  return fmt::format("  {} = mul {} {}, {}",
                     lookup(ins),
                     to_string(ins->type),
                     lookup(ins->operand(0)),
                     lookup(ins->operand(1)));
}

[[nodiscard]]
auto printer::print(div_instruction* ins) noexcept -> string {
  return fmt::format("  {} = div {} {}, {}",
                     lookup(ins),
                     to_string(ins->type),
                     lookup(ins->operand(0)),
                     lookup(ins->operand(1)));
}

[[nodiscard]]
auto printer::print(icmp_instruction* ins) noexcept -> string {
  return fmt::format("  {} = icmp {} {} {}, {}",
                     lookup(ins),
                     to_string(ins->pred),
                     to_string(ins->type),
                     lookup(ins->operand(0)),
                     lookup(ins->operand(1)));
}

[[nodiscard]]
auto printer::print(br_instruction* ins) noexcept -> string {
  return fmt::format("  br {}, bb{}, bb{}",
                     lookup(ins->operand(0)),
                     bb_id(ins->operand(1)),
                     bb_id(ins->operand(2)));
}

[[nodiscard]]
auto printer::print(jmp_instruction* ins) noexcept -> string {
  return fmt::format("  jmp bb{}", bb_id(ins->operand(0)));
}

[[nodiscard]]
auto printer::print(ret_instruction* ins) noexcept -> string {
  if (ins->operands.empty()) {
    return fmt::format("  ret");
  }

  return fmt::format(
      "  ret {} {}", to_string(ins->operand(0)->type), lookup(ins->operand(0)));
}

[[nodiscard]]
auto printer::print(basic_block* block) noexcept -> string {
  string output;
  output += fmt::format("bb{}:\n", bb_id(block));

  for (auto* ins : block->instructions()) {
    output += print(ins) + '\n';
  }
  return output;
}

[[nodiscard]]
auto printer::print(function* fn) noexcept -> string {
  counter_ = bb_counter_ = 0;
  values_.clear();
  blocks_.clear();

  string output;
  output += fmt::format("define i32 @{}() {{\n", fn->sym()->name);

  for (auto* block : fn->blocks()) {
    bb_id(block);
  }

  for (auto* block : fn->blocks()) {
    output += print(block);
  }

  output += "}\n";
  return output;
}

[[nodiscard]]
auto printer::lookup(value* val) noexcept -> string {
  if (val->kind == value_kind::constant_integer) {
    return print(val);
  }

  if (val->kind == value_kind::alloca) {
    auto* alloc = val->as<alloca_instruction>();
    if (alloc->sym != nullptr) {
      return fmt::format("%{}", alloc->sym->name);
    }
  }

  return fmt::format("%{}", id(val));
}
