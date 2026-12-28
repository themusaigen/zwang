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

#include <codegen/c/generator.hh>
#include <core/match.hh>
#include <core/types/array.hh>

#include <fmt/base.h>

#include <algorithm>

using namespace zwang;
using namespace zwang::ir;
using namespace zwang::c;

/**
 * TODO: ALL OF THIS IR STUFF IS A HUGE MESS, BEAUTIFY IT LATER
 *
 * TODO: better packing in IR structures
 * TODO: beautier implementation
 */

[[nodiscard]]
auto ir_generator::generate(value* val) noexcept -> string {
  return visit(
      val,
      [](constant_integer* val) -> string { return generate(val); },
      [this](basic_block* bb) -> string { return generate(bb); },
      [this](auto* node) -> string { return generate(node); });
}

[[nodiscard]]
auto ir_generator::generate(constant_integer* val) noexcept -> string {
  return std::to_string(val->value);
}

[[nodiscard]]
auto ir_generator::generate(alloca_instruction* ins) noexcept -> string {
  return fmt::format("  int {};", lookup(ins));
}

[[nodiscard]]
auto ir_generator::generate(load_instruction* ins) noexcept -> string {
  return fmt::format("  int {} = {};", lookup(ins), lookup(ins->operand(0)));
}

[[nodiscard]]
auto ir_generator::generate(store_instruction* ins) noexcept -> string {
  return fmt::format(
      "  {} = {};", lookup(ins->operand(1)), lookup(ins->operand(0)));
}

[[nodiscard]]
auto ir_generator::generate(add_instruction* ins) noexcept -> string {
  return fmt::format("  int {} = {} + {};",
                     lookup(ins),
                     lookup(ins->operand(0)),
                     lookup(ins->operand(1)));
}

[[nodiscard]]
auto ir_generator::generate(sub_instruction* ins) noexcept -> string {
  return fmt::format("  int {} = {} - {};",
                     lookup(ins),
                     lookup(ins->operand(0)),
                     lookup(ins->operand(1)));
}

[[nodiscard]]
auto ir_generator::generate(mul_instruction* ins) noexcept -> string {
  return fmt::format("  int {} = {} * {};",
                     lookup(ins),
                     lookup(ins->operand(0)),
                     lookup(ins->operand(1)));
}

[[nodiscard]]
auto ir_generator::generate(div_instruction* ins) noexcept -> string {
  return fmt::format("  int {} = {} / {};",
                     lookup(ins),
                     lookup(ins->operand(0)),
                     lookup(ins->operand(1)));
}

[[nodiscard]]
auto ir_generator::generate(icmp_instruction* ins) noexcept -> string {
  return fmt::format("  int {} = {} {} {};",
                     lookup(ins),
                     lookup(ins->operand(0)),
                     to_operator(ins->pred),
                     lookup(ins->operand(1)));
}

[[nodiscard]]
auto ir_generator::generate(br_instruction* ins) noexcept -> string {
  string output;
  output += fmt::format("  if ({}) {{\n", lookup(ins->operand(0)));
  output += fmt::format("    goto bb{};\n", bb_id(ins->operand(1)));
  output += fmt::format("  }} else {{\n");
  output += fmt::format("    goto bb{};\n", bb_id(ins->operand(2)));
  output += fmt::format("  }}");
  return output;
}

[[nodiscard]]
auto ir_generator::generate(jmp_instruction* ins) noexcept -> string {
  return fmt::format("  goto bb{};", bb_id(ins->operand(0)));
}

[[nodiscard]]
auto ir_generator::generate(ret_instruction* ins) noexcept -> string {
  if (ins->operands.empty()) {
    return fmt::format("  return;");
  }

  return fmt::format("  return {};", lookup(ins->operand(0)));
}

[[nodiscard]]
auto ir_generator::generate(basic_block* block) noexcept -> string {
  string output;
  output += fmt::format("bb{}:\n", bb_id(block));

  for (auto* ins : block->instructions()) {
    output += generate(ins) + '\n';
  }
  return output;
}

[[nodiscard]]
auto ir_generator::generate(function* fn) noexcept -> string {
  counter_ = bb_counter_ = 0;
  values_.clear();
  blocks_.clear();
  name_map_.clear();
  used_names_.clear();

  for (basic_block* block : fn->blocks()) {
    for (instruction* ins : block->instructions()) {
      if (ins->kind == value_kind::alloca) {
        [[maybe_unused]] auto _ = make_name(ins);
      }
    }
  }

  string output;
  output += fmt::format("int {}() {{\n", fn->sym()->name);

  for (auto* block : fn->blocks()) {
    bb_id(block);
  }

  for (auto* block : fn->blocks()) {
    output += generate(block);
  }

  output += "}\n";
  return output;
}

auto ir_generator::escape_c_keywords(string name) noexcept -> string {
  static constexpr array<string_view, 62> keywords = {
      "_Alignas",      "_Alignof",
      "_Atomic",       "_BitInt",
      "_Bool",         "_Complex",
      "_Decimal128",   "_Decimal32",
      "_Decimal64",    "_Generic",
      "_Imaginary",    "_Noreturn",
      "_Pragma",       "_Static_assert",
      "_Thread_local", "alignas",
      "alignof",       "asm",
      "auto",          "bool",
      "break",         "case",
      "char",          "const",
      "constexpr",     "continue",
      "default",       "do",
      "double",        "else",
      "enum",          "extern",
      "false",         "float",
      "for",           "fortran",
      "goto",          "if",
      "inline",        "int",
      "long",          "nullptr",
      "register",      "restrict",
      "return",        "short",
      "signed",        "sizeof",
      "static",        "static_assert",
      "struct",        "switch",
      "thread_local",  "true",
      "typedef",       "typeof",
      "typeof_unqual", "union",
      "unsigned",      "void",
      "volatile",      "while"};

  static_assert(std::ranges::is_sorted(keywords));

  if (std::ranges::binary_search(keywords, name)) {
    name += '_';
  }

  return name;
}

auto ir_generator::make_name(value* val) noexcept -> string {
  if (auto it = name_map_.find(val); it != name_map_.end()) {
    return it->second;
  }

  string base{};
  if (val->kind == value_kind::alloca) {
    auto* alloc = val->as<alloca_instruction>();
    if (alloc->sym != nullptr) {
      base = escape_c_keywords(string{alloc->sym->name});
    }
  }

  if (base.empty()) {
    base = fmt::format("v{}", id(val));
  }

  string name{base};
  if (!used_names_.insert(name).second) {
    /**
     * If the user has taken the name X, then he either:
     * 1. Doesn’t know what to call the variable.
     * 2. Is trying to break the compiler.
     * In any case, we must escape the name of the variable.
     */
    for (u32 i = 0;; i++) {
      name = fmt::format("{}_{}", base, i);
      if (used_names_.insert(name).second) {
        break;
      }
    }
  }

  name_map_.emplace(val, name);
  return name;
}

[[nodiscard]]
auto ir_generator::lookup(value* val) noexcept -> string {
  if (val->kind == value_kind::constant_integer) {
    return generate(val);
  }

  return make_name(val);
}
