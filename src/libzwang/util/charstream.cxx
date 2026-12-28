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

#include <util/charstream.hh>

#include <algorithm>

using namespace zwang;

[[nodiscard]]
auto charstream::decode() const noexcept -> maybe<decoded_char> {
  if (eof()) {
    return nothing();
  }

  const u8 b0{static_cast<u8>(content_[offset_])};
  if (b0 < 0x80) {
    return some(decoded_char{.codepoint = b0, .len = 1, .valid = true});
  }

  u8 state{utf8::accept};

  char32_t codepoint{};
  const u8 capacity{
      static_cast<u8>(std::min<usz>(4U, content_.size() - offset_))};
  for (u8 i = 0; i < capacity; ++i) {
    const u8 byte = static_cast<u8>(content_[offset_ + i]);
    switch (utf8::decode(state, codepoint, byte)) {
    case utf8::accept:
      return some(
          decoded_char{.codepoint = codepoint, .len = ++i, .valid = true});
    case utf8::reject:
      return some(decoded_char{.codepoint = 0xFFFDU, .len = 1, .valid = false});
    default:
      break;
    }
  }

  return some(decoded_char{.codepoint = 0xFFFDU, .len = 1, .valid = false});
}
