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

#include <utility>

using namespace zwang;

[[nodiscard]]
auto source_manager::load(string filename, string content) -> u32 {
  m_files.emplace_back(m_files.size(), std::move(filename), std::move(content));
  return m_files.size() - 1;
}

[[nodiscard]]
auto source_manager::load(string content) -> u32 {
  return load("@zwang", std::move(content));
}
