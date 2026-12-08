# Apache License
# Version 2.0, January 2004
#
# Copyright (c) 2026 themusaigen
#
# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at
#
#     http://www.apache.org/licenses/LICENSE-2.0
#
# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

FMT_ROOT := $(patsubst %/,%,$(dir $(lastword $(MAKEFILE_LIST))))
FMT_VER := 12.2.1

FMT_SRC := $(FMT_ROOT)/$(FMT_VER)
FMT_INC := $(FMT_SRC)/include
FMT_BUILD := $(BUILD_DIR)/fmtlib

FMT_OBJ := $(FMT_BUILD)/format$(OBJ_EXT) $(FMT_BUILD)/os$(OBJ_EXT)

$(FMT_SRC):
	@echo [zwang] Downloading 'fmtlib'...
	$(Q)$(call IF_NOT_EXIST,$@/include/fmt/format.h,git clone --depth 1 --branch $(FMT_VER) https://github.com/fmtlib/fmt $(FMT_SRC))

$(FMT_BUILD)/%$(OBJ_EXT): $(FMT_SRC)/src/%.cc | $(FMT_SRC)
	@$(call MKDIR,$(dir $@))
	@echo [CXX] $@
	$(Q)$(CXX) $(CXXFLAGS) -isystem $(FMT_INC) -c $< -o $@

.PHONY: fmt-clean fmt-clean-all
fmt-clean:
	$(call RD,$(FMT_BUILD))

fmt-clean-all: fmt-clean
	$(call RD,$(FMT_SRC))
