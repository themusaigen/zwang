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

#include <core/types/primitives.hh>
#include <core/types/span.hh>
#include <sema/type.hh>
#include <util/intrusive.hh>

namespace zwang::ir {
enum class value_kind : u8 {
  none,
  constant_integer,
  basic_block,
  function,

  instructions_begin,

  add = instructions_begin,
  sub,
  mul,
  div,
  ret,

  instructions_end
};

struct value;
struct constant;
struct user;
struct instruction;
class basic_block;
class function;
class module;

struct value {
  class type* type{nullptr};
  value_kind kind{};
};

struct constant : value {};
struct constant_integer : constant {
  i64 value{};
};

struct user : value {
  span<value*> operands{};
};

struct instruction : user, intrusive_node<instruction> {
  basic_block* bb{nullptr};
};

class basic_block : public value, public intrusive_node<basic_block> {
  friend class function;

private:
  function* parent_{nullptr};
  intrusive_list<instruction> instructions_{};

public:
  void push_back(instruction* ins);
  void insert_before(instruction* pos, instruction* ins);
  void remove(instruction* ins);

  [[nodiscard]]
  auto parent() const noexcept -> function* {
    return parent_;
  }

  [[nodiscard]]
  auto instructions() const noexcept -> const auto& {
    return instructions_;
  }

  [[nodiscard]]
  auto terminator() const noexcept -> instruction* {
    return instructions_.back();
  }
};

class function : public constant {
private:
  intrusive_list<basic_block> blocks_{};

public:
  void push_back(basic_block* block);
  void insert_before(basic_block* pos, basic_block* block);
  void remove(basic_block* block);

  [[nodiscard]]
  auto blocks() const noexcept -> const auto& {
    return blocks_;
  }

  [[nodiscard]]
  auto entry() const noexcept -> basic_block* {
    return blocks_.front();
  }
};

// TODO: multiple definitions => use module
class module {};
} // namespace zwang::ir
