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
#include <core/types/unordered_map.hh>
#include <core/types/vector.hh>

#include <sema/symbol.hh>

namespace zwang {
class symbol_table {
private:
  unordered_map<string_view, symbol*> symbols_;
  vector<symbol*> scope_;
  u32 depth_{0};

public:
  symbol_table() = default;

  void enter_scope();
  void exit_scope();

  [[nodiscard]]
  auto contains(string_view name) -> symbol*;

  [[nodiscard]]
  auto insert(symbol sym) -> symbol*;

  [[nodiscard]]
  auto depth() const noexcept -> u32 {
    return depth_;
  }
};
} // namespace zwang
