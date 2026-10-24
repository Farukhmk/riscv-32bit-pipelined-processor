# Normalized Frequency Sweep Results across Core Variants (`sweep_results.md`)

## 1. Executive Summary

This report documents the normalized frequency sweep across all five microarchitecture variants of the 32-bit pipelined RISC-V processor (`v0_baseline`, `fix1-registered-branch-redirect`, `fix2-registered-load-forwarding`, `fix3a-branch-comparator`, `fix3b-decode-jal`).

Every variant was synthesized, placed, physically optimized, routed, and reported under an **identical, high-effort physical design flow** on the target FPGA (`xc7a100tcsg324-1`):
* `synth_design -top rv32i_core_pipelined_full -part xc7a100tcsg324-1`
* `opt_design`
* `place_design -directive ExtraTimingOpt`
* `phys_opt_design` (post-place)
* `route_design -directive Explore`
* `phys_opt_design` (post-route)
* Sweep clock period targets from high to low: `15.0, 14.0, 13.0, 12.0, 11.0, 10.0, 9.5, 9.0, 8.5 ns`.
* Per the project methodology, the downward sweep halted at the first failing period ($WNS < 0$).
* For each variant's best met period and first failing period, three placement directives (`ExtraTimingOpt`, `Explore`, `Default`) were evaluated from the post-opt checkpoint.
* All cycle counts and CPI numbers were verified by re-running the full 11,555,161-instruction `snake.c` benchmark on each variant in cycle-accurate Verilator simulations.

---

## 2. Master Comparison Table

> **Note on Metric Definitions**:
> * **Best Met Period**: Lowest clock period achieving $WNS \ge 0.000\text{ ns}$ (0 failing endpoints) under native implementation.
> * **$F_{\max\_met}$**: Maximum certified operating frequency meeting setup timing, calculated strictly as $1000 / T_{\text{best\_met}}$.
> * **Cycles & CPI**: Verified empirically by running `snake.c` to completion (Score 56, 700 moves, 11,555,161 instructions).
> * **MIPS**: Effective compute throughput in Million Instructions Per Second ($F_{\max\_met} / \text{CPI}$).
> * **Identical-Frequency Power**: Total on-chip power measured at the common clock period of **15.0 ns (66.667 MHz)** across all variants.

| Architecture Variant | Best Met Period (ns) | $F_{\max\_met}$ (MHz) | snake.c Cycles | Verified CPI | Effective MIPS | Slice LUTs | Slice FFs | Total Power @ Best Met | Total Power @ 66.7 MHz (15.0 ns) |
|---|---|---|---|---|---|---|---|---|---|
| **v0_baseline** | 14.0 ns | 71.43 MHz | 17,333,139 | 1.500034 | **47.62 MIPS** | 1394 | 487 | 0.149 W | **0.145 W** |
| **Fix 1** (Reg Branch Redirect) | 12.0 ns | 83.33 MHz | 19,581,331 | 1.694596 | **49.17 MIPS** | 1372 | 520 | 0.153 W | **0.139 W** |
| **Fix 2** (Cut DMem Comb) | 9.5 ns | 105.26 MHz | 21,194,198 | 1.834176 | **57.39 MIPS** | 1078 | 552 | 0.161 W | **0.136 W** |
| **Fix 3A** (Dedicated BJU Comp) | 8.5 ns | 117.65 MHz | 21,194,198 | 1.834176 | **64.14 MIPS** | 1102 | 552 | 0.170 W | **0.136 W** |
| **Fix 3B** (ID JAL Decode) | 9.5 ns | 105.26 MHz | 20,407,718 | 1.766113 | **59.60 MIPS** | 1104 | 560 | 0.163 W | **0.136 W** |

### One-Sentence Architectural Comparison with Baseline
* **Fix 1**: Registers the branch redirect to cut the critical path from imem/PC, lifting $F_{\max}$ from 71.43 MHz to 83.33 MHz (+16.7% frequency, +3.3% MIPS) at the cost of increasing CPI from 1.500 to 1.695 due to an added branch redirect bubble.
* **Fix 2**: Eliminates combinational BRAM load forwarding into the ALU and branch unit, enabling timing closure at 105.26 MHz (+47.4% frequency, +20.5% MIPS) despite a higher CPI of 1.834 from mandatory 2-cycle load-use stalls.
* **Fix 3A**: Decouples conditional branch evaluation from the ALU into a dedicated comparator, achieving the highest frequency at 117.65 MHz (+64.7% frequency, +34.7% MIPS) with identical CPI to Fix 2.
* **Fix 3B**: Resolves direct JAL jumps in decode to recover 786,480 cycles on `snake.c` (CPI improved from 1.834 to 1.766), delivering 59.60 MIPS (+25.2% MIPS over baseline) while placing next-PC generation back on the imem interface path.

