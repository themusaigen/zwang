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

#include <core/types/primitives.hh>

#if defined(DOCTEST_LIBRARY_INCLUDED)
  #include <ostream>
#endif

namespace zwang {
struct source_location {
  u32 line{1};
  u32 column{1};
};

inline auto operator==(const source_location& a,
                       const source_location& b) noexcept -> bool {
  return a.line == b.line && a.column == b.column;
}

#if defined(DOCTEST_LIBRARY_INCLUDED)
inline auto operator<<(std::ostream& os, const source_location& loc)
    -> std::ostream& {
  os << "{line: " << loc.line << ", column: " << loc.column << "}";
  return os;
}
#endif
} // namespace zwang
