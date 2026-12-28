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

#include <core/macro.hh>
#include <core/match.hh>
#include <core/types/primitives.hh>
#include <core/types/span.hh>
#include <core/types/string.hh>
#include <sema/symbol.hh>
#include <sema/type.hh>
#include <source/span.hh>
#include <util/intrusive.hh>

#include <iterator>

namespace zwang::ir {
enum class value_kind : u8 {
  none = 0,
  constant_integer,
  basic_block,
  function,

  alloca,
  load,
  store,

  add,
  sub,
  mul,
  div,
  icmp,
  br,
  jmp,
  ret,
};

enum class icmp_predicate : u8 {
  eq,  // ==
  ne,  // !=
  slt, // <  (signed)
  sle, // <= (signed)
  sgt, // >  (signed)
  sge, // >= (signed)
  ult, // <  (unsigned)
  ule, // <= (unsigned)
  ugt, // >  (unsigned)
  uge, // >= (unsigned)
};

struct value;
struct constant;
struct use;
struct user;
struct instruction;
class basic_block;
class function;
class module;

struct use {
  struct range {
    struct iterator {
      using iterator_category = std::forward_iterator_tag;
      using value_type = use*;
      using difference_type = std::ptrdiff_t;

      use* current{nullptr};
      use* next{nullptr};

      iterator(use* u) noexcept
          : current(u)
          , next(u != nullptr ? u->next : nullptr) {}

      [[nodiscard]]
      auto operator*() const noexcept -> use* {
        return current;
      }

      auto operator++() noexcept -> iterator& {
        current = next;
        next = current != nullptr ? current->next : nullptr;
        return *this;
      }

      [[nodiscard]]
      auto operator==(const iterator& other) const noexcept -> bool {
        return current == other.current;
      }

      [[nodiscard]]
      auto operator!=(const iterator& other) const noexcept -> bool {
        return current != other.current;
      }
    };

    use* head{nullptr};

    [[nodiscard]]
    constexpr auto begin() const noexcept -> iterator {
      return iterator{head};
    }
    [[nodiscard]]
    constexpr static auto end() noexcept -> iterator {
      return iterator{nullptr};
    }
  };

  value* val{nullptr};
  user* parent{nullptr};
  use* next{nullptr};
  use* prev{nullptr};

  void set(value* new_val) noexcept;
};

struct value {
  struct type* type{nullptr};
  value_kind kind{};
  use* uses{nullptr};

  template <typename T>
  [[nodiscard]]
  auto as() const noexcept -> T* {
    return static_cast<const T*>(this);
  }

  template <typename T>
  [[nodiscard]]
  auto as() noexcept -> T* {
    return static_cast<T*>(this);
  }

  [[nodiscard]]
  auto has_uses() const noexcept -> bool {
    return uses != nullptr;
  }

  [[nodiscard]]
  auto all_uses() const noexcept -> use::range {
    return {uses};
  };

  [[nodiscard]]
  auto count_uses() const noexcept -> usz;

  void replace_all_uses_with(value* new_val) noexcept;
};

struct constant : value {};
struct constant_integer : constant {
  i32 value{};
};

struct user : value {
  span<use> operands;

  [[nodiscard]]
  auto operand(size_t idx) const noexcept -> value*;
  void set_operand(size_t idx, value* new_val) const noexcept;
};

struct instruction : user, intrusive_node<instruction> {
  basic_block* bb{nullptr};
  source_span loc{};
};

struct add_instruction : instruction {};
struct sub_instruction : instruction {};
struct mul_instruction : instruction {};
struct div_instruction : instruction {};
struct icmp_instruction : instruction {
  icmp_predicate pred{};
};
struct ret_instruction : instruction {};
struct br_instruction : instruction {};
struct jmp_instruction : instruction {};
struct alloca_instruction : instruction {
  struct type* allocated_type{nullptr};
  struct symbol* sym{nullptr};
};
struct load_instruction : instruction {};
struct store_instruction : instruction {};

class basic_block : public value, public intrusive_node<basic_block> {
  friend class function;

private:
  function* parent_{nullptr};
  intrusive_list<instruction> instructions_{};

public:
  void push_back(instruction* ins);
  void insert_before(instruction* pos, instruction* ins);
  void remove(instruction* ins);
  void erase(instruction* ins);

  [[nodiscard]]
  auto parent() const noexcept -> function* {
    return parent_;
  }

  [[nodiscard]]
  auto instructions() const noexcept -> const auto& {
    return instructions_;
  }

  [[nodiscard]]
  auto terminator() const noexcept -> instruction*;

  [[nodiscard]]
  auto is_terminated() const noexcept -> bool;
};

class function : public constant {
public:
  source_span loc{};

private:
  symbol* symbol_{nullptr};
  intrusive_list<basic_block> blocks_{};

public:
  function() = default;
  function(symbol* sym)
      : symbol_(sym) {}

  void push_back(basic_block* block);
  void insert_before(basic_block* pos, basic_block* block);
  void remove(basic_block* block);
  void erase(basic_block* block);

  [[nodiscard]]
  auto sym() const noexcept -> symbol* {
    return symbol_;
  }

  void set_sym(symbol* sym) noexcept { symbol_ = sym; }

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

[[nodiscard]]
inline auto is_terminator(value_kind kind) noexcept -> bool {
  switch (kind) {
  case value_kind::ret:
  [[fallthrough]]
  case value_kind::br:
  [[fallthrough]]
  case value_kind::jmp:
    return true;
  default:
    return false;
  }
}

template <typename F>
[[nodiscard]]
auto visit(value* val, F&& visitor) {
  ASSERT(val != nullptr);

#define ZWANG_HANDLE_CASE(Kind, Type)                                          \
  case Kind:                                                                   \
    return std::forward<F>(visitor)(val->as<Type>())

  switch (val->kind) {
    ZWANG_HANDLE_CASE(value_kind::constant_integer, constant_integer);
    ZWANG_HANDLE_CASE(value_kind::basic_block, basic_block);
    ZWANG_HANDLE_CASE(value_kind::alloca, alloca_instruction);
    ZWANG_HANDLE_CASE(value_kind::load, load_instruction);
    ZWANG_HANDLE_CASE(value_kind::store, store_instruction);
    ZWANG_HANDLE_CASE(value_kind::add, add_instruction);
    ZWANG_HANDLE_CASE(value_kind::sub, sub_instruction);
    ZWANG_HANDLE_CASE(value_kind::mul, mul_instruction);
    ZWANG_HANDLE_CASE(value_kind::div, div_instruction);
    ZWANG_HANDLE_CASE(value_kind::icmp, icmp_instruction);
    ZWANG_HANDLE_CASE(value_kind::br, br_instruction);
    ZWANG_HANDLE_CASE(value_kind::jmp, jmp_instruction);
    ZWANG_HANDLE_CASE(value_kind::ret, ret_instruction);
    ZWANG_HANDLE_CASE(value_kind::function, function);
  default:
    UNREACHABLE("visit(value*, F&&)");
  }

#undef ZWANG_HANDLE_CASE
}

template <typename... Fs>
[[nodiscard]]
auto visit(value* val, Fs&&... visitors) {
  return visit(val, match{std::forward<Fs>(visitors)...});
}

[[nodiscard]]
auto to_string(icmp_predicate pred) noexcept -> string_view;

[[nodiscard]]
auto to_operator(icmp_predicate pred) noexcept -> string_view;

} // namespace zwang::ir