---

## 3. Power Consumption Comparison at Identical Frequency

Power figures can only be compared fairly at an identical clock frequency. The highest clock period common to all five variants evaluated in this sweep is **15.000 ns (66.667 MHz)**:

| Variant | Clock Period | Operating Frequency | Dynamic Power (W) | Device Static Power (W) | Total On-Chip Power (W) | $\Delta$ vs Baseline |
|---|---|---|---|---|---|---|
| **v0_baseline** | 15.000 ns | 66.667 MHz | 0.047 W | 0.098 W | **0.145 W** | Baseline (0.0%) |
| **Fix 1** | 15.000 ns | 66.667 MHz | 0.041 W | 0.098 W | **0.139 W** | -4.1% |
| **Fix 2** | 15.000 ns | 66.667 MHz | 0.038 W | 0.098 W | **0.136 W** | -6.2% |
| **Fix 3A** | 15.000 ns | 66.667 MHz | 0.038 W | 0.098 W | **0.136 W** | -6.2% |
| **Fix 3B** | 15.000 ns | 66.667 MHz | 0.038 W | 0.098 W | **0.136 W** | -6.2% |

> **Power Insight**: Removing the combinational load forwarding multiplexers in Fix 2 reduced dynamic switching power from 0.047 W down to 0.038 W at 66.7 MHz, saving 6.2% total power while decreasing LUT utilization by over 300 LUTs.

---

## 4. Variant Detailed Analysis

### 4.1 Variant: `v0_baseline`
* **Source**: `baseline_results/v0_baseline/rtl`
* **Best Met Period**: **14.0 ns** (71.43 MHz, WNS = +0.026 ns, 0 failing endpoints)
* **First Failing Period**: **13.0 ns** (WNS = -0.722 ns, TNS = -26.320 ns, 55 failing endpoints)
* **Hardware Complexity**: 1394 Slice LUTs, 487 Slice FFs
* **Benchmark Performance**: 17,333,139 cycles / 11,555,161 instructions = **1.500034 CPI** -> **47.62 MIPS**

#### Placement Directives Spread:
| Period | Placement Directive | WNS (ns) | TNS (ns) | Failing Endpoints | Timing Status |
|---|---|---|---|---|---|
| 14.0 ns | `ExtraTimingOpt` | **+0.026** | 0.000 | 0 | **MET** |
| 14.0 ns | `Explore` | -0.400 | -12.772 | 85 | VIOLATED |
| 14.0 ns | `Default` | **+0.013** | 0.000 | 0 | **MET** |
| 13.0 ns | `ExtraTimingOpt` | -0.722 | -26.320 | 55 | VIOLATED |
| 13.0 ns | `Explore` | -0.722 | -43.584 | 117 | VIOLATED |
| 13.0 ns | `Default` | -0.735 | -40.183 | 119 | VIOLATED |

#### Critical Path at Best Met Period (14.0 ns):
* **Startpoint**: `u_dmem/g_bank[3].mem_reg/CLKARDCLK` (Data Memory BRAM)
* **Endpoint**: `imm_ext_out_reg[0]_i_2/ADDRARDADDR[3]` (Instruction Memory BRAM address pin)
* **Path Delay**: 13.914 ns (Logic: 4.768 ns / 34.3%, Route: 9.146 ns / 65.7%), 13 logic levels
* **RTL Signals Responsible**: `u_dmem` read output -> byte alignment mux -> WB stage writeback mux -> operand forwarding mux (`u_idex/alu_a_ex[1]`) -> ALU adder carry chain (`u_alu/result0_carry`) -> branch condition generation -> PC next multiplexer -> Instruction memory address (`ADDRARDADDR`).

---

### 4.2 Variant: `fix1-registered-branch-redirect`
* **Source**: git branch `fix1-registered-branch-redirect`
* **Best Met Period**: **12.0 ns** (83.33 MHz, WNS = +0.115 ns, 0 failing endpoints)
* **First Failing Period**: **11.0 ns** (WNS = -0.004 ns, TNS = -0.004 ns, 1 failing endpoint)
* **Hardware Complexity**: 1372 Slice LUTs, 520 Slice FFs
* **Benchmark Performance**: 19,581,331 cycles / 11,555,161 instructions = **1.694596 CPI** -> **49.17 MIPS**

