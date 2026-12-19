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

TCC_DIR := third-party/libtcc/tcc
TCC_INC := $(TCC_DIR)/inc

ifeq ($(CXX),clang-cl)
	LIBTCC_C := clang
else
	LIBTCC_C := cl
endif

ifeq ($(IS_WINDOWS),1)
	TCC_RUNTIME := $(TCC_DIR)/win32
	TCC_LIB := $(TCC_DIR)/win32/libtcc.lib
	TCC_DLL := $(TCC_DIR)/win32/libtcc.dll
	LIBTCC := $(TCC_LIB)
	LIBTCC_BUILD := cd $(subst /,\,$(TCC_DIR))\win32 && build-tcc.bat -c $(LIBTCC_C) && $(ARCHIVER) /nologo /def:libtcc\libtcc.def /out:libtcc.lib /machine:x64
else
	TCC_RUNTIME := $(TCC_DIR)
	TCC_LIB := $(TCC_DIR)/libtcc.a
	TCC_DLL :=
	LIBTCC := $(TCC_LIB)
	LIBTCC_BUILD := cd $(TCC_DIR) && ./configure && $(MAKE) libtcc.a libtcc1.a
endif

TCC_STAMP := $(TCC_INC)/libtcc.h

$(TCC_DIR)/libtcc.h:
	@echo [zwang] Downloading 'libtcc'...
	@$(call IF_NOT_EXIST,$(TCC_DIR)/libtcc.h,git clone --depth 1 -b mob https://repo.or.cz/tinycc.git $(TCC_DIR))

$(TCC_STAMP): $(TCC_DIR)/libtcc.h
	@$(call MKDIR,$(TCC_INC))
	$(Q)$(call COPY,$<,$@)

$(LIBTCC): $(TCC_STAMP)
	$(LIBTCC_BUILD)

tcc-clean:
	$(call RD,$(TCC_INC))
	@$(call IF_NOT_EXIST,$(TCC_DIR)/Makefile,$(MAKE) -C $(TCC_DIR) distclean)

tcc-clean-all:
	$(call RD,$(TCC_DIR))

.PHONY: tcc-clean tcc-clean-all
