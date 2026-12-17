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

#include <core/types/vector.hh>
#include <diag/diagnostic.hh>
#include <source/manager.hh>

#include <utility>

namespace zwang::concepts {
template <typename T>
concept Emitter =
    requires(T emitter, const source_manager& manager, const diagnostic& diag) {
      emitter.emit(manager, diag);
    };
} // namespace zwang::concepts

namespace zwang {
class diagnostic_engine {
private:
  source_manager* manager_{nullptr};
  vector<diagnostic> diags_;

public:
  diagnostic_engine(source_manager* manager)
      : manager_(manager) {}

  [[nodiscard]]
  auto has_errors() const noexcept -> bool {
    return !diags_.empty();
  }

  void report(diagnostic diag) { diags_.push_back(std::move(diag)); }

  void emit(const concepts::Emitter auto& emitter) {
    for (const diagnostic& diag : diags_) {
      emitter.emit(*manager_, diag);
    }
    diags_.clear();
  }
};
} // namespace zwang