#### Placement Directives Spread:
| Period | Placement Directive | WNS (ns) | TNS (ns) | Failing Endpoints | Timing Status |
|---|---|---|---|---|---|
| 12.0 ns | `ExtraTimingOpt` | **+0.115** | 0.000 | 0 | **MET** |
| 12.0 ns | `Explore` | **+0.070** | 0.000 | 0 | **MET** |
| 12.0 ns | `Default` | **+0.061** | 0.000 | 0 | **MET** |
| 11.0 ns | `ExtraTimingOpt` | -0.004 | -0.004 | 1 | VIOLATED |
| 11.0 ns | `Explore` | -0.601 | -0.601 | 1 | VIOLATED |
| 11.0 ns | `Default` | -0.852 | -0.852 | 1 | VIOLATED |

#### Critical Path at Best Met Period (12.0 ns):
* **Startpoint**: `u_dmem/g_bank[1].mem_reg/CLKARDCLK` (Data Memory BRAM)
* **Endpoint**: `redirect_taken_mem_reg/D` (Registered redirect flip-flop)
* **Path Delay**: 11.785 ns (Logic: 3.818 ns / 32.4%, Route: 7.967 ns / 67.6%), 11 logic levels
* **RTL Signals Responsible**: `u_dmem` BRAM data output -> byte alignment -> WB forwarding multiplexer -> ALU operand multiplexer -> ALU comparator logic -> `redirect_taken_mem_reg/D`. Registering the redirect eliminated the second half of the path to `imem`, but left the combinational DMem-to-EX comparator intact.

---

### 4.3 Variant: `fix2-registered-load-forwarding`
* **Source**: git branch `fix2-registered-load-forwarding`
* **Best Met Period**: **9.5 ns** (105.26 MHz, WNS = +0.029 ns, 0 failing endpoints)
* **First Failing Period**: **9.0 ns** (WNS = -0.213 ns, TNS = -0.213 ns, 1 failing endpoint)
* **Hardware Complexity**: 1078 Slice LUTs, 552 Slice FFs
* **Benchmark Performance**: 21,194,198 cycles / 11,555,161 instructions = **1.834176 CPI** -> **57.39 MIPS**

#### Placement Directives Spread:
| Period | Placement Directive | WNS (ns) | TNS (ns) | Failing Endpoints | Timing Status |
|---|---|---|---|---|---|
| 9.5 ns | `ExtraTimingOpt` | **+0.029** | 0.000 | 0 | **MET** |
| 9.5 ns | `Explore` | -0.134 | -0.134 | 1 | VIOLATED |
| 9.5 ns | `Default` | -0.176 | -0.176 | 1 | VIOLATED |
| 9.0 ns | `ExtraTimingOpt` | -0.213 | -0.213 | 1 | VIOLATED |
| 9.0 ns | `Explore` | -0.088 | -0.088 | 1 | VIOLATED |
| 9.0 ns | `Default` | -0.535 | -0.535 | 1 | VIOLATED |

#### Critical Path at Best Met Period (9.5 ns):
* **Startpoint**: `u_idex/rs2_f_out_reg[0]/C` (ID/EX pipeline register)
* **Endpoint**: `redirect_taken_mem_reg/D` (Registered redirect flip-flop)
* **Path Delay**: 9.471 ns (Logic: 1.820 ns / 19.2%, Route: 7.651 ns / 80.8%), 11 logic levels
* **RTL Signals Responsible**: `u_idex/rs2_f_out_reg` -> EX forwarding comparison -> operand multiplexer -> ALU comparator (`u_idex/alu_b_ex`) -> ALU zero/result multiplexing -> branch condition logic -> `redirect_taken_mem_reg/D`. DMem BRAM read path completely eliminated.

---

### 4.4 Variant: `fix3a-branch-comparator`
* **Source**: git branch `fix3a-branch-comparator`
* **Best Met Period**: **8.5 ns** (117.65 MHz, WNS = +0.044 ns, 0 failing endpoints)
* **First Failing Period**: None encountered down to the 8.5 ns sweep limit!
* **Hardware Complexity**: 1102 Slice LUTs, 552 Slice FFs
* **Benchmark Performance**: 21,194,198 cycles / 11,555,161 instructions = **1.834176 CPI** -> **64.14 MIPS**

#### Placement Directives Spread:
| Period | Placement Directive | WNS (ns) | TNS (ns) | Failing Endpoints | Timing Status |
|---|---|---|---|---|---|
| 8.5 ns | `ExtraTimingOpt` | **+0.044** | 0.000 | 0 | **MET** |
| 8.5 ns | `Explore` | **+0.095** | 0.000 | 0 | **MET** |
| 8.5 ns | `Default` | **+0.183** | 0.000 | 0 | **MET** |

