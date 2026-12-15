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

TCC_ROOT := $(patsubst %/,%,$(dir $(lastword $(MAKEFILE_LIST))))

TCC_SRC := $(TCC_ROOT)/tinycc
TCC_LIB := $(TCC_SRC)/libtcc.a

$(TCC_SRC):
	@echo [zwang] Downloading 'libtcc'..)
	$(Q)$(call IF_NOT_EXIST,$@/tccgen.c,git clone --depth=1 https://repo.or.cz/tinycc.git $(TCC_SRC))

$(TCC_LIB): $(TCC_SRC)
	$(Q)cd $(TCC_SRC) && ./configure && $(MAKE) libtcc.a libtcc1.a


