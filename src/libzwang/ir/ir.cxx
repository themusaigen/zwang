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

#include <ir/ir.hh>

using namespace zwang;
using namespace zwang::ir;

void basic_block::push_back(instruction* ins) {
  ins->bb = this;

  instructions_.push_back(ins);
}

void basic_block::insert_before(instruction* pos, instruction* ins) {
  ins->bb = this;

  instructions_.insert_before(pos, ins);
}

void basic_block::remove(instruction* ins) {
  ins->bb = nullptr;

  instructions_.remove(ins);
}

void function::push_back(basic_block* block) {
  block->parent_ = this;

  blocks_.push_back(block);
}

void function::insert_before(basic_block* pos, basic_block* block) {
  block->parent_ = this;

  blocks_.insert_before(pos, block);
}

void function::remove(basic_block* block) {
  block->parent_ = nullptr;

  blocks_.remove(block);
}