#### Critical Path at Best Met Period (8.5 ns):
* **Startpoint**: `u_exmem/rd_f_out_reg[4]/C` (EX/MEM pipeline register)
* **Endpoint**: `u_exmem/alu_result_out_reg[0]/D` (EX/MEM pipeline register)
* **Path Delay**: 8.481 ns (Logic: 2.299 ns / 27.1%, Route: 6.182 ns / 72.9%), 11 logic levels
* **RTL Signals Responsible**: `u_exmem/rd_f_out_reg` -> EX/MEM forwarding match -> operand muxing (`u_muxes/rd2_fwd[15]`) -> ALU arithmetic carry chain (`u_idex/alu_result_out_reg[0]_i_28`) -> ALU result register latch. Branch comparator is decoupled from ALU, leaving intra-EX arithmetic as the limiting path.

---

### 4.5 Variant: `fix3b-decode-jal`
* **Source**: git branch `fix3b-decode-jal`
* **Best Met Period**: **9.5 ns** (105.26 MHz, WNS = +0.094 ns, 0 failing endpoints)
* **First Failing Period**: **9.0 ns** (WNS = -0.115 ns, TNS = -0.717 ns, 11 failing endpoints)
* **Hardware Complexity**: 1104 Slice LUTs, 560 Slice FFs
* **Benchmark Performance**: 20,407,718 cycles / 11,555,161 instructions = **1.766113 CPI** -> **59.60 MIPS**

#### Placement Directives Spread:
| Period | Placement Directive | WNS (ns) | TNS (ns) | Failing Endpoints | Timing Status |
|---|---|---|---|---|---|
| 9.5 ns | `ExtraTimingOpt` | **+0.094** | 0.000 | 0 | **MET** |
| 9.5 ns | `Explore` | **+0.006** | 0.000 | 0 | **MET** |
| 9.5 ns | `Default` | **+0.029** | 0.000 | 0 | **MET** |
| 9.0 ns | `ExtraTimingOpt` | -0.115 | -0.717 | 11 | VIOLATED |
| 9.0 ns | `Explore` | -0.097 | -0.318 | 6 | VIOLATED |
| 9.0 ns | `Default` | -0.316 | -4.450 | 30 | VIOLATED |

#### Critical Path at Best Met Period (9.5 ns):
* **Startpoint**: `u_memwb/rd_f_out_reg[4]/C` (MEM/WB pipeline register)
* **Endpoint**: `imm_ext_i_11/ADDRARDADDR[9]` (Instruction Memory BRAM address pin)
* **Path Delay**: 8.718 ns (Logic: 2.273 ns / 26.1%, Route: 6.445 ns / 73.9%), 9 logic levels
* **RTL Signals Responsible**: `u_memwb/rd_f_out_reg` -> MEM/WB forwarding comparison -> operand forwarding mux -> BJU comparator -> `redirect_taken_mem` signal -> ID stage next-PC multiplexer (`pc_src_mux`) -> `imem` BRAM address pin (`ADDRARDADDR`).

---

## 5. Summary & Conclusions

1. **Physical Bottleneck Evolution**:
   * In `v0_baseline`, the processor is bounded by a single combinational loop spanning BRAM read, byte alignment, forwarding, ALU, branch comparator, PC generation, and BRAM instruction fetch (14.0 ns limit, 71.43 MHz).
   * In `Fix 1`, registering the redirect cuts the PC/imem segment, advancing timing to 12.0 ns (83.33 MHz).
   * In `Fix 2`, cutting the BRAM load forwarding eliminates the memory read latency from execution, leaping to 9.5 ns (105.26 MHz).
   * In `Fix 3A`, decoupling the branch comparator from the ALU result multiplexer achieves the highest raw frequency of **117.65 MHz (8.5 ns)**.
   * In `Fix 3B`, moving JAL resolution to decode saves 786,480 cycles (improving CPI to 1.766), achieving **59.60 MIPS** at 105.26 MHz.
2. **Throughput Winner**:
   * In raw instruction throughput (MIPS), **Fix 3A** leads with **64.14 MIPS** (+34.7% over baseline) due to its 117.65 MHz frequency.
   * **Fix 3B** delivers the lowest execution cycle count (20,407,718 cycles) and the lowest CPI among the high-frequency designs (1.766) with **59.60 MIPS** (+25.2% over baseline).
