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

#include <util/tokenstream.hh>

using namespace zwang;

TEST_CASE("[tokenstream][eof]") {
  tokenstream stream{{}};
  tokenstream stream1{{token{}}};

  CHECK(stream.eof());
  CHECK_FALSE(!stream.eof());
}

TEST_CASE("[tokenstream][peek][current]") {
  tokenstream stream{{token{.data = "abc"}}};

  CHECK(string{stream.peek().data} == "abc");
}

TEST_CASE("[tokenstream][peek][lookahead]") {
  tokenstream stream{{token{.data = "abc"}, token{.data = "bca"}}};

  CHECK(string{stream.peek(1).data} == "bca");
}

TEST_CASE("[tokenstream][peek][lookback]") {
  tokenstream stream{{token{.data = "abc"}, token{.data = "bca"}}};

  stream.advance();
  CHECK(string{stream.peek(-1).data} == "abc");
}

TEST_CASE("[tokenstream][peek][under/overflow]") {
  tokenstream stream{{token{.data = "abc"}}};

  CHECK(string{stream.peek(-1).data} == "abc");
  CHECK(string{stream.peek(1).data} == "abc");
}

TEST_CASE("[tokenstream][check]") {
  tokenstream stream{{token{
      .data = {}, .group = token_group::number, .kind = token_kind::eof}}};

  CHECK(stream.check(token_kind::eof));
  CHECK(stream.check(token_group::number));
  CHECK_FALSE(stream.check(token_kind::none));
  CHECK_FALSE(stream.check(token_group::none));
}

TEST_CASE("[tokenstream][match]") {
  tokenstream stream{{token{.data = {}, .group = token_group::number},
                      token{.data = {}, .kind = token_kind::eof}}};

  CHECK(stream.match(token_group::number));
  CHECK(stream.check(token_kind::eof));
  CHECK(stream.match(token_kind::eof));
  CHECK(stream.eof());
}
