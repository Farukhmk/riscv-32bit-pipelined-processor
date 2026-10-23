# Baseline Snapshot (v0_baseline)

- **Date**: 2026-10-23
- **Tool**: AMD/Xilinx Vivado v2025.1 (64-bit, Build 6140274)
- **Target Device**: Xilinx Artix-7 xc7a100tcsg324-1 (Digilent Nexys A7-100T)
- **Top Module**: `rv32i_core_pipelined_full`
- **Active Constraint**: `core.xdc` (Nominal baseline: 14.500 ns / 68.966 MHz; Test constraint: 10.000 ns / 100.000 MHz)
- **Verified Benchmark**: `snake.c` (11,555,161 instructions, 17,333,139 cycles, CPI 1.500034)

## Directory Contents
- `rtl/`: Snapshot of the 19 SystemVerilog source files representing the unmodified baseline core architecture.
- `*.rpt`: Baseline reports for synthesis, placement, routing, timing, utilization, clocking, power, DRC, and methodology.
  - `timing_summary_14p5ns.rpt`: Full timing summary at 14.500 ns constraint (WNS = -0.560 ns, TNS = -31.950 ns).
  - `timing_summary_10ns.rpt`: Full timing summary at 10.000 ns constraint (WNS = -5.060 ns, TNS = -721.513 ns).
  - `timing_summary_15ns.rpt`: Timing summary at 15.000 ns constraint.
  - `top50_10ns.rpt`: Top 50 failing setup paths at 10.000 ns constraint.
  - `top50_14p5ns.rpt`: Top 50 failing setup paths at 14.500 ns constraint.
  - `worst_path_10ns.rpt`: Detailed path breakdown for the worst path at 10.000 ns.
  - `worst_path_14p5ns.rpt`: Detailed path breakdown for the worst path at 14.500 ns.
  - `utilization.rpt`: Post-route slice, LUT, FF, BRAM, and DSP utilization.
  - `utilization_hier.rpt`: Hierarchical utilization report.
  - `synth_utilization.rpt` & `synth_utilization_hier.rpt`: Post-synthesis utilization.
  - `power.rpt`: Vectorless post-route power analysis.
  - `methodology.rpt`: DRC and methodology compliance report.
  - `clock_utilization.rpt`: Clock buffers and routing utilization.
- `run_baseline.tcl`: Standalone Vivado batch Tcl script to reproduce synthesis and implementation from scratch.
