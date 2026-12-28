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

#include <ast/visitors/cfg_lowerer.hh>
#include <ast/visitors/printer.hh>
#include <backend/libtcc/tcc.hh>
#include <cli/print.hh>
#include <codegen/c/generator.hh>
#include <core/types/filesystem.hh>
#include <core/types/primitives.hh>
#include <core/types/string.hh>
#include <core/types/vector.hh>
#include <diag/emitters/stream.hh>
#include <diag/engine.hh>
#include <ir/visitors/printer.hh>
#include <lexer/lexer.hh>
#include <lexer/token_dumper.hh>
#include <parser/parser.hh>
#include <sema/sema.hh>
#include <source/manager.hh>
#include <util/file.hh>
#include <util/path.hh>

#include <fmt/base.h>

#include <filesystem>
#include <fstream>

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
  bool emit_ir{false};
  bool emit_c{false};
  bool emit_errors{false};
  bool skip_compilation{false};
};

void print_help() {
  vector<cli_entry> flags = {
      {.name = "-h, --help", .desc = "Outputs help"},
      {.name = "-emit-tokens",
       .desc = "Outputs the tokens obtained after lexical analysis to a file "
               "in the "
               "format '<path>/<name>.<ext>.tokens'"},
      {.name = "-emit-ast",
       .desc = "Outputs the AST obtained after parsing to a file in the format "
               "'<path>/<name>.<ext>.ast'"},
      {.name = "-emit-hir",
       .desc = "Outputs a typed AST obtained after semantic analysis to a file "
               "in the "
               "format '<path>/<name>.<ext>.hir'"},
      {.name = "-emit-ir",
       .desc = "Outputs a CFG IR obtained after lowering to a file in the "
               "format '<path>/<name>.<ext>.ir'"},
      {.name = "-emit-c",
       .desc = "Outputs the generated C code to a file in the format "
               "'<path>/<name>.<ext>.c', provided that no errors occurred "
               "previously"},
      {.name = "-emit-errors",
       .desc = "Outputs errors, if any, to a file in the format "
               "'<path>/<name>.<ext>.<tokens|ast|hir>.errors'"},
      {.name = "-skip-compilation",
       .desc = "Skip compilation (for debug or testing purposes only)"},
  };
  cli::prefix("usage", "zwangc [FLAGS...] <input file>");
  cli::prefix("flags");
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
    }

    if (arg == "-emit-tokens") {
      config.emit_tokens = true;
    } else if (arg == "-emit-ast") {
      config.emit_ast = true;
    } else if (arg == "-emit-hir") {
      config.emit_hir = true;
    } else if (arg == "-emit-c") {
      config.emit_c = true;
    } else if (arg == "-emit-errors") {
      config.emit_errors = true;
    } else if (arg == "-emit-ir") {
      config.emit_ir = true;
    } else if (arg == "-skip-compilation") {
      config.skip_compilation = true;
    } else {
      break;
    }

    ++argv;
    --argc;
  }

  if (argc == 0) {
    cli::error("no input file");
    print_help();
    return 1;
  }

  source_manager manager{};
  diagnostic_engine diags{&manager};

  if (!fs::exists(argv[0])) {
    cli::error("file '{}' doesn't exist", argv[0]);
    return 1;
  }

  path input_path{argv[0]};
  path abs_path{fs::canonical(input_path)};
  path relative_path{as_relative(abs_path)};

  u32 file_id{manager.load_from_file(relative_path.generic_string())};
  if (file_id == 0) {
    cli::error("error: failed to open '{}'", relative_path.generic_string());
    return 1;
  }

  bool has_errors{false};
  auto emit_errors = [&config, &abs_path, &diags](
                         const string& ext, bool emit_stderr = true) -> bool {
    if (config.emit_errors) {
      path out_path{abs_path};
      out_path += ext;

      std::ofstream file(out_path);
      if (file.is_open()) {
        diags.emit(stream_emitter{file});
        file.close();
      } else {
        cli::error("failed to open '{}'",
                   as_relative(out_path).generic_string());
        return false;
      }
    } else {
      if (emit_stderr) {
        diags.emit(stream_emitter{});
        return false;
      }
    }

    return true;
  };

  /* Lexing. */
  vector<token> tokens = lex(
      manager.content(file_id), [file_id, &diags](lexer::error error) -> void {
        diags.report(diagnostic{.message = std::move(error.message),
                                .info = {.file = file_id, .loc = error.loc}});
      });

  if (config.emit_tokens) {
    file::write(auto(abs_path).concat(".tokens"), to_string(tokens));
  }

  /* Lexical errors. */
  if (diags.has_errors()) {
    has_errors = true;

    if (!emit_errors(".tokens.errors")) {
      return 1;
    }
  }

  /* Parsing. */
  ast::untyped_node* untyped =
      parse(tokens, [file_id, &diags](parser::diagnostic diag) -> void {
        diags.report(diagnostic{.message = std::move(diag.message),
                                .info = {.file = file_id, .loc = diag.loc}});
      });

  if (config.emit_ast) {
    file::write(auto(abs_path).concat(".ast"), to_string(untyped));
  }

  /* Syntax errors. */
  if (diags.has_errors()) {
    has_errors = true;

    if (!emit_errors(".ast.errors", false)) {
      return 1;
    }
  }

  /* Semantic analysis. */
  type_table tt{};
  symbol_table st{};

  ast::typed_node* typed = analyze(
      untyped, &st, &tt, [file_id, &diags](sema::diagnostic diag) -> void {
        diags.report(diagnostic{.message = std::move(diag.message),
                                .info = {.file = file_id, .loc = diag.loc}});
      });

  if (config.emit_hir) {
    file::write(auto(abs_path).concat(".hir"), to_string(typed));
  }

  /* Semantic errors. */
  if (diags.has_errors()) {
    has_errors = true;

    if (!emit_errors(".hir.errors")) {
      return 1;
    }
  }

  /* Control Flow Graph. */
  ir::value* cfg = lower(typed, &tt);

  if (config.emit_ir) {
    file::write(auto(abs_path).concat(".ir"), to_string(cfg));
  }

  /* C codegen. */
  string c_code = has_errors ? "// No C code due to errors"
                             : c::generate(&manager, file_id, cfg);

  if (config.emit_c) {
    file::write(auto(abs_path).concat(".c"), c_code);
  }

  if (has_errors) {
    return 1;
  }

  if (config.skip_compilation) {
    return 0;
  }

  /* Compiling. */
  tcc tinycc{};
  if (!tinycc.initialize()) {
    cli::error("tcc: failed to initialize");
    return 1;
  }

  if (!tinycc.compile(c_code)) {
    cli::error("tcc: failed to compile C of '{}'",
               relative_path.generic_string());
    return 1;
  }

#if _WIN32
  const path output_path = abs_path.parent_path() / fmt::format("a.exe");
#else
  const path output_path = abs_path.parent_path() / fmt::format("a.out");
#endif

  if (!tinycc.output(output_path)) {
    cli::error("tcc: failed to output '{}'", output_path.generic_string());
    return 1;
  }

  return 0;
}
