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

#include <util/intrusive.hh>

using namespace zwang;

namespace {
struct number : intrusive_node<number> {
  int value{0};
};

class numbers : public intrusive_list<number> {};
} // namespace

TEST_CASE("[util][intrusive_list][empty-list]") {
  numbers numbers{};

  CHECK(numbers.empty());
  CHECK(numbers.front() == nullptr);
  CHECK(numbers.back() == nullptr);
}

TEST_CASE("[util][intrusive_list][push-back]") {
  numbers numbers{};
  number number{};

  numbers.push_back(&number);

  REQUIRE(!numbers.empty());
  CHECK(numbers.front() == &number);
  CHECK(numbers.back() == &number);
  CHECK(number.prev == nullptr);
  CHECK(number.next == nullptr);
}

TEST_CASE("[util][intrusive_list][multiple-elements]") {
  numbers numbers{};
  number a{};
  number b{};
  number c{};

  numbers.push_back(&a);
  numbers.push_back(&b);
  numbers.push_back(&c);

  REQUIRE(!numbers.empty());
  CHECK(numbers.front() == &a);
  CHECK(numbers.back() == &c);

  CHECK(a.prev == nullptr);
  CHECK(a.next == &b);

  CHECK(b.prev == &a);
  CHECK(b.next == &c);

  CHECK(c.prev == &b);
  CHECK(c.next == nullptr);
}

TEST_CASE("[util][intrusive_list][insert-middle]") {
  numbers numbers{};
  number a{};
  number b{};
  number c{};

  numbers.push_back(&a);
  numbers.push_back(&c);

  numbers.insert_before(&c, &b);

  CHECK(a.prev == nullptr);
  CHECK(a.next == &b);

  CHECK(b.prev == &a);
  CHECK(b.next == &c);

  CHECK(c.prev == &b);
  CHECK(c.next == nullptr);
}

TEST_CASE("[util][intrusive_list][insert-head]") {
  numbers numbers{};
  number a{};
  number b{};

  numbers.push_back(&a);
  numbers.insert_before(&a, &b);

  CHECK(numbers.front() == &b);
  CHECK(numbers.back() == &a);

  CHECK(b.prev == nullptr);
  CHECK(b.next == &a);

  CHECK(a.prev == &b);
  CHECK(a.next == nullptr);
}

TEST_CASE("[util][intrusive_list][remove]") {
  numbers numbers{};
  number a{};

  numbers.push_back(&a);
  numbers.remove(&a);

  CHECK(numbers.empty());
  CHECK(numbers.front() == nullptr);
  CHECK(numbers.back() == nullptr);
}

TEST_CASE("[util][intrusive_list][remove-head]") {
  numbers numbers{};
  number a{};
  number b{};
  number c{};

  numbers.push_back(&a);
  numbers.push_back(&b);
  numbers.push_back(&c);
  numbers.remove(&a);

  CHECK_FALSE(numbers.empty());
  CHECK(numbers.front() == &b);
  CHECK(numbers.back() == &c);

  CHECK(a.prev == nullptr);
  CHECK(a.next == nullptr);

  CHECK(b.prev == nullptr);
  CHECK(b.next == &c);

  CHECK(c.prev == &b);
  CHECK(c.next == nullptr);
}

TEST_CASE("[util][intrusive_list][remove-tail]") {
  numbers numbers{};
  number a{};
  number b{};
  number c{};

  numbers.push_back(&a);
  numbers.push_back(&b);
  numbers.push_back(&c);
  numbers.remove(&c);

  CHECK_FALSE(numbers.empty());
  CHECK(numbers.front() == &a);
  CHECK(numbers.back() == &b);

  CHECK(a.prev == nullptr);
  CHECK(a.next == &b);

  CHECK(b.prev == &a);
  CHECK(b.next == nullptr);
}

TEST_CASE("[util][intrusive_list][remove-middle]") {
  numbers numbers{};
  number a{};
  number b{};
  number c{};

  numbers.push_back(&a);
  numbers.push_back(&b);
  numbers.push_back(&c);
  numbers.remove(&b);

  CHECK_FALSE(numbers.empty());
  CHECK(numbers.front() == &a);
  CHECK(numbers.back() == &c);

  CHECK(a.prev == nullptr);
  CHECK(a.next == &c);

  CHECK(c.prev == &a);
  CHECK(c.next == nullptr);
}

TEST_CASE("[util][instrusive_list][iterate]") {
  numbers numbers{};
  number a{};
  number b{};

  numbers.push_back(&a);
  numbers.push_back(&b);

  a.value = 0;
  b.value = 1;

  int counter{0};

  for (const auto& number : numbers) {
    CHECK(number->value == counter++);
  }
}
