# Copyright lowRISC contributors (OpenTitan project).
# Licensed under the Apache License, Version 2.0, see LICENSE for details.
# SPDX-License-Identifier: Apache-2.0
# ----------------------------------------------------------------------------
# REQ/ACK synchronizer Verilator testbench: one entry point with the same
# knobs as the other Raiton design repos (the FuseSoC flow of README.md is
# unchanged; this Makefile only calls it).
#
#   make                 build (FuseSoC + Verilator) and run the test, no waves
#   make WAVES=1         + FST waves                 -> work/verilator/waves.fst
#   make GUI_DUMP=1      + waves and RTL driver map for vupf-studio
#                          -> work/verilator/gui/waves.fst + ...__rtlmap.json
#   make gui             open that run in vupf-studio (browser); does the
#                        GUI_DUMP run first when there is none
#   make gtkwave         open the WAVES=1 run in GTKWave
#   make clean
#
# Tools: fusesoc / edalize as pinned in python-requirements.txt (FUSESOC=...),
# Verilator and vupf-studio from /etc/profile.d/asictools.sh, GCC 13.
# The test passes when the testbench prints SUCCESS and the model exits 0.
# ----------------------------------------------------------------------------
WAVES    ?= 0
GUI_DUMP ?= 0
PORT     ?= 0
GUI_HINT ?= 1
FUSESOC  ?= fusesoc
GCC13    ?= /opt/rh/gcc-toolset-13/root/usr

ROOT := $(abspath $(dir $(lastword $(MAKEFILE_LIST))))
REPO := $(abspath $(ROOT)/../../../../..)
VW   := $(ROOT)/work/verilator
CORE := lowrisc:dv_verilator:prim_sync_reqack_tb
TOP  := prim_sync_reqack_tb

.PHONY: all run verilator gui gtkwave clean help
all: run
run: verilator

DEP := $(ROOT)/rtl/prim_sync_reqack_tb.sv $(ROOT)/cpp/prim_sync_reqack_tb.cc \
       $(ROOT)/prim_sync_reqack_tb.core $(wildcard $(REPO)/hw/ip/prim/rtl/prim_sync_reqack*.sv)

# The FuseSoC generators (primgen) run "python3" from PATH: put the Python
# environment FUSESOC=/path/to/venv/bin/fusesoc comes from first.
FUSESOC_DIR := $(if $(findstring /,$(FUSESOC)),$(abspath $(dir $(FUSESOC))):,)

# Verilator 5 models need C++14 or newer (the core file asks for C++11, which
# Verilator 4 accepted); the last -std on the command line wins.
VOPTS = -CFLAGS -std=c++17
# --no-export: compile the sources where they are, so that the RTL driver map
# points into this checkout and not into a copy in the build tree.
BUILD = mkdir -p $(VW) && cd $(REPO) && PATH=$(FUSESOC_DIR)$(GCC13)/bin:$$PATH $(FUSESOC) --cores-root=. run \
        --no-export --setup --build --build-root=$(1) $(CORE) --verilator_options='$(VOPTS) $(2)' \
        > $(1).build.log 2>&1 || { tail -30 $(1).build.log; exit 1; }

# two models: the one of the core file (FST tracing is compiled in, --trace or
# +waves=<file> turns it on) and the same with --rtl-backtrace for vupf-studio
$(VW)/sim/default-verilator/V$(TOP): $(DEP) ; $(call BUILD,$(VW)/sim,)
$(VW)/gui/default-verilator/V$(TOP): $(DEP) ; $(call BUILD,$(VW)/gui,--rtl-backtrace)

ifeq ($(GUI_DUMP),1)
  VMODEL := gui
  VARGS  := +waves=$(VW)/gui/waves.fst
else ifeq ($(WAVES),1)
  VMODEL := sim
  VARGS  := +waves=$(VW)/waves.fst
else
  VMODEL := sim
  VARGS  :=
endif

verilator: $(VW)/$(VMODEL)/default-verilator/V$(TOP)
	cd $(VW) && set -o pipefail && ./$(VMODEL)/default-verilator/V$(TOP) $(VARGS) | tee sim.log
	@grep -q "^SUCCESS:" $(VW)/sim.log && ! grep -q "^ERROR:" $(VW)/sim.log \
	  && echo "=== Verilator prim_sync_reqack_tb: PASSED" \
	  || { echo "=== Verilator prim_sync_reqack_tb: FAILED"; exit 1; }
ifeq ($(GUI_DUMP)$(GUI_HINT),11)
	@echo "=== open it with:  make gui"
endif

# ---------------------------------------------------------------- vupf-studio
GUI_SCOPE ?= TOP.$(TOP).u_prim_sync_reqack_data
GUI_FST   := $(VW)/gui/waves.fst
RTLMAP    := $(VW)/gui/default-verilator/V$(TOP)__rtlmap.json
# FuseSoC runs Verilator in the build directory, so the source paths in the
# driver map are relative to it (../../../../../../rtl/...): that directory is
# a source root too. An explicit --src-root replaces vupf-studio's default
# (the map's srcdir), so both are given; without it the source pane and the
# trace show no source text.
GUI_SRC    = --src-root $(REPO) --src-root $(VW)/gui/default-verilator
GUI_CMD    = vupf-studio $(GUI_FST) --map $(RTLMAP) $(GUI_SRC) --port $(PORT) \
             --show-scope $(GUI_SCOPE) --sim fork --sim-bin $(VW)/gui/default-verilator/V$(TOP) \
             --sim-arg +waves=$(GUI_FST)

$(GUI_FST): $(VW)/gui/default-verilator/V$(TOP)
	@echo "=== make gui: no up-to-date GUI dump, running  make GUI_DUMP=1  first"
	@$(MAKE) --no-print-directory -f $(ROOT)/Makefile GUI_DUMP=1 GUI_HINT=0 verilator

gui: $(GUI_FST)
	@echo "=== make gui: vupf-studio on $(GUI_FST); Ctrl-C here stops it"
	@$(GUI_CMD)

GTK_WAVE = $(firstword $(wildcard $(VW)/waves.fst $(GUI_FST)))
gtkwave:
	@test -n "$(GTK_WAVE)" || { echo "no waves yet: run  make WAVES=1  first"; exit 1; }
	gtkwave $(GTK_WAVE) &

clean:
	rm -rf $(ROOT)/work

help:
	@sed -n '5,21p' $(ROOT)/Makefile
