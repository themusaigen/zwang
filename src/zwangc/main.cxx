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

#include <ast/visitors/printer.hh>
#include <backend/libtcc/tcc.hh>
#include <codegen/c/generator.hh>
#include <core/types/filesystem.hh>
#include <core/types/primitives.hh>
#include <core/types/string.hh>
#include <core/types/vector.hh>
#include <diag/emitters/stream.hh>
#include <diag/engine.hh>
#include <lexer/lexer.hh>
#include <lexer/token_dumper.hh>
#include <parser/parser.hh>
#include <sema/sema.hh>
#include <source/manager.hh>

#include <fmt/base.h>

#include <filesystem>
#include <fstream>
#include <print>
#include <sstream>

using namespace zwang;
using namespace zwang::backend;

namespace fs = std::filesystem;

namespace {
struct cli_entry {
  string_view name;
  string_view desc;
};

struct configuration {
  bool emit_tokens{false};
  bool emit_ast{false};
  bool emit_hir{false};
  bool emit_c{false};
  bool emit_errors{false};
  bool skip_compilation{false};
};

auto as_relative(const path& input) -> path {
  std::error_code ec{};
  path relative{fs::relative(input, ec)};
  return (relative.empty() || ec) ? input : relative;
}

void print_help() {
  vector<cli_entry> flags = {
      {"--emit-tokens",
       "Outputs the tokens obtained after lexical analysis to a file in the "
       "format '<path>/<name>.<ext>.tokens'"},
      {"--emit-ast",
       "Outputs the AST obtained after parsing to a file in the format "
       "'<path>/<name>.<ext>.ast'"},
      {"--emit-hir",
       "Outputs a typed AST obtained after semantic analysis to a file in the "
       "format '<path>/<name>.<ext>.hir'"},
      {"--emit-c",
       "Outputs the generated C code to a file in the format "
       "'<path>/<name>.<ext>.c', provided that no errors occurred "
       "previously"},
      {"--emit-errors",
       "Outputs errors, if any, to a file in the format "
       "'<path>/<name>.<ext>.<tokens|ast|hir>.errors'"}};

  fmt::println("usage: zwangc [flags] [command] <input file>");
  fmt::println("flags:");
  {
    for (const auto& flags : flags) {
      fmt::println("  {:<20} {}", flags.name, flags.desc);
    }
  }
}
} // namespace

