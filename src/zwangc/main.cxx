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

#include <core/types/primitives.hh>
#include <core/types/string.hh>
#include <diag/emitters/stderr.hh>
#include <diag/engine.hh>
#include <lexer/lexer.hh>
#include <lexer/token_dumper.hh>
#include <source/manager.hh>

#include <fmt/base.h>

#include <fstream>
#include <print>
#include <sstream>

using namespace zwang;

auto main(int argc, char** argv) -> int {
  if (argc != 2) {
    fmt::println("usage: zwangc [input files...]");
    return 1;
  }

  source_manager manager{};
  diagnostic_engine diags{&manager};

  {
    std::ifstream file{argv[1]};
    if (!file.is_open()) {
      fmt::println("error: failed to open '{}'.", argv[1]);
      return 1;
    }

    std::ostringstream data;
    data << file.rdbuf();
    u32 file_id = manager.load(argv[1], std::move(data).str());

    const vector<token> tokens = lexer::lex(
        manager.content(file_id), [file_id, &diags](lexer::error error) {
          diags.report(diagnostic{.message = std::move(error.message),
                                  .info = {.file = file_id, .loc = error.loc}});
        });

    fmt::println("{}", to_string(tokens));

    if (diags.has_errors()) {
      diags.emit(stderr_emitter{});
      return 1;
    }
  }

  return 0;
}
