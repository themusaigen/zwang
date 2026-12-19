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

FMT_VER := 12.2.1
FMT_DIR := third-party/fmtlib/$(FMT_VER)

FMT_BUILD := $(BUILD_DIR)/libfmt
FMT_INC := $(FMT_DIR)/include
FMT_SRC := $(FMT_DIR)/src/format.cc $(FMT_DIR)/src/os.cc
FMT_OBJ := $(patsubst $(FMT_DIR)/src/%.cc,$(FMT_BUILD)/%$(OBJ_EXT),$(FMT_SRC))
FMT_STAMP := $(FMT_DIR)/include/fmt/core.h

ifeq ($(CLI),msvc)
	LIBFMT := $(FMT_BUILD)/fmt.lib
else
	LIBFMT := $(FMT_BUILD)/libfmt.a
endif

$(FMT_STAMP):
	@echo [zwang] Downloading 'fmtlib'...
	@$(call IF_NOT_EXIST,$(FMT_DIR)/include/fmt/core.h,git clone --depth 1 --branch $(FMT_VER) https://github.com/fmtlib/fmt $(FMT_DIR))

$(FMT_BUILD)/%$(OBJ_EXT): $(FMT_DIR)/src/%.cc | $(FMT_STAMP)
	@$(call MKDIR,$(dir $@))
	@echo [CXX] $@
	$(Q)$(COMPILE)

$(LIBFMT): $(FMT_OBJ)
	@$(call MKDIR,$(dir $@))
	@echo [AR] $@
	$(Q)$(ARCHIVE)

fmt-clean:
	$(call RD,$(FMT_BUILD))

fmt-clean-all:
	$(call RD,$(FMT_DIR))

.PHONY: fmt-clean fmt-clean-all

