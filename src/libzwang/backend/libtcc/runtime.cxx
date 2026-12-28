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

#include <core/types/array.hh>
#include <core/types/string.hh>

#ifdef _WIN32
  #include <windows.h>
#else
  #include <climits> // NOLINT
  #include <unistd.h>
#endif

[[nodiscard]]
auto zwang::get_executable_dir() -> path {
  // ref: https://stackoverflow.com/questions/1528298/get-path-of-executable
#ifdef _WIN32
  // TODO: tidy this when switch on Windows
  wchar_t path[MAX_PATH] = {0};
  GetModuleFileNameW(NULL, path, MAX_PATH);
  return path;
#else
  array<char, PATH_MAX> result{};
  ssize_t count = readlink("/proc/self/exe", result.data(), result.size());
  return string(result.data(), (count > 0) ? count : 0);
#endif
}
