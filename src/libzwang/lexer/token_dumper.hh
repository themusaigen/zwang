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

#include <core/types/string.hh>
#include <core/types/vector.hh>
#include <lexer/token.hh>

namespace zwang {
[[nodiscard]]
auto to_string(token_group group) -> string;

[[nodiscard]]
auto to_string(token_kind kind) -> string;

[[nodiscard]]
auto to_string(const token& token) -> string;

[[nodiscard]]
auto to_string(const vector<token>& tokens) -> string;
} // namespace zwang
