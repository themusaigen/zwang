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

#########################
# Tools
#########################

ifeq ($(OS),Windows_NT)
	SHELL := cmd.exe
	.SHELLFLAGS := /C
	MKDIR = if not exist "$(subst /,\,$(1))" mkdir "$(subst /,\,$(1))"
	RD = if exist "$(subst /,\,$(1))" rd /s /q "$(subst /,\,$(1))"
	IF_NOT_EXIST = if not exist "$(subst /,\,$(1))" ($(2))
	IF_EXIST = if exist "$(subst /,\,$(1))" ($(2))
	COPY = copy /y "$(subst /,\,$(1))" "$(subst /,\,$(2))" >NUL
	COPY_DIR = xcopy /e /i /y /q "$(subst /,\,$(1))" "$(subst /,\,$(2))" >NUL
	TOUCH = type nul > "$(subst /,\,$(1))"
	WHERE := where
else
	SHELL := /bin/sh
	.SHELLFLAGS := -c
	MKDIR = mkdir -p "$(1)"
	RD = rm -rf "$(1)"
	IF_NOT_EXIST = if [ ! -e "$(1)" ]; then $(2); fi
	IF_EXIST = if [ -e "$(1)" ]; then $(2); fi
	COPY = if [ -e "$(1)" ]; then mkdir -p "$$(dirname "$(2)")" && cp -f "$(1)" "$(2)"; fi
	COPY_DIR = if [ -d "$(1)" ]; then mkdir -p "$(2)" && cp -rf "$(1)/." "$(2)/"; fi
	TOUCH = touch "$(1)"
	WHERE := command -v
endif

ifeq ($(V), 1)
    Q :=
else
    Q := @
endif

#########################
# Project configuration
#########################

BIN_DIR := bin
BUILD_TYPE ?= debug

ifeq ($(BUILD_TYPE),debug)
	BUILD_TESTS ?= ON
else ifeq ($(BUILD_TYPE),release)
	BUILD_TESTS ?= OFF
else
$(error [zwang] unknown build type '$(BUILD_TYPE)'. Use 'debug' or 'release' instead.)
endif

ifeq ($(OS), Windows_NT)
	IS_WINDOWS := 1
	EXE_EXT := .exe

	ifneq ($(VSCMD_VER),)
		CXX := cl
		CLI := msvc
		BUILD_DIR := build-windows-msvc/$(BUILD_TYPE)
	else ifneq ($(shell where clang-cl.exe 2>NUL),)
		CXX := clang-cl
		CLI := msvc
		BUILD_DIR := build-windows-clang/$(BUILD_TYPE)
	else
		CXX := g++
		CLI := gnu
		BUILD_DIR := build-windows-mingw/$(BUILD_TYPE)
	endif
else
	IS_WINDOWS := 0
	EXE_EXT :=
	BUILD_DIR := build-linux/$(BUILD_TYPE)

	ifneq ($(shell which g++ 2>/dev/null),)
		CXX := g++
	else
		CXX := clang++
	endif

	CLI := gnu
endif

ifeq ($(CLI),msvc)
	OBJ_EXT := .obj
	LIB_EXT := .lib
	INC_FLAG := /I
	SYS_INC_FLAG := /external:W0 /external:I
	D_FLAG := /D

	CL_HELP := $(shell $(CXX) /? <NUL 2>&1)
	ifneq ($(findstring c++23|,$(CL_HELP)),)
		CXXFLAGS := /std:c++23
	else ifneq ($(findstring c++23preview,$(CL_HELP)),)
		CXXFLAGS := /std:c++23preview
	else
		CXXFLAGS := /std:c++latest
	endif

	ifeq ($(CXX),cl)
		CXXFLAGS += /Zc:preprocessor /wd4702
		ARCHIVER := lib
		DEPFLAGS :=
	else
		ARCHIVER := llvm-lib
		DEPFLAGS := /clang:-MMD /clang:-MP /clang:-MF /clang:$(@:.obj=.d)
	endif

	CXXFLAGS += /W4 /EHsc /nologo /utf-8
	CPPFLAGS := /Isrc/libzwang
	LDFLAGS :=

	ifeq ($(BUILD_TYPE),debug)
		CXXFLAGS += /Od /Z7
		LDFLAGS += /DEBUG
	else
		CXXFLAGS += /O2 /DNDEBUG
	endif

	COMPILE = $(CXX) $(CPPFLAGS) $(CXXFLAGS) $(DEPFLAGS) /c $< /Fo$@
	ARCHIVE = $(ARCHIVER) /nologo /out:$@ $^
	LINK = $(CXX) $^ /Fe$@ /link $(LDFLAGS)
	COMPILE_M = $(CXX) $(CPPFLAGS) $(CXXFLAGS) $(DEPFLAGS) /c $$< /Fo$$@
