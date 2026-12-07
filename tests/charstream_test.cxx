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

#include <util/charstream.hh>

#include <cctype>

using namespace zwang;

TEST_CASE("[util][charstream][eof]") {
  charstream stream1{"H"};
  charstream stream2{};

  CHECK(!stream1.eof());
  CHECK(stream2.eof());
}

TEST_CASE("[util][charstream][peek]") {
  charstream stream1{"H"};
  charstream stream2{};

  CHECK(stream1.peek().value() == 'H');
  CHECK(!stream2.peek().has_value());
}

TEST_CASE("[util][charstream][peek][with-lookahead]") {
  charstream stream{"He"};

  CHECK(stream.peek(1).value() == 'e');
}

TEST_CASE("[util][charstream][pop]") {
  charstream stream{"H"};

  CHECK(stream.pop().value() == 'H');
  CHECK(!stream.pop().has_value());
  CHECK(stream.eof());
}

TEST_CASE("[util][charstream][advance]") {
  charstream stream{"Hello"};

  stream.advance(4);

  CHECK(stream.pop().value() == 'o');

  stream.advance(69);

  CHECK(stream.offset() == 5);
}

TEST_CASE("[util][charstream][eat_while]") {
  charstream stream{"01234567H"};

  stream.eat_while(std::isdigit);

  CHECK(stream.peek().value() == 'H');
}

TEST_CASE("[util][charstream][collect_while]") {
  charstream stream{"01234567H"};

  CHECK(string{stream.collect_while(std::isdigit)} == "01234567");
  CHECK(stream.peek().value() == 'H');
}

TEST_CASE("[util][charstream][decode][cyrillic]") {
  charstream stream{"П"};

  auto decoded = stream.decode();
  REQUIRE(decoded->valid);
  CHECK(decoded->codepoint == U'\u041F');
  CHECK(decoded->len == 2);
}
