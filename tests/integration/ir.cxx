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

#include <doctest.h>

#include <core/types/span.hh>
#include <ir/builder.hh>
#include <ir/ir.hh>
#include <sema/type.hh>
#include <sema/type_table.hh>

#include <algorithm>
#include <vector>

using namespace zwang;
using namespace zwang::ir;

TEST_CASE("[ir][value][uses][base]") {
  type_table tt{};
  builder builder{&tt};

  auto* c1 = builder.constant(0);
  auto* c2 = builder.constant(1);

  CHECK_FALSE(c1->has_uses());
  CHECK_FALSE(c2->has_uses());

  auto* i1 = builder.add(c1, c2);
  auto* i2 = builder.sub(c1, c2);
  auto* i3 = builder.mul(c1, c2);

  CHECK(c1->has_uses());
  CHECK(c2->has_uses());

  for (auto* u : c1->all_uses()) {
    CHECK(u->val == c1);
  }

  for (auto* u : c2->all_uses()) {
    CHECK(u->val == c2);
  }

  CHECK(c1->uses->parent == i3);
  CHECK(c1->uses->next->parent == i2);
  CHECK(c1->uses->next->next->parent == i1);
  CHECK(c2->uses->parent == i3);
  CHECK(c2->uses->next->parent == i2);
  CHECK(c2->uses->next->next->parent == i1);
}

TEST_CASE("[ir][value][uses][duplicate]") {
  type_table tt{};
  builder builder{&tt};

  auto* c1 = builder.constant(0);
  auto* i1 = builder.add(c1, c1)->as<instruction>();

  CHECK(c1->count_uses() == 2);

  i1->operands[0].set(nullptr);

  CHECK(c1->count_uses() == 1);

  i1->operands[1].set(nullptr);

  CHECK_FALSE(c1->has_uses());
}

TEST_CASE("[ir][value][uses][reassignment]") {
  type_table tt{};
  builder builder{&tt};

  auto* c1 = builder.constant(0);
  auto* c2 = builder.constant(1);

  auto* i1 = builder.add(c1, c1)->as<instruction>();
  auto* i2 = builder.sub(c1, c2)->as<instruction>();

  CHECK(c1->count_uses() == 3);
  CHECK(c2->count_uses() == 1);

  i1->operands[1].set(c2);

  CHECK(c1->count_uses() == 2);
  CHECK(c2->count_uses() == 2);

  // Reassign the same value
  i1->operands[1].set(c2);
  CHECK(c2->count_uses() == 2);
  CHECK(i1->operand(1) == c2);

  CHECK(i2->operand(0) == c1);
  CHECK(i2->operand(1) == c2);
}

TEST_CASE("[ir][value][uses][replace_all_uses_with]") {
  type_table tt{};
  builder builder{&tt};

  auto* c1 = builder.constant(0);
  auto* c2 = builder.constant(1);
  auto* c3 = builder.constant(2);

  auto* i1 = builder.add(c1, c3)->as<instruction>();
  auto* i2 = builder.add(c1, c1)->as<instruction>();
  auto* i3 = builder.ret(c1)->as<instruction>();

  CHECK(c1->count_uses() == 4);
  CHECK_FALSE(c2->has_uses());

  c1->replace_all_uses_with(c2);

  CHECK(c2->count_uses() == 4);
  CHECK_FALSE(c1->has_uses());
  CHECK(c3->count_uses() == 1);

  CHECK(i1->operand(0) == c2);
  CHECK(i1->operand(1) == c3);

  CHECK(i2->operand(0) == c2);
  CHECK(i2->operand(1) == c2);

  CHECK(i3->operand(0) == c2);
}

TEST_CASE("[ir][basic_block][erase]") {
  type_table tt{};
  builder builder{&tt};

  auto* bb = builder.block();
  builder.insert_at(bb);

  auto* c1 = builder.constant(0);
  auto* c2 = builder.constant(1);

  // %0 = add c1, c2
  // %1 = mul %0, c2
  // ret c1
  auto* i0 = builder.add(c1, c2)->as<instruction>();
  auto* i1 = builder.mul(i0, c2)->as<instruction>();
  auto* i2 = builder.ret(c1)->as<instruction>();

  CHECK(c1->count_uses() == 2);
  CHECK(c2->count_uses() == 2);
  CHECK(i0->has_uses());

  bb->erase(i1);
  CHECK(i1->bb == nullptr);
  CHECK_FALSE(i0->has_uses());
  CHECK(c2->count_uses() == 1);

  bb->erase(i0);

  CHECK(i0->bb == nullptr);
  CHECK(c1->count_uses() == 1);
  CHECK_FALSE(c2->has_uses());

  CHECK(bb->instructions().front() == i2);
  CHECK(bb->instructions().back() == i2);
}

TEST_CASE("[ir][function][erase]") {
  type_table tt{};
  builder builder{&tt};

  auto* fn = builder.func();
  auto* bb0 = builder.block(fn);
  auto* bb1 = builder.block(fn);

  auto* c1 = builder.constant(0);

  // bb0:
  //    %0 = add c1, c1
  //    ret %0
  builder.insert_at(bb0);
  auto* i0 = builder.add(c1, c1);
  builder.ret(i0);

  // bb1: << unreachable
  //    %1 = mul %0, c1
  //    ret %1
  builder.insert_at(bb1);
  auto* i1 = builder.mul(i0, c1);
  builder.ret(i1);

  CHECK_FALSE(bb1->has_uses());
  CHECK(i0->count_uses() == 2);
  CHECK(c1->count_uses() == 3);

  fn->erase(bb1);

  CHECK(bb1->parent() == nullptr);
  CHECK(fn->blocks().front() == bb0);
  CHECK(fn->blocks().back() == bb0);

  CHECK(i0->count_uses() == 1);
  CHECK(c1->count_uses() == 2);
}