else
	OBJ_EXT := .o
	LIB_EXT := .a
	INC_FLAG := -I
	SYS_INC_FLAG = -isystem
	D_FLAG := -D

	ifeq ($(CXX),clang++)
		ARCHIVER := llvm-ar
	else
		ARCHIVER := ar
	endif

	CXXFLAGS := -std=c++23 -Wall -Wextra -Wpedantic
	CPPFLAGS := -Isrc/libzwang
	LDFLAGS := $(if $(filter 1,$(IS_WINDOWS)),-static,-ldl -lpthread)
	DEPFLAGS := -MMD -MP

	ifeq ($(BUILD_TYPE),debug)
		CXXFLAGS += -O0 -ggdb
	else
		CXXFLAGS += -O2 -DNDEBUG
	endif

	COMPILE = $(CXX) $(CPPFLAGS) $(CXXFLAGS) $(DEPFLAGS) -c $< -o $@
	ARCHIVE = $(ARCHIVER) rcs $@ $^
	LINK = $(CXX) $^ -o $@ $(LDFLAGS)
	COMPILE_M = $(CXX) $(CPPFLAGS) $(CXXFLAGS) $(DEPFLAGS) -c $$< -o $$@
endif

LIBZWANG_DIRS = src/libzwang/source \
		   src/libzwang/util \
		   src/libzwang/lexer \
		   src/libzwang/diag \
		   src/libzwang/diag/emitters \
		   src/libzwang/ast \
		   src/libzwang/ast/visitors \
		   src/libzwang/parser \
		   src/libzwang/sema \
		   src/libzwang/codegen/c \
		   src/libzwang/ir \
		   src/libzwang/ir/visitors \
		   src/libzwang/backend/libtcc

LIBZWANG_TESTS_DIRS = tests \
			tests/unit \
			tests/integration

