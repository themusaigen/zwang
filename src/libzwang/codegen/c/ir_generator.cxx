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

#include <codegen/c/ir_generator.hh>

#include <fmt/base.h>

using namespace zwang;
using namespace zwang::ir;
using namespace zwang::c;

[[nodiscard]]
auto ir_generator::generate(value* val) noexcept -> string {
  return visit(val, [this](auto* val) { return process(val); });
}

[[nodiscard]]
auto ir_generator::process(constant_integer* val) noexcept -> string {
  return std::to_string(val->value);
}

[[nodiscard]]
auto ir_generator::process(add_instruction* ins) noexcept -> string {
  return fmt::format("  int v{} = {} + {};",
                     id(ins),
                     lookup(ins->operands[0]),
                     lookup(ins->operands[1]));
}

[[nodiscard]]
auto ir_generator::process(sub_instruction* ins) noexcept -> string {
  return fmt::format("  int v{} = {} - {};",
                     id(ins),
                     lookup(ins->operands[0]),
                     lookup(ins->operands[1]));
}

[[nodiscard]]
auto ir_generator::process(mul_instruction* ins) noexcept -> string {
  return fmt::format("  int v{} = {} * {};",
                     id(ins),
                     lookup(ins->operands[0]),
                     lookup(ins->operands[1]));
}

[[nodiscard]]
auto ir_generator::process(div_instruction* ins) noexcept -> string {
  return fmt::format("  int v{} = {} / {};",
                     id(ins),
                     lookup(ins->operands[0]),
                     lookup(ins->operands[1]));
}

[[nodiscard]]
auto ir_generator::process(ret_instruction* ins) noexcept -> string {
  if (ins->operands.empty()) {
    return fmt::format("  return;");
  } else {
    return fmt::format("  return {};", lookup(ins->operands[0]));
  }
}

[[nodiscard]]
auto ir_generator::process(basic_block* block) noexcept -> string {
  string output;
  output += fmt::format("bb{}:\n", id(block));

  for (auto* ins : block->instructions()) {
    output += generate(ins) + '\n';
  }
  return output;
}

[[nodiscard]]
auto ir_generator::process(function* fn) noexcept -> string {
  counter_ = bb_counter_ = 0;
  values_.clear();
  blocks_.clear();

  string output;
  output += fmt::format("int {}() {{\n", fn->sym()->name);

  for (auto* block : fn->blocks()) {
    id(block);
  }

  for (auto* block : fn->blocks()) {
    output += generate(block);
  }

  output += "}\n";
  return output;
}

[[nodiscard]]
auto ir_generator::lookup(value* val) noexcept -> string {
  if (val->kind == value_kind::constant_integer) {
    return generate(val);
  }

  return fmt::format("v{}", id(val));
}
