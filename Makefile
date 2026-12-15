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
	IF_NOT_EXIST = if not exist "$(subst /,\,$(1))" $(2)
	WHERE := where
else
	SHELL := /bin/sh
	.SHELLFLAGS := -c
	MKDIR = mkdir -p "$(1)"
	RD = rm -rf "$(1)"
	IF_NOT_EXIST = if [ ! -e "$(1)" ]; then $(2); fi
	WHERE := command -v
endif

ifeq ($(V), 1)
    Q :=
else
    Q := @
endif

# Wtf hack that don't triggers trim trailing whitespace

empty :=
space := $(empty) $(empty)

#########################
# Project configuration
#########################

CLANGXX := $(shell $(WHERE) clang++ 2>/dev/null)
GXX := $(shell $(WHERE) g++ 2>/dev/null)
ifeq ($(strip $(CLANGXX)),)

ifeq ($(strip $(GXX)),)
$(error clang++/g++ not found)
else
	CXX = g++
endif

else
	CXX = clang++
endif

ifneq ($(CXX),clang++)
ifneq ($(CXX),g++)
$(error only clang++/g++ supported)
endif
endif

ifeq ($(OS),Windows_NT)
	TOOLCHAIN := msvc
	EXEC_EXT := .exe
ifeq ($(CXX),g++)
	LIB_EXT := .a
	OBJ_EXT := .o
else
	LIB_EXT := .lib
	OBJ_EXT := .obj
endif
	L_FLAG := -l
else
ifeq ($(CXX), g++)
	TOOLCHAIN := gnu
else
	TOOLCHAIN := llvm
endif
	EXEC_EXT :=
	OBJ_EXT := .o
	LIB_EXT := .a
	L_FLAG := -l:
endif

ifeq ($(TOOLCHAIN),msvc)

ifeq ($(CXX),clang++)
	AR = llvm-lib
	ARFLAGS = /OUT:
else
	AR = ar
	ARFLAGS = rcs
	ARFLAGS +=$(space)
endif

else ifeq ($(TOOLCHAIN),llvm)
	AR = llvm-ar
	ARFLAGS = rcs
	ARFLAGS +=$(space)
else ifeq ($(TOOLCHAIN),gnu)
	AR = ar
	ARFLAGS = rcs
	ARFLAGS +=$(space)
else
$(error Invalid toolchain: $(TOOLCHAIN))
endif

BUILD_TESTS ?= ON
BUILD_TYPE ?= Debug

ifeq ($(OS), Windows_NT)
	BUILD_WD := build-windows
else
	BUILD_WD := build-linux
endif
BUILD_DIR = $(BUILD_WD)/$(BUILD_TYPE)
BIN_DIR ?= bin

INCLUDE_DIRS = src/libzwang
SYSINCLUDE_DIRS =
SRC_DIRS = src/libzwang/source \
		   src/libzwang/util \
		   src/libzwang/lexer \
		   src/libzwang/diag \
		   src/libzwang/diag/emitters \
		   src/libzwang/ast \
		   src/libzwang/ast/visitors \
		   src/libzwang/parser \
		   src/libzwang/sema \
		   src/libzwang/codegen/c \
		   src/libzwang/backend/libtcc

TEST_DIRS = tests \
			tests/unit

