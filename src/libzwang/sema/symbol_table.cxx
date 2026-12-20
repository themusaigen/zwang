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

#include <memory/hir_arena.hh>
#include <sema/symbol_table.hh>

using namespace zwang;

void symbol_table::enter_scope() { ++depth_; }

void symbol_table::exit_scope() {
  while (!scope_.empty() && scope_.back()->depth == depth_) {
    symbol* sym = scope_.back();
    scope_.pop_back();

    if (sym->back == nullptr) {
      symbols_.erase(sym->name);
    } else {
      symbols_[sym->name] = sym->back;
    }
  }
  --depth_;
}

[[nodiscard]]
auto symbol_table::contains(string_view name) -> symbol* {
  if (auto it = symbols_.find(name); it != symbols_.end()) {
    return it->second;
  }

  return nullptr;
}

[[nodiscard]]
auto symbol_table::insert(symbol sym) -> symbol* {
  auto* out = hir_arena::alloc<symbol>();
  *out = sym;
  out->depth = depth_;

  auto [it, is_new] = symbols_.try_emplace(out->name, out);
  if (!is_new) {
    if (it->second->depth == depth_) {
      return nullptr; // Duplicated symbol.
    }
    out->back = it->second;
    it->second = out;
  } else {
    out->back = nullptr;
  }

  scope_.push_back(out);
  return out;
}
