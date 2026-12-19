REQ/ACK Synchronizer Verilator Testbench
=======================================

This directory contains a basic, scratch Verilator testbench targeting
functional verification of the REQ/ACK synchronizer primitive during
development.

How to build and run the testbench
----------------------------------

From the OpenTitan top level execute

   ```sh
   fusesoc --cores-root=. run --setup --build \
     lowrisc:dv_verilator:prim_sync_reqack_tb
   ```
to build the testbench and afterwards

   ```sh
   ./build/lowrisc_dv_verilator_prim_sync_reqack_tb_0/default-verilator/Vprim_sync_reqack_tb \
     --trace
   ```
to run it.

Details of the testbench
------------------------

- `rtl/prim_sync_reqack_tb.sv`: SystemVerilog testbench, instantiates and
  drives the DUT, counts handshakes in both domains, signals test end and
  result (pass/fail) to C++ via output ports. Change this file to e.g.
  for a different clock ratio or more transactions.
- `cpp/prim_sync_reqack_tb.cc`: Contains main function and instantiation of
  SimCtrl, reads output ports of DUT and signals simulation termination to
  Verilator.

Waves / vupf-studio
-------------------

The `Makefile` in this directory wraps the FuseSoC commands above (build
directory: `work/verilator/`, not tracked) with the knobs used in the other
Raiton design repos:

   ```sh
   cd hw/ip/prim/pre_dv/prim_sync_reqack
   make                # build and run the test, no waves
   make WAVES=1        # + FST waves -> work/verilator/waves.fst (make gtkwave)
   make GUI_DUMP=1     # model built with --rtl-backtrace, dump for vupf-studio:
                       #   work/verilator/gui/waves.fst + Vprim_sync_reqack_tb__rtlmap.json
   make gui            # open that dump in vupf-studio (does the GUI_DUMP run first if needed)
   ```

`fusesoc` must be the lowRISC version pinned in `python-requirements.txt`; if
it is in a virtual environment that is not active, pass it as
`make FUSESOC=/path/to/venv/bin/fusesoc ...`. The run passes when the
testbench prints `SUCCESS:` and the model exits with status 0. The model takes
`+waves=<file>` as a synonym of SimCtrl's `--trace=<file>`. The Makefile adds
`-CFLAGS -std=c++17` because Verilator 5 no longer builds with the `-std=c++11`
of the core file.
