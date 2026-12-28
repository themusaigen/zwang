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
#include <core/types/filesystem.hh>
#include <core/types/primitives.hh>
#include <core/types/string.hh>
#include <core/types/vector.hh>

#include <source/location.hh>

namespace zwang {
class source_manager {
private:
  struct file {
    string name;
    string content;
    vector<u32> line_starts;
  };

  vector<file> files_;

public:
  source_manager() { files_.push_back({}); }

  [[nodiscard]]
  auto filename(u32 id) const -> string_view {
    ASSERT(id != 0);
    ASSERT(id < files_.size());
    return files_[id].name;
  }

  [[nodiscard]]
  auto content(u32 id) const -> string_view {
    ASSERT(id != 0);
    ASSERT(id < files_.size());
    return files_[id].content;
  }

  [[nodiscard]]
  auto load(string filename, string content) -> u32;

  [[nodiscard]]
  auto load(string content) -> u32;

  [[nodiscard]]
  auto load_from_file(const path& path) -> u32;

  [[nodiscard]]
  auto lookup(u32 id, u32 offset) const -> source_location;

  [[nodiscard]]
  auto line(u32 id, u32 line_no) const -> string_view;

private:
  [[nodiscard]]
  auto line_starts(u32 id) const -> const vector<u32>& {
    ASSERT(id != 0);
    ASSERT(id < files_.size());
    return files_[id].line_starts;
  }
};
} // namespace zwang
