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

[[nodiscard]]
auto tcc::initialize(u32 output_type) -> bool {
  state_ = tcc_new();
  if (state_ == nullptr) {
    return false;
  }

  tcc_set_options(state_, "-gdwarf");
  tcc_set_lib_path(state_, get_executable_dir().parent_path().string().c_str());
  tcc_set_output_type(state_, static_cast<int>(output_type));
  tcc_set_error_func(state_, nullptr, [](void*, const char* message) -> void {
    fmt::println(stderr, "{}", message);
  });

  return true;
}

[[nodiscard]]
auto tcc::compile(const string& code) -> bool {
  return tcc_compile_string(state_, code.c_str()) != -1;
}

[[nodiscard]]
auto tcc::output(const string& path) -> bool {
  return tcc_output_file(state_, path.c_str()) != -1;
}