SRC = $(foreach directory,$(SRC_DIRS),$(wildcard $(directory)/*.cxx))
OBJ = $(patsubst %.cxx,$(BUILD_DIR)/%$(OBJ_EXT),$(SRC))

TEST_SRC = $(foreach directory,$(TEST_DIRS),$(wildcard $(directory)/*.cxx))
TEST_OBJ = $(patsubst %.cxx,$(BUILD_DIR)/%$(OBJ_EXT),$(TEST_SRC))

.DEFAULT_GOAL = all

#########################
# Flags
#########################

CPPFLAGS = $(addprefix -I,$(INCLUDE_DIRS))
SYSCPPFLAGS = $(addprefix -isystem ,$(SYSINCLUDE_DIRS))
CXXFLAGS = -std=c++23 \
	-Wall \
    -Wextra \
    -Wpedantic

CXXWFLAGS = -Wshadow \
    -Wconversion \
    -Wsign-conversion \
    -Wimplicit-fallthrough \
    -Wnon-virtual-dtor \
    -Wold-style-cast \
    -Wnull-dereference \
    -Wdouble-promotion \
    -Wformat=2 \
    -Wswitch-enum

ifeq ($(BUILD_TYPE),Debug)
	CXXFLAGS += -O0 -g
else ifeq ($(BUILD_TYPE),Release)
	CXXFLAGS += -O2 -DNDEBUG
else
$(error Invalid build type: $(BUILD_TYPE), use 'Debug' or 'Release')
endif

FLAGS = $(CPPFLAGS) $(SYSCPPFLAGS) $(CXXFLAGS) $(CXXWFLAGS)

#########################
# Dependencies
#########################

-include third-party/fmtlib/Makefile
-include third-party/libtcc/Makefile

SYSINCLUDE_DIRS += $(FMT_INC)
SYSINCLUDE_DIRS += $(TCC_SRC)

#########################
# Targets
#########################

LIBZWANG = $(BUILD_DIR)/libzwang$(LIB_EXT)
ZWANGC = $(BIN_DIR)/zwangc$(EXEC_EXT)
TESTS = $(BUILD_DIR)/run_tests$(EXEC_EXT)

all: build

build: $(LIBZWANG) $(ZWANGC) $(if $(filter ON,$(BUILD_TESTS)), test)

$(LIBZWANG): $(OBJ) $(FMT_OBJ) $(TCC_LIB)
	@$(call MKDIR,$(dir $@))
	@echo [LD] $@
	$(Q)$(AR) $(ARFLAGS)$@ $^

$(ZWANGC): $(BUILD_DIR)/src/zwangc/main$(OBJ_EXT) $(LIBZWANG)
	@$(call MKDIR,$(dir $@))
	@echo [CXX] $@
	$(Q)$(CXX) $< -L$(BUILD_DIR) $(L_FLAG)libzwang$(LIB_EXT) -L$(TCC_SRC) $(L_FLAG)libtcc$(LIB_EXT) -ldl -lpthread -o $@

$(BUILD_DIR)/src/zwangc/main$(OBJ_EXT): src/zwangc/main.cxx
	@$(call MKDIR,$(dir $@))
	@echo [CXX] $@
	$(Q)$(CXX) $(FLAGS) -MMD -MP -c $< -o $@

ifeq ($(BUILD_TESTS),ON)
test: $(TESTS)
	@$(TESTS)

test-update: $(TESTS)
	@$(TESTS) --update

$(TESTS): $(TEST_OBJ) $(LIBZWANG)
	@$(call MKDIR,$(dir $@))
	@echo [CXX] $@
	$(Q)$(CXX) -L$(BUILD_DIR) $(L_FLAG)libzwang$(LIB_EXT) $^ -o $@
endif

#########################
# Compilation rules
#########################

define COMPILE_SOURCES
$(BUILD_DIR)/$(1)/%$(OBJ_EXT): $(1)/%.cxx $(TCC_LIB) | $(FMT_SRC)
	@$(call MKDIR,$$(dir $$@))
	@echo [CXX] $$@
	$(Q)$(CXX) $(FLAGS) $(2) -MMD -MP -c $$< -o $$@
endef

define COMPILE_RULE
$(BUILD_DIR)/$(1)/%$(OBJ_EXT): $(1)/%.cxx | $(FMT_SRC) $(TCC_SRC)
	@$(call MKDIR,$$(dir $$@))
	@echo [CXX] $$@
	$(Q)$(CXX) $(FLAGS) $(2) -MMD -MP -c $$< -o $$@
endef

$(foreach directory,$(SRC_DIRS),$(eval $(call COMPILE_SOURCES,$(directory),-DTCC_RUNTIME_DIR='"$(abspath $(TCC_SRC))"')))
$(foreach directory,$(TEST_DIRS),$(eval $(call COMPILE_RULE,$(directory),-Ithird-party/doctest -DGOLDEN_TESTS=\"$(abspath tests)/golden\")))

#########################
# DEP files
#########################

DEP_FILES := $(OBJ:$(OBJ_EXT)=.d) $(BUILD_DIR)/src/zwangc/main.d
-include $(DEP_FILES)

#########################
# Utilities
#########################

clean: fmt-clean
	$(call RD,$(BUILD_WD))
	$(call RD,$(BIN_DIR))

clean-all: clean fmt-clean-all

info:
	@echo $(TEST_DIRS)
	@echo $(TEST_SRC)

.PHONY: all clean build test test-update clean-all info
