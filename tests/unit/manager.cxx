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

#include <source/manager.hh>

using namespace zwang;

TEST_CASE("[source][manager][load](string, string)") {
  source_manager manager;
  CHECK(manager.load("mod.zwang", "") == 1);
  CHECK(manager.load("mod1.zwang", "") == 2);
}

TEST_CASE("[source][manager][load](string)") {
  source_manager manager;
  CHECK(manager.load("") == 1);
}

TEST_CASE("[source][manager][filename]") {
  source_manager manager;

  CHECK(manager.load("mod.zwang", "") == 1);
  CHECK(manager.load("mod2.zwang", "") == 2);
  CHECK(manager.load("") == 3);
  CHECK(string{manager.filename(1)} == "mod.zwang");
  CHECK(string{manager.filename(2)} == "mod2.zwang");
  CHECK(string{manager.filename(3)} == "@zwang");
}

TEST_CASE("[source][manager][content]") {
  source_manager manager;

  CHECK(manager.load("mod.zwang", "123456") == 1);
  CHECK(manager.load("Hello World!") == 2);
  CHECK(string{manager.content(1)} == "123456");
  CHECK(string{manager.content(2)} == "Hello World!");
}

TEST_CASE("[source][manager][lookup]") {
  source_manager manager;

  CHECK(manager.load("Hello,\nWorld!") == 1);
  CHECK(manager.load("Привет,\nмир!") == 2);

  CHECK(manager.lookup(1, 7) == source_location{2, 1});
  CHECK(manager.lookup(2, 8) == source_location{1, 5});
  CHECK(manager.lookup(2, 14) == source_location{2, 1});
}

TEST_CASE("[source][manager][line]") {
  source_manager manager;

  CHECK(manager.load("Hello,\nWorld!") == 1);
  CHECK(manager.load("Привет,\r\nмир!") == 2);

  CHECK(string{manager.line(1, 2)} == "World!");
  CHECK(string{manager.line(2, 2)} == "мир!");
}
