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

#include <backend/libtcc/tcc.hh>
#include <codegen/c/generator.hh>
#include <core/types/filesystem.hh>
#include <core/types/primitives.hh>
#include <core/types/string.hh>
#include <diag/emitters/stderr.hh>
#include <diag/engine.hh>
#include <lexer/lexer.hh>
#include <lexer/token_dumper.hh>
#include <parser/parser.hh>
#include <sema/sema.hh>
#include <source/manager.hh>

#include <fmt/base.h>

#include <fstream>
#include <print>
#include <sstream>

using namespace zwang;
using namespace zwang::backend;

auto main(int argc, char** argv) -> int {
  if (argc != 2) {
    fmt::println("usage: zwangc [input files...]");
    return 1;
  }

  source_manager manager{};
  diagnostic_engine diags{&manager};

  {
    u32 file_id{manager.load_from_file(argv[1])};
    if (file_id == 0) {
      fmt::println("error: failed to open '{}'.", argv[1]);
      return 1;
    }

    vector<token> tokens = lexer::lex(
        manager.content(file_id), [file_id, &diags](lexer::error error) {
          diags.report(diagnostic{.message = std::move(error.message),
                                  .info = {.file = file_id, .loc = error.loc}});
        });

    if (diags.has_errors()) {
      diags.emit(stderr_emitter{});
      return 1;
    }

    ast::untyped_node* untyped =
        parser::parse(tokens, [file_id, &diags](parser::error error) {
          diags.report(diagnostic{.message = std::move(error.message),
                                  .info = {.file = file_id, .loc = error.loc}});
        });

    type_table tt{};

    ast::typed_node* typed =
        sema::analyze(untyped, &tt, [file_id, &diags](sema::error error) {
          diags.report(diagnostic{.message = std::move(error.message),
                                  .info = {.file = file_id, .loc = error.loc}});
        });

    if (diags.has_errors()) {
      diags.emit(stderr_emitter{});
      return 1;
    }

    tcc tinycc{};
    if (!tinycc.initialize()) {
      fmt::println(stderr, "error: tcc: failed to initialize.");
      return 1;
    }

    if (!tinycc.compile(c::generate(typed))) {
      fmt::println(
          stderr, "error: tcc: failed to compile C code of '{}'", argv[1]);
      return 1;
    }

#if _WIN32
    const path output_path =
        fmt::format("{}.exe", path{argv[1]}.stem().string());
#else
    const path output_path = fmt::format("{}", path{argv[1]}.stem().string());
#endif

    if (!tinycc.output(output_path)) {
      fmt::println("error: tcc: failed to output file '{}'",
                   output_path.string());
      return 1;
    }
  }

  return 0;
}
