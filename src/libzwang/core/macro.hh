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

#include <fmt/base.h>
#include <fmt/color.h>

#include <core/types/string.hh>

#include <cstdlib>
#include <source_location>
#include <utility>

namespace zwang::detail {
template <typename... Args>
[[noreturn]]
inline void panic(std::source_location loc,
                  fmt::format_string<Args...> fmt,
                  Args&&... args) {
  fmt::print(stderr,
             fmt::fg(fmt::terminal_color::bright_black) | fmt::emphasis::bold,
             "{}:{}:{}: ",
             loc.file_name(),
             loc.line(),
             loc.column());
  fmt::print(stderr, fmt::fg(fmt::terminal_color::red), "panic: ");
  fmt::println(stderr, fmt, std::forward<Args>(args)...);
  std::fflush(stderr);
  std::abort();
}

[[noreturn]]
inline void panic(std::source_location loc) {

  fmt::print(stderr,
             fmt::fg(fmt::terminal_color::bright_black) | fmt::emphasis::bold,
             "{}:{}:{}: ",
             loc.file_name(),
             loc.line(),
             loc.column());
  fmt::print(stderr, fmt::fg(fmt::terminal_color::red), "panic");
  std::fflush(stderr);
  std::abort();
}

template <typename... Args>
[[noreturn]]
inline void assert(string cond,
                   std::source_location loc,
                   fmt::format_string<Args...> fmt,
                   Args&&... args) {
  fmt::print(stderr,
             fmt::fg(fmt::terminal_color::bright_black) | fmt::emphasis::bold,
             "{}:{}:{}: ",
             loc.file_name(),
             loc.line(),
             loc.column());
  fmt::print(stderr, fmt::fg(fmt::terminal_color::red), "assertion");
  fmt::print(stderr,
             fmt::fg(fmt::terminal_color::cyan) | fmt::emphasis::bold,
             " '{}' ",
             cond);
  fmt::print(stderr, fmt::fg(fmt::terminal_color::red), "failed: ");
  fmt::println(stderr, fmt, std::forward<Args>(args)...);
  std::fflush(stderr);
  std::abort();
}

[[noreturn]]
inline void assert(string cond, std::source_location loc) {
  fmt::print(stderr,
             fmt::fg(fmt::terminal_color::bright_black) | fmt::emphasis::bold,
             "{}:{}:{}: ",
             loc.file_name(),
             loc.line(),
             loc.column());
  fmt::print(stderr, fmt::fg(fmt::terminal_color::red), "assertion");
  fmt::print(stderr,
             fmt::fg(fmt::terminal_color::cyan) | fmt::emphasis::bold,
             " '{}' ",
             cond);
  fmt::println(stderr, fmt::fg(fmt::terminal_color::red), "failed");
  std::fflush(stderr);
  std::abort();
}

template <typename... Args>
[[noreturn]]
inline void todo(std::source_location loc,
                 fmt::format_string<Args...> fmt,
                 Args&&... args) {
  fmt::print(stderr,
             fmt::fg(fmt::terminal_color::bright_black) | fmt::emphasis::bold,
             "{}:{}:{}: ",
             loc.file_name(),
             loc.line(),
             loc.column());
  fmt::print(stderr, fmt::fg(fmt::terminal_color::yellow), "todo: ");
  fmt::println(stderr, fmt, std::forward<Args>(args)...);
  std::fflush(stderr);
  std::abort();
}

[[noreturn]]
inline void todo(std::source_location loc) {
  todo(loc, "not yet implemented");
}

template <typename... Args>
[[noreturn]]
inline void unreachable(std::source_location loc,
                        fmt::format_string<Args...> fmt,
                        Args&&... args) {
  fmt::print(stderr,
             fmt::fg(fmt::terminal_color::bright_black) | fmt::emphasis::bold,
             "{}:{}:{}: ",
             loc.file_name(),
             loc.line(),
             loc.column());
  fmt::print(
      stderr, fmt::fg(fmt::terminal_color::bright_magenta), "unreachable: ");
  fmt::println(stderr, fmt, std::forward<Args>(args)...);
  std::fflush(stderr);
  std::abort();
}

[[noreturn]]
inline void unreachable(std::source_location loc) {
  unreachable(loc, "entered unreachable code");
}
} // namespace zwang::detail

#define PANIC(...)                                                             \
  do {                                                                         \
    zwang::detail::panic(std::source_location::current() __VA_OPT__(, )        \
                             __VA_ARGS__);                                     \
  } while (false)

#define TODO(...)                                                              \
  do {                                                                         \
    zwang::detail::todo(std::source_location::current() __VA_OPT__(, )         \
                            __VA_ARGS__);                                      \
  } while (false)

#ifndef NDEBUG
  #define ASSERT(cond, ...)                                                    \
    do {                                                                       \
      if (!(cond)) [[unlikely]] {                                              \
        zwang::detail::assert(#cond,                                           \
                              std::source_location::current() __VA_OPT__(, )   \
                                  __VA_ARGS__);                                \
      }                                                                        \
    } while (false)
#else
  #define ASSERT(cond, ...)                                                    \
    do {                                                                       \
      (void)sizeof(cond);                                                      \
    } while (false)
#endif

#ifndef NDEBUG
  #define UNREACHABLE(...)                                                     \
    do {                                                                       \
      zwang::detail::unreachable(std::source_location::current()               \
                                     __VA_OPT__(, ) __VA_ARGS__);              \
    } while (false)
#else
  #define UNREACHABLE(...)                                                     \
    do {                                                                       \
      std::unreachable();                                                      \
    } while (false)
#endif
