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

#include <fmt/base.h>
#include <fmt/color.h>

#include <cstdlib>

namespace zwang::cli {
inline void prefix(const string& prefix) {
  fmt::println(fmt::emphasis::bold | fmt::fg(fmt::terminal_color::bright_blue),
               "{}: ",
               prefix);
}

template <typename... Args>
inline void prefix(const string& prefix,
                   fmt::format_string<Args...> format,
                   Args&&... args) {
  fmt::print(fmt::emphasis::bold | fmt::fg(fmt::terminal_color::bright_blue),
             "{}: ",
             prefix);
  fmt::println(format, std::forward<Args>(args)...);
}

template <typename... Args>
inline void error(fmt::format_string<Args...> format, Args&&... args) {
  fmt::print(stderr,
             fmt::emphasis::bold | fmt::fg(fmt::terminal_color::red),
             "error: ");
  fmt::println(stderr, format, std::forward<Args>(args)...);
}
} // namespace zwang::cli
