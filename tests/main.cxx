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

#define DOCTEST_CONFIG_IMPLEMENT
#include <doctest.h>

#include <ast/visitors/printer.hh>
#include <codegen/c/generator.hh>
#include <core/types/filesystem.hh>
#include <core/types/primitives.hh>
#include <core/types/string.hh>
#include <core/types/vector.hh>
#include <lexer/lexer.hh>
#include <lexer/token_dumper.hh>
#include <parser/parser.hh>
#include <sema/sema.hh>
#include <source/manager.hh>

#include <fmt/color.h>
#include <fmt/format.h>

#include <print>

using namespace zwang;

namespace fs = std::filesystem;

namespace golden {
struct test {
  string stem;
  class path filename;
  class path path;
};

[[nodiscard]]
auto collect_cases() -> vector<test> {
  vector<test> tests{};
  for (const auto& entry :
       fs::directory_iterator{path{GOLDEN_TESTS} / "cases"}) {
    if (!entry.is_regular_file() || entry.path().extension() != ".zw") {
      continue;
    }

    tests.push_back(test{.stem = entry.path().stem().string(),
                         .filename = entry.path().filename().string(),
                         .path = entry.path()});
  }

  return tests;
}

[[nodiscard]]
auto verify_tests(const vector<test>& tests) -> bool {
  bool need_update{false};
  path expected{path{GOLDEN_TESTS} / "expected"};
  for (const auto& test : tests) {
    for (const auto& ext : {".tokens", ".ast", ".hir", ".c"}) {
      if (!fs::exists(expected / fmt::format("{}{}", test.stem, ext))) {
        fmt::println(stderr,
                     "{}: missing '{}' file for '{}' test.",
                     fmt::styled("error", fmt::fg(fmt::terminal_color::red)),
                     ext,
                     test.stem);
        need_update = true;
      }
    }
  }

  if (need_update) {
    fmt::println("{}: run with '--update' to regenerate golden files.",
                 fmt::styled("note", fmt::fg(fmt::terminal_color::blue)));
  }
  return !need_update;
}

[[nodiscard]]
auto normalize(string str) -> string {
  if (str.empty()) {
    return str;
  }

  usz new_size = 0;
  for (usz i = 0, j = 1; j < str.size(); i++, j++) {
    if (str[i] == '\r' && str[j] == '\n') {
      continue;
    }
    str[new_size++] = str[i];
  }
  str[new_size++] = str.back();
  str.resize(new_size);
  return str;
}

void update_tests(const vector<test>& tests) {
  source_manager manager{};

  path expected{path{GOLDEN_TESTS} / "expected"};

  auto write_file = [&expected](const string& filename, string data) {
    std::ofstream file(expected / filename, std::ios::binary);
    if (!file.is_open()) {
      fmt::println(stderr,
                   "{}: can't open golden file '{}'",
                   fmt::styled("error", fmt::fg(fmt::terminal_color::red)),
                   filename);
    } else {
      file << normalize(std::move(data));
      file.close();

      fmt::println("{}: succesfully created golden file '{}'",
                   fmt::styled("info", fmt::fg(fmt::terminal_color::blue)),
                   filename);
    }
  };

  for (const auto& test : tests) {
    u32 file_id{manager.load_from_file(test.path)};
    if (file_id == 0) {
      fmt::println(stderr,
                   "{}: can't open case file '{}'",
                   fmt::styled("error", fmt::fg(fmt::terminal_color::red)),
                   test.filename.string());
      continue;
    }

    bool has_errors{false};

    vector<token> tokens =
        lexer::lex(manager.content(file_id),
                   [&has_errors](auto&&...) { has_errors = true; });
    ast::untyped_node* untyped =
        parser::parse(tokens, [&has_errors](auto&&...) { has_errors = true; });
    type_table tt{};
    ast::typed_node* typed = sema::analyze(
        untyped, &tt, [&has_errors](auto&&...) { has_errors = true; });

    write_file(fmt::format("{}.tokens", test.stem), to_string(tokens));
    write_file(fmt::format("{}.ast", test.stem), to_string(untyped));
    write_file(fmt::format("{}.hir", test.stem), to_string(typed));
    write_file(fmt::format("{}.c", test.stem),
               has_errors ? "// No C code due to errors" : c::generate(typed));
  }
}

inline vector<string_view> split(string_view text) {
  vector<string_view> lines;
  if (text.empty()) {
    return lines;
  }

  size_t start = 0;
  while (start < text.size()) {
    size_t end = text.find('\n', start);
    if (end == string_view::npos) {
      lines.push_back(text.substr(start));
      break;
    }
    lines.push_back(text.substr(start, end - start));
    start = end + 1;
  }
  return lines;
}

void diff(string_view actual, string_view expected, usz max_diffs = 5) {
  const auto exp{split(expected)};
  const auto act{split(actual)};
  const usz max_len{std::max<usz>(exp.size(), act.size())};

  usz diff_count{};
  for (usz i = 0; i < max_len; i++) {
    const bool has_exp = i < exp.size();
    const bool has_act = i < act.size();

    if (has_exp && has_act && exp[i] == act[i]) {
      continue;
    }

    if (++diff_count > max_diffs) {
      continue;
    }

    fmt::println(
        stderr, fg(fmt::terminal_color::bright_black), "line {}:", i + 1);

    if (has_exp) {
      fmt::println(stderr, fg(fmt::terminal_color::red), "  - {}", exp[i]);
    }
    if (has_act) {
      fmt::println(stderr, fg(fmt::terminal_color::green), "  + {}", act[i]);
    }
  }

  if (diff_count > max_diffs) {
    fmt::print(fg(fmt::terminal_color::bright_black),
               "... and {} more differences\n",
               diff_count - max_diffs);
  }
}

[[nodiscard]]
auto check_tests(const vector<test>& tests) -> int {
  source_manager manager{};

  u32 passed{};
  u32 failed{};

  path expected{path{GOLDEN_TESTS} / "expected"};

  auto check_file = [&expected](const string& filename, string input) -> bool {
    std::ifstream file(expected / filename, std::ios::binary);
    if (!file.is_open()) {
      fmt::println(stderr,
                   "{}: can't open golden file '{}'",
                   fmt::styled("error", fmt::fg(fmt::terminal_color::red)),
                   filename);
      return true;
    } else {
      std::ostringstream data;
      data << file.rdbuf();

      const string act = normalize(std::move(input));
      const string exp = normalize(std::move(data).str());

      if (act != exp) {
        fmt::println(stderr,
                     fmt::fg(fmt::terminal_color::bright_red) |
                         fmt::emphasis::bold,
                     "fail: {}",
                     filename);
        diff(act, exp);
        return true;
      }

      return false;
    }
  };

  for (const auto& test : tests) {
    u32 file_id{manager.load_from_file(test.path)};
    if (file_id == 0) {
      fmt::println(stderr,
                   "{}: can't open case file '{}'",
                   fmt::styled("error", fmt::fg(fmt::terminal_color::red)),
                   test.filename.string());
      continue;
    }

    bool fail{false};
    bool has_errors{false};

    vector<token> tokens =
        lexer::lex(manager.content(file_id),
                   [&has_errors](auto&&...) { has_errors = true; });
    ast::untyped_node* untyped =
        parser::parse(tokens, [&has_errors](auto&&...) { has_errors = true; });
    type_table tt{};
    ast::typed_node* typed = sema::analyze(
        untyped, &tt, [&has_errors](auto&&...) { has_errors = true; });

    fail = check_file(fmt::format("{}.tokens", test.stem), to_string(tokens)) ||
           fail;
    fail = check_file(fmt::format("{}.ast", test.stem), to_string(untyped)) ||
           fail;
    fail =
        check_file(fmt::format("{}.hir", test.stem), to_string(typed)) || fail;
    fail = check_file(fmt::format("{}.c", test.stem),
                      has_errors ? "// No C code due to errors"
                                 : c::generate(typed)) ||
           fail;

    if (fail) {
      ++failed;
      continue;
    }

    passed++;
  }

  fmt::println("{}: cases: {} | {} | {}",
               fmt::styled("golden", fmt::fg(fmt::terminal_color::cyan)),
               tests.size(),
               fmt::styled(fmt::format("{} passed", passed),
                           passed == 0 ? fmt::text_style{}
                                       : fmt::fg(fmt::terminal_color::green)),
               fmt::styled(fmt::format("{} failed", failed),
                           failed == 0 ? fmt::text_style{}
                                       : fmt::fg(fmt::terminal_color::red)));

  return failed == 0 ? 0 : 1;
}

} // namespace golden

auto main(int argc, char** argv) -> int {
  doctest::Context context;
  context.applyCommandLine(argc, argv);

  int result = context.run();
  if (context.shouldExit()) {
    return result;
  }

  bool update{false};
  for (int i = 0; i < argc; i++) {
    string arg{argv[i]};

    if (arg == "--update") {
      update = true;
      break;
    }
  }

  using namespace golden;

  const vector<test> tests = collect_cases();
  if (!update && !verify_tests(tests)) {
    return 1;
  }

  // Updating tests if needed.
  if (update) {
    update_tests(tests);
    return result;
  }

  // Checking tests.
  return result + check_tests(tests);
}
