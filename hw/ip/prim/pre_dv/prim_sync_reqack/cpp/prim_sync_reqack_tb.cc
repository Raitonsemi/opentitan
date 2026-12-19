// Copyright lowRISC contributors (OpenTitan project).
// Licensed under the Apache License, Version 2.0, see LICENSE for details.
// SPDX-License-Identifier: Apache-2.0

#include <functional>
#include <iostream>
#include <signal.h>
#include <string>
#include <vector>

#include "Vprim_sync_reqack_tb.h"
#include "sim_ctrl_extension.h"
#include "verilated_toplevel.h"
#include "verilator_sim_ctrl.h"

class PrimSyncReqAckTB : public SimCtrlExtension {
  using SimCtrlExtension::SimCtrlExtension;

 public:
  PrimSyncReqAckTB(prim_sync_reqack_tb *top);

  void OnClock(unsigned long sim_time);

 private:
  prim_sync_reqack_tb *top_;
};

// Constructor:
// - Set up top_ ptr
PrimSyncReqAckTB::PrimSyncReqAckTB(prim_sync_reqack_tb *top)
    : SimCtrlExtension{}, top_(top) {}

// Function called once every clock cycle from SimCtrl
void PrimSyncReqAckTB::OnClock(unsigned long sim_time) {
  if (top_->test_done_o) {
    VerilatorSimCtrl::GetInstance().RequestStop(top_->test_passed_o);
  }
}

int main(int argc, char **argv) {
  int ret_code;

  // Init verilog instance
  prim_sync_reqack_tb top;

  // Init sim
  VerilatorSimCtrl &simctrl = VerilatorSimCtrl::GetInstance();
  simctrl.SetTop(&top, &top.clk_i, &top.rst_ni,
                 VerilatorSimCtrlFlags::ResetPolarityNegative);

  // Create and register VerilatorSimCtrl extension
  PrimSyncReqAckTB primsyncreqacktb(&top);
  simctrl.RegisterExtension(&primsyncreqacktb);

  std::cout << "Simulation of REQ/ACK Synchronizer primitive" << std::endl
            << "============================================" << std::endl
            << std::endl;

  // Wave dump hook of the Makefile flow in this directory: the plusarg
  // +waves=<file> is the same as SimCtrl's --trace=<file>. Without the
  // plusarg the arguments are passed on unchanged.
  std::vector<std::string> args(argv, argv + argc);
  for (auto &arg : args) {
    if (arg.rfind("+waves=", 0) == 0) {
      arg = "--trace=" + arg.substr(7);
    }
  }
  std::vector<char *> args_c;
  for (auto &arg : args) {
    args_c.push_back(&arg[0]);
  }
  args_c.push_back(nullptr);

  // Get pass / fail from Verilator
  ret_code = simctrl.Exec(argc, args_c.data()).first;

  return ret_code;
}
