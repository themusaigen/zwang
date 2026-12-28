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

#include <source/manager.hh>

#include <util/utf8.hh>

#include <algorithm>
#include <cstring>
#include <fstream>
#include <sstream>
#include <utility>

using namespace zwang;

namespace {
void build_line_starts(vector<u32>& line_starts, string_view content) {
  line_starts.clear();
  line_starts.reserve((content.size() / 32) + 1);
  line_starts.push_back(0);

  const char* data = content.data();
  const char* it = data;
  const char* end = data + content.size();
  while (it < end) {
    const void* pc = std::memchr(it, '\n', static_cast<usz>(end - it));
    if (pc == nullptr) {
      break;
    }

    const char* ptr = static_cast<const char*>(pc);
    line_starts.push_back(static_cast<u32>((ptr - data) + 1));
    it = ptr + 1;
  }
}
} // namespace

[[nodiscard]]
auto source_manager::load(string filename, string content) -> u32 {
  file new_file = {.name = std::move(filename),
                   .content = std::move(content),
                   .line_starts = {}};
  build_line_starts(new_file.line_starts, new_file.content);
  files_.push_back(std::move(new_file));
  return files_.size() - 1;
}

[[nodiscard]]
auto source_manager::load(string content) -> u32 {
  return load("@zwang", std::move(content));
}

[[nodiscard]]
auto source_manager::load_from_file(const path& path) -> u32 {
  std::ifstream file(path);
  if (!file.is_open()) {
    return 0;
  }

  std::ostringstream data;
  data << file.rdbuf();
  return load(path.string(), std::move(data).str());
}

[[nodiscard]]
auto source_manager::lookup(u32 id, u32 offset) const -> source_location {
  string_view text = content(id);
  if (offset > text.size()) {
    offset = static_cast<u32>(text.size());
  }

  const vector<u32>& lines = line_starts(id);
  auto it = std::ranges::upper_bound(lines, offset);

  u32 line = static_cast<u32>(std::distance(lines.begin(), it)) - 1;
  ASSERT(line < lines.size());
  u32 start = lines[line];
  return {.line = line + 1,
          .column = utf8::count(text.substr(start, offset - start)) + 1};
}

[[nodiscard]]
auto source_manager::line(u32 id, u32 line_no) const -> string_view {
  const vector<u32>& lines = line_starts(id);

  string_view text = content(id);
  if (line_no == 0 || line_no > lines.size()) {
    return {};
  }

  u32 start = lines[line_no - 1];
  u32 end = (line_no < lines.size()) ? lines[line_no] - 1
                                     : static_cast<u32>(lines.size());

  if (end > start && text[end - 1] == '\r') {
    --end;
  }
  return text.substr(start, end - start);
}
