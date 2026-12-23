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
  return visit(val, [this](auto* val) { return process(val); });
}

[[nodiscard]]
auto printer::process(constant_integer* val) noexcept -> string {
  return std::to_string(val->value);
}

[[nodiscard]]
auto printer::process(add_instruction* ins) noexcept -> string {
  return fmt::format("  %{} = add {} {}, {}",
                     id(ins),
                     to_string(ins->type),
                     lookup(ins->operands[0]),
                     lookup(ins->operands[1]));
}

[[nodiscard]]
auto printer::process(sub_instruction* ins) noexcept -> string {
  return fmt::format("  %{} = sub {} {}, {}",
                     id(ins),
                     to_string(ins->type),
                     lookup(ins->operands[0]),
                     lookup(ins->operands[1]));
}

[[nodiscard]]
auto printer::process(mul_instruction* ins) noexcept -> string {
  return fmt::format("  %{} = mul {} {}, {}",
                     id(ins),
                     to_string(ins->type),
                     lookup(ins->operands[0]),
                     lookup(ins->operands[1]));
}

[[nodiscard]]
auto printer::process(div_instruction* ins) noexcept -> string {
  return fmt::format("  %{} = div {} {}, {}",
                     id(ins),
                     to_string(ins->type),
                     lookup(ins->operands[0]),
                     lookup(ins->operands[1]));
}

[[nodiscard]]
auto printer::process(ret_instruction* ins) noexcept -> string {
  if (ins->operands.empty()) {
    return fmt::format("  ret");
  } else {
    return fmt::format("  ret {} {}",
                       to_string(ins->operands[0]->type),
                       lookup(ins->operands[0]));
  }
}

[[nodiscard]]
auto printer::process(basic_block* block) noexcept -> string {
  string output;
  output += fmt::format("bb{}:\n", id(block));

  for (auto* ins : block->instructions()) {
    output += print(ins) + '\n';
  }
  return output;
}

[[nodiscard]]
auto printer::process(function* fn) noexcept -> string {
  counter_ = bb_counter_ = 0;
  values_.clear();
  blocks_.clear();

  string output;
  output += fmt::format("define i32 @{}() {{\n", fn->sym()->name);

  for (auto* block : fn->blocks()) {
    id(block);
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

  return fmt::format("%{}", id(val));
}