LIBZWANG_SRC := $(foreach directory,$(LIBZWANG_DIRS),$(wildcard $(directory)/*.cxx))
LIBZWANG_OBJ := $(patsubst %.cxx,$(BUILD_DIR)/%$(OBJ_EXT),$(LIBZWANG_SRC))
LIBZWANG_HDR := $(foreach directory,$(LIBZWANG_DIRS),$(wildcard $(directory)/*.hh))
LIBZWANG := $(BIN_DIR)/libzwang$(LIB_EXT)

LIBZWANG_TESTS_SRC := $(foreach directory,$(LIBZWANG_TESTS_DIRS),$(wildcard $(directory)/*.cxx))
LIBZWANG_TESTS_OBJ := $(patsubst %.cxx,$(BUILD_DIR)/%$(OBJ_EXT),$(LIBZWANG_TESTS_SRC))
LIBZWANG_TESTS = $(BIN_DIR)/zwang_tests$(EXE_EXT)

CLANGD_TIDY ?= clangd-tidy
TIDY_JOBS ?= $(shell nproc 2>/dev/null || echo 1)

ZWANGC_SRC := src/zwangc/main.cxx
ZWANGC_OBJ := $(patsubst %.cxx,$(BUILD_DIR)/%$(OBJ_EXT),$(ZWANGC_SRC))
ZWANGC = $(BIN_DIR)/zwangc$(EXE_EXT)

-include third-party/fmtlib/Makefile
-include third-party/libtcc/Makefile

CPPFLAGS += $(SYS_INC_FLAG)$(FMT_INC) $(SYS_INC_FLAG)$(TCC_INC)

TCC_RUNTIME_STAMP := $(BIN_DIR)/.tcc-runtime

#########################
# Targets
#########################

.DEFAULT_GOAL = all

all: build

build: $(LIBZWANG) $(ZWANGC) tcc-runtime $(if $(filter ON,$(BUILD_TESTS)), test)

$(ZWANGC): $(ZWANGC_OBJ) $(LIBZWANG) $(LIBFMT) $(LIBTCC)
	@$(call MKDIR,$(dir $@))
	@echo [LD] $@
	$(Q)$(LINK)

$(LIBZWANG): $(LIBZWANG_OBJ)
	@$(call MKDIR,$(dir $@))
	@echo [AR] $@
	$(Q)$(ARCHIVE)

tcc-runtime: $(TCC_RUNTIME_STAMP)

$(TCC_RUNTIME_STAMP): $(LIBTCC)
	@$(call MKDIR,$(BIN_DIR)/include)
	@$(call MKDIR,$(BIN_DIR)/lib)
	@echo [zwang] Copying libtcc runtime to $(BIN_DIR)
ifeq ($(IS_WINDOWS),1)
	$(Q)$(call COPY,$(TCC_DLL),$(BIN_DIR)/)
	$(Q)$(call COPY_DIR,$(TCC_RUNTIME)/include,$(BIN_DIR)/include)
	$(Q)$(call COPY_DIR,$(TCC_RUNTIME)/lib,$(BIN_DIR)/lib)
else
	$(Q)$(call COPY,$(TCC_RUNTIME)/libtcc1.a,$(BIN_DIR))
	$(Q)$(call COPY_DIR,$(TCC_RUNTIME)/include,$(BIN_DIR)/include)
endif
	$(Q)$(call TOUCH,$@)

package: build | $(FMT_STAMP) $(TCC_STAMP)
	@$(call MKDIR,$(BIN_DIR)/licenses)
	$(Q)$(call COPY,LICENSE.txt,$(BIN_DIR)/LICENSE.txt)
	$(Q)$(call COPY,$(FMT_DIR)/LICENSE,$(BIN_DIR)/licenses/LICENSE-fmt.txt)
	$(Q)$(call COPY,third-party/doctest/LICENSE.txt,$(BIN_DIR)/licenses/LICENSE-doctest.txt)
	$(Q)$(call COPY,$(TCC_DIR)/COPYING,$(BIN_DIR)/licenses/LICENSE-tinycc.txt)

ifeq ($(BUILD_TESTS),ON)
test: $(LIBZWANG_TESTS) tcc-runtime $(ZWANGC)
	@$(LIBZWANG_TESTS)
	@./golden.py

test-update: $(LIBZWANG_TESTS) tcc-runtime $(ZWANGC)
	@$(LIBZWANG_TESTS)
	@./golden.py --update

$(LIBZWANG_TESTS): $(LIBZWANG_TESTS_OBJ) $(LIBZWANG) $(LIBFMT) $(LIBTCC)
	@$(call MKDIR,$(dir $@))
	@echo [LD] $@
	$(Q)$(LINK)
endif

#########################
# Compilation rules
#########################

$(BUILD_DIR)/src/zwangc/%$(OBJ_EXT): src/zwangc/%.cxx
	@$(call MKDIR,$(dir $@))
	@echo [CXX] $@
	$(Q)$(COMPILE)

define COMPILE_LIBZWANG_SRC
$(BUILD_DIR)/$(1)/%$(OBJ_EXT): $(1)/%.cxx
	@$(call MKDIR,$$(dir $$@))
	@echo [CXX] $$@
	$(Q)$(COMPILE_M)
endef

$(foreach directory,$(LIBZWANG_DIRS),$(eval $(call COMPILE_LIBZWANG_SRC,$(directory))))

CPPFLAGS += $(INC_FLAG)third-party/doctest
$(foreach directory,$(LIBZWANG_TESTS_DIRS),$(eval $(call COMPILE_LIBZWANG_SRC,$(directory))))

$(LIBZWANG_OBJ) $(ZWANGC_OBJ) $(LIBZWANG_TESTS_OBJ): | $(FMT_STAMP) $(TCC_STAMP)

#########################
# DEP files
#########################

DEP_FILES := $(LIBZWANG_OBJ:$(OBJ_EXT)=.d) $(ZWANGC_OBJ:$(OBJ_EXT)=.d) $(LIBZWANG_TESTS_OBJ:$(OBJ_EXT)=.d)
-include $(DEP_FILES)

#########################
# Utilities
#########################

clean: fmt-clean tcc-clean
	$(call RD,$(BUILD_DIR))
	$(call RD,$(BIN_DIR))

clean-all: clean fmt-clean-all tcc-clean-all
	$(call RD,build-linux)
	$(call RD,build-windows-msvc)
	$(call RD,build-windows-clang)
	$(call RD,build-windows-mingw)


compile_commands.json: $(FMT_STAMP) $(TCC_STAMP)
	bear -- $(MAKE) -B $(LIBZWANG_OBJ) $(ZWANGC_OBJ)

TIDY_FILES := $(LIBZWANG_HDR) $(LIBZWANG_SRC) $(ZWANGC_SRC)

tidy: compile_commands.json
	$(Q)$(CLANGD_TIDY) -p . -j $(TIDY_JOBS) --query-driver="$(CXX)" $(TIDY_FILES) > tidy.log

info:
	@echo BIN_DIR = $(BIN_DIR)
	@echo BUILD_TYPE = $(BUILD_TYPE)
	@echo BUILD_DIR = $(BUILD_DIR)
	@echo EXE_EXT = $(EXE_EXT)
	@echo OBJECT_EXT = $(OBJ_EXT)
	@echo LIB_EXT = $(LIB_EXT)
	@echo CXX = $(CXX)
	@echo CXXFLAGS = $(CXXFLAGS)
	@echo CPPFLAGS = $(CPPFLAGS)
	@echo ARCHIVER = $(ARCHIVER)
	@echo LDFLAGS = $(LDFLAGS)

.PHONY: all info build test test-update package clean clean-all tcc-runtime tidy
