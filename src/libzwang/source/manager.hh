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
#include <core/types/string.hh>
#include <core/types/vector.hh>

namespace zwang {
class source_manager {
private:
  struct file {
    u32 id{};
    string name{};
    string content{};
  };

  vector<file> m_files{};

public:
  source_manager() { m_files.push_back({}); }

  [[nodiscard]]
  auto filename(u32 id) -> string_view {
    return m_files[id].name;
  }

  [[nodiscard]]
  auto content(u32 id) -> string_view {
    return m_files[id].content;
  }

  [[nodiscard]]
  auto load(string filename, string content) -> u32;

  [[nodiscard]]
  auto load(string content) -> u32;
};
} // namespace zwang