auto main(int argc, char** argv) -> int {
  if (argc < 2) {
    print_help();
    return 1;
  }

  // Skip executable name.
  ++argv;
  --argc;

  // Configure the compiler.
  configuration config{};
  while (argc > 0) {
    string arg{argv[0]};

    if (arg == "-h" || arg == "--help") {
      print_help();
      return 0;
    } else if (arg == "--emit-tokens") {
      config.emit_tokens = true;
    } else if (arg == "--emit-ast") {
      config.emit_ast = true;
    } else if (arg == "--emit-hir") {
      config.emit_hir = true;
    } else if (arg == "--emit-c") {
      config.emit_c = true;
    } else if (arg == "--emit-errors") {
      config.emit_errors = true;
    } else if (arg == "--skip-compilation") {
      config.skip_compilation = true;
    } else {
      break;
    }

    ++argv;
    --argc;
  }

  if (argc == 0) {
    fmt::println("error: no input files");
    print_help();
    return 1;
  }

  source_manager manager{};
  diagnostic_engine diags{&manager};

  if (!fs::exists(argv[0])) {
    fmt::println("error: file '{}' doesn't exist.", argv[0]);
    return 1;
  }

  path input_path{argv[0]};
  path abs_path{fs::canonical(input_path)};
  path relative_path{as_relative(abs_path)};

  u32 file_id{manager.load_from_file(relative_path.string())};
  if (file_id == 0) {
    fmt::println("error: failed to open '{}'.", relative_path.string());
    return 1;
  }

  vector<token> tokens = lexer::lex(
      manager.content(file_id), [file_id, &diags](lexer::error error) {
        diags.report(diagnostic{.message = std::move(error.message),
                                .info = {.file = file_id, .loc = error.loc}});
      });

  if (config.emit_tokens) {
    path out_path{abs_path};
    out_path += ".tokens";

    std::ofstream file(out_path);
    if (file.is_open()) {
      file << to_string(tokens);
      file.close();
    } else {
      fmt::println(stderr,
                   "error: failed to open '{}'.",
                   as_relative(out_path).generic_string());
    }
  }

  bool has_errors{false};

  /* Lexical errors */
  if (diags.has_errors()) {
    has_errors = true;

    if (config.emit_errors) {
      path out_path{abs_path};
      out_path += ".tokens.errors";

      std::ofstream file(out_path);
      if (file.is_open()) {
        diags.emit(stream_emitter{file});
        file.close();
      } else {
        fmt::println(stderr,
                     "error: failed to open '{}'.",
                     as_relative(out_path).generic_string());
      }
    } else {
      diags.emit(stream_emitter{});
      return 1;
    }
  }

  ast::untyped_node* untyped =
      parser::parse(tokens, [file_id, &diags](parser::error error) {
        diags.report(diagnostic{.message = std::move(error.message),
                                .info = {.file = file_id, .loc = error.loc}});
      });

  if (config.emit_ast) {
    path out_path{abs_path};
    out_path += ".ast";

    std::ofstream file(out_path);
    if (file.is_open()) {
      file << to_string(untyped);
      file.close();
    } else {
      fmt::println(stderr,
                   "error: failed to open '{}'.",
                   as_relative(out_path).generic_string());
    }
  }

  if (diags.has_errors() && config.emit_errors) {
    has_errors = true;

    path out_path{abs_path};
    out_path += ".ast.errors";

    std::ofstream file(out_path);
    if (file.is_open()) {
      diags.emit(stream_emitter{file});
      file.close();
    } else {
      fmt::println(stderr,
                   "error: failed to open '{}'.",
                   as_relative(out_path).generic_string());
    }
  }

  type_table tt{};

  ast::typed_node* typed =
      sema::analyze(untyped, &tt, [file_id, &diags](sema::error error) {
        diags.report(diagnostic{.message = std::move(error.message),
                                .info = {.file = file_id, .loc = error.loc}});
      });

  if (config.emit_hir) {
    path out_path{abs_path};
    out_path += ".hir";

    std::ofstream file(out_path);
    if (file.is_open()) {
      file << to_string(typed);
      file.close();
    } else {
      fmt::println(stderr,
                   "error: failed to open '{}'.",
                   as_relative(out_path).generic_string());
    }
  }

  if (diags.has_errors()) {
    has_errors = true;

    if (config.emit_errors) {
      path out_path{abs_path};
      out_path += ".hir.errors";

      std::ofstream file(out_path);
      if (file.is_open()) {
        diags.emit(stream_emitter{file});
        file.close();
      } else {
        fmt::println(stderr,
                     "error: failed to open '{}'.",
                     as_relative(out_path).generic_string());
      }
    } else {
      diags.emit(stream_emitter{});
      return 1;
    }
  }

  if (config.emit_c && has_errors) {
    path out_path{abs_path};
    out_path += ".c";

    std::ofstream file(out_path);
    if (file.is_open()) {
      file << "// No C code due to errors";
      file.close();
    } else {
      fmt::println(stderr,
                   "error: failed to open '{}'.",
                   as_relative(out_path).generic_string());
    }

    return 1;
  }

  string c_code = c::generate(typed);
  if (config.emit_c) {
    path out_path{abs_path};
    out_path += ".c";

    std::ofstream file(out_path);
    if (file.is_open()) {
      file << c_code;
      file.close();
    } else {
      fmt::println(stderr,
                   "error: failed to open '{}'.",
                   as_relative(out_path).generic_string());
    }
  }

  if (config.skip_compilation) {
    return 0;
  }

  tcc tinycc{};
  if (!tinycc.initialize()) {
    fmt::println(stderr, "error: tcc: failed to initialize.");
    return 1;
  }

  if (!tinycc.compile(c_code)) {
    fmt::println(
        stderr, "error: tcc: failed to compile C code of '{}'", argv[1]);
    return 1;
  }

#if _WIN32
  const path output_path = abs_path.parent_path() / fmt::format("a.exe");
#else
  const path output_path = abs_path.parent_path() / fmt::format("a.out");
#endif

  if (!tinycc.output(output_path)) {
    fmt::println("error: tcc: failed to output file '{}'",
                 output_path.generic_string());
    return 1;
  }

  return 0;
}
