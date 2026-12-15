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

#include <backend/libtcc/runtime.hh>
#include <backend/libtcc/tcc.hh>

#include <fmt/base.h>

using namespace zwang;
using namespace zwang::backend;

extern "C" {
#include <libtcc.h>
}

auto tcc::compile(const string& code, const string& output) -> bool {
  TCCState* s = tcc_new();
  if (s == nullptr) {
    return false;
  }

  tcc_set_lib_path(s, get_executable_dir().parent_path().string().c_str());
  tcc_set_output_type(s, TCC_OUTPUT_EXE);
  tcc_set_error_func(s, nullptr, [](void*, const char* message) {
    fmt::println(stderr, "{}", message);
  });

  if (tcc_compile_string(s, code.c_str()) == -1) {
    tcc_delete(s);
    return false;
  }

  if (tcc_output_file(s, output.c_str()) == -1) {
    tcc_delete(s);
    return false;
  }

  tcc_delete(s);
  return true;
}
