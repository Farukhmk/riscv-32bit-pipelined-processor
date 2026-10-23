# Fix 3A Results: Dedicated Branch Comparator

## 1. Executive Summary & Verdict

The goal of **Fix 3A (`fix3a-branch-comparator`)** was to eliminate the critical path identified in Fix 2:
$$\text{Forwarding Mux} \longrightarrow \text{ALU Operand Mux} \longrightarrow \text{ALU Adder/Comparator} \longrightarrow \text{ALU Result/Zero Mux} \longrightarrow \text{Branch/Jump Unit} \longrightarrow \text{redirect\_taken\_mem\_reg}$$

Fix 3A implemented a dedicated branch comparator inside `branch_jump_unit.sv`:
1. **Parallel Execution**: Equality (`rs1_val == rs2_val`), signed less-than (`$signed(rs1_val) < $signed(rs2_val)`), and unsigned less-than (`rs1_val < rs2_val`) are computed directly in parallel with the main ALU from the forwarded operands `rd1_fwd` and `rd2_fwd`.
2. **ALU Bypassed for Branches**: The main ALU (`alu.sv`), its operand multiplexers (`operand_muxes.sv`), and the 32-bit zero detector NOR tree are completely decoupled from branch resolution.
3. **Physical Path Cut**: The 12-level branch redirect path that dominated Fix 2 timing (slack -2.620 ns) was shortened to 4–5 levels and **completely removed from the failing paths list**.

### Timing Verdict:
* **14.5 ns constraint (68.97 MHz)**: **MET** ($\text{WNS} = \mathbf{+4.160\text{ ns}} \ge 0$, $\text{TNS} = 0.000\text{ ns}$, 0 failing endpoints).
* **12.0 ns constraint (83.33 MHz)**: **MET** ($\text{WNS} = \mathbf{+1.660\text{ ns}} \ge 0$, $\text{TNS} = 0.000\text{ ns}$, 0 failing endpoints). *(In Fix 2, 12 ns failed at -0.620 ns)*.
* **11.0 ns constraint (90.91 MHz)**: **MET** ($\text{WNS} = \mathbf{+0.660\text{ ns}} \ge 0$, $\text{TNS} = 0.000\text{ ns}$, 0 failing endpoints).
* **10.0 ns constraint (100.00 MHz)**: **NOT MET** ($\text{WNS} = \mathbf{-0.340\text{ ns}} < 0$, $\text{TNS} = -0.366\text{ ns}$, only **2 failing endpoints**). *(In Fix 2, 10 ns failed at -2.620 ns)*.
* **Maximum Operating Frequency ($F_{\max}$)**: **96.71 MHz** ($T_{\min} = 10.340\text{ ns}$).
  - Baseline was **66.40 MHz** ($T_{\min} = 15.060\text{ ns}$).
  - Fix 1 was **71.46 MHz** ($T_{\min} = 13.993\text{ ns}$).
  - Fix 2 was **79.24 MHz** ($T_{\min} = 12.620\text{ ns}$).
  - Fix 3A provides an additional **+17.47 MHz clock frequency increase (+22.05%)** over Fix 2, and **+30.31 MHz (+45.65%)** over baseline.
  - Across all 4 tested constraints (14.5 ns, 12.0 ns, 11.0 ns, 10.0 ns), calculated $F_{\max} = 1000 / (T - \text{WNS})$ is **identically 96.71 MHz**, demonstrating rock-solid timing stability.
* **100 MHz Timing Status**: **Near-closure (missed by only 0.340 ns)**. 1576 out of 1578 endpoints meet 100 MHz timing.

---

## 2. Comparison Table: Baseline vs. Fix 1 vs. Fix 2 vs. Fix 3A

All runs use identical hex preload files (`data_b0.hex`-`data_b3.hex`, `program.hex`), synthesis settings, and post-route analysis on the AMD Artix-7 `xc7a100tcsg324-1` FPGA.

| Metric | Baseline (`v0_baseline`) | Fix 1 (`fix1-branch-redirect`) | Fix 2 (`fix2-load-forwarding`) | Fix 3A (`fix3a-branch-comparator`) | Delta (Fix 3A vs Fix 2) | Status / Notes |
| :--- | :---: | :---: | :---: | :---: | :---: | :--- |
| **Timing @ 14.5 ns (68.97 MHz)** | | | | | | |
| - WNS (ns) | -0.560 | +0.507 | +1.880 | **+4.160** | **+2.280 ns** | **Timing MET** |
| - TNS (ns) | -31.950 | 0.000 | 0.000 | **0.000** | 0.000 ns | Zero violations |
| - Failing Endpoints | 119 | 0 | 0 | **0** | 0 | All 1578 endpoints pass |
| **Timing @ 12.0 ns (83.33 MHz)** | | | | | | |
| - WNS (ns) | -3.060 | -1.993 | -0.620 | **+1.660** | **+2.280 ns** | **TIMING MET** (Closure at 83.3 MHz) |
| - TNS (ns) | -382.304 | -7.010 | -0.620 | **0.000** | **+0.620 ns (-100%)** | Zero violations |
| - Failing Endpoints | 153 | 13 | 1 | **0** | **-1 (-100%)** | All 1578 endpoints pass |
| **Timing @ 11.0 ns (90.91 MHz)** | | | | | | |
| - WNS (ns) | UNVERIFIED | UNVERIFIED | UNVERIFIED | **+0.660** | - | **TIMING MET** (Closure at 90.9 MHz) |
| - TNS (ns) | UNVERIFIED | UNVERIFIED | UNVERIFIED | **0.000** | - | Zero violations |
| - Failing Endpoints | UNVERIFIED | UNVERIFIED | UNVERIFIED | **0** | - | All 1578 endpoints pass |
| **Timing @ 10.0 ns (100.00 MHz)** | | | | | | |
| - WNS (ns) | -5.060 | -3.993 | -2.620 | **-0.340** | **+2.280 ns (+87.0%)** | Missed by only 0.340 ns |
| - TNS (ns) | -721.513 | -62.232 | -3.181 | **-0.366** | **+2.815 ns (-88.5%)** | -99.95% vs baseline |
| - Failing Endpoints | 182 | 36 | 5 | **2** | **-3 (-60.0%)** | 99.87% endpoints meet timing |
| **Fmax & Throughput** | | | | | | |
| - Estimated $F_{\max}$ (MHz) | 66.40 MHz | 71.46 MHz | 79.24 MHz | **96.71 MHz** | **+17.47 MHz (+22.05%)** | **+45.65% vs baseline** |
| - Minimum Period $T_{\min}$ (ns)| 15.060 ns | 13.993 ns | 12.620 ns | **10.340 ns** | **-2.280 ns (-18.07%)** | Exact agreement across runs |
| **FPGA Utilization (xc7a100tcsg324-1)** | | | | | | |
| - Slice LUTs | 1,370 (2.16%) | 1,267 (2.00%) | 1,022 (1.61%) | **1,050** (1.66%) | +28 LUTs (+2.74%) | Modest comparator logic cost |
|   - LUT as Logic | 1,326 | 1,223 | 978 | **1,006** | +28 LUTs | Dedicated parallel comparator |
|   - LUT as Distributed RAM | 44 | 44 | 44 | **44** | 0 | Unchanged |
| - Slice Registers (FFs) | 487 (0.38%) | 520 (0.41%) | 552 (0.44%) | **552** (0.44%) | 0 FFs (0.00%) | Identical pipeline flops |
| - Occupied Slices | 388 (2.45%) | 366 (2.31%) | 312 (1.97%) | **340** (2.15%) | +28 Slices | Low density |
| - Block RAM (RAMB36E1) | 8 (5.93%) | 8 (5.93%) | 8 (5.93%) | **8** (5.93%) | 0 | Unchanged (4 DMEM, 4 IMEM) |
| - Total Power (W) | 0.144 W | 0.142 W | 0.137 W | **0.136 W** | -0.001 W | Measured at 14.5 ns routed |
|   - Dynamic Power (W) | 0.047 W | 0.044 W | 0.039 W | **0.039 W** | 0.000 W | |
|   - Static Power (W) | 0.098 W | 0.098 W | 0.098 W | **0.098 W** | 0.000 W | Device leakage |
| **Simulation Benchmark (`snake.c`)** | | | | | | |
| - Verification Status | Passed (Exit 0) | Passed (Exit 0) | Passed (Exit 0) | **Passed** (Exit 0) | Exact Match | Score 56 in 700 moves (identical) |
| - Total Instructions Retired | 11,555,161 | 11,555,161 | 11,555,161 | **11,555,161** | 0 | Exact match |
| - Total Clock Cycles | 17,333,139 | 19,581,331 | 21,194,198 | **21,194,198** | 0 (0.00%) | **Identical CPI to Fix 2** |
| - CPI | 1.500034 | 1.694596 | 1.834176 | **1.834176** | 0.000000 | Identical execution cycle count |
| - Load-Use Stalls | 1,281,590 | 1,281,590 | 2,894,457 | **2,894,457** | 0 | Identical stall behavior |
| - Taken Branches / Jumps | 2,248,192 | 2,248,192 | 2,248,192 | **2,248,192** | 0 | Identical flush behavior |
| - Wall-Clock Runtime (at $F_{\max}$) | 261.04 ms | 274.00 ms | 267.47 ms | **219.15 ms** | **-48.32 ms (-18.06%)** | **Fastest of ALL variants!** |
| - Effective Throughput ($F_{\max}/\text{CPI}$) | 44.27 MIPS | 42.17 MIPS | 43.20 MIPS | **52.73 MIPS** | **+9.53 MIPS (+22.06%)** | **Highest throughput achieved** |

---

## 3. The New Worst Path Family

### Elimination of Old Critical Path:
In Fix 2, the worst path was `u_exmem/rd_f_out_reg[2] -> redirect_taken_mem_reg/D` with slack **-2.620 ns**, 12 logic levels, and 12.492 ns delay.
In Fix 3A, `redirect_taken_mem_reg/D` has **zero timing violations** across all constraints:
- Setup slack at 10.0 ns is positive ($\ge 0$).
- Logic levels through the dedicated branch comparator dropped from 12 down to **4 levels**.

### New Worst Path Details (`worst_path_10ns.rpt`):
```text
Slack (VIOLATED) :        -0.340ns  (required time - arrival time)
  Source:                 u_exmem/rd_f_out_reg[1]/C
                            (rising edge-triggered cell FDRE clocked by clk  {rise@0.000ns fall@5.000ns period=10.000ns})
  Destination:            u_exmem/alu_result_out_reg[18]/D
                            (rising edge-triggered cell FDRE clocked by clk  {rise@0.000ns fall@5.000ns period=10.000ns})
  Path Group:             clk
  Path Type:              Setup (Max at Slow Process Corner)
  Requirement:            10.000ns  (clk rise@10.000ns - clk rise@0.000ns)
  Data Path Delay:        10.298ns  (logic 2.102ns (20.413%)  route 8.196ns (79.587%))
  Logic Levels:           8  (LUT3=1 LUT4=2 LUT6=5)
  Clock Path Skew:        -0.038ns
  Clock Uncertainty:      0.035ns

    Location             Delay type                Incr(ns)  Path(ns)    Netlist Resource(s)
  -------------------------------------------------------------------    -------------------
                         (clock clk rise edge)        0.000     0.000 r  
    SLICE_X15Y30         FDRE (Prop_fdre_C_Q)         0.456     5.867 r  u_exmem/rd_f_out_reg[1]/Q
                         net (fo=7, routed)           1.145     7.012    u_exmem/Q[1]
    SLICE_X19Y31         LUT6 (Prop_lut6_I1_O)        0.124     7.136 r  u_exmem/store_data_out[31]_i_7/O
                         net (fo=6, routed)           1.131     8.267    u_exmem/p_9_in
    SLICE_X20Y32         LUT6 (Prop_lut6_I1_O)        0.124     8.391 r  u_exmem/store_data_out[31]_i_3/O
                         net (fo=32, routed)          0.761     9.152    u_exmem/store_data_out[31]_i_3_n_0
    SLICE_X17Y34         LUT6 (Prop_lut6_I3_O)        0.124     9.276 f  u_exmem/store_data_out[1]_i_1/O
                         net (fo=7, routed)           1.083    10.359    u_muxes/rd2_fwd[1]
    SLICE_X26Y34         LUT3 (Prop_lut3_I1_O)        0.118    10.477 f  u_muxes/alu_result_out[1]_i_6/O
                         net (fo=89, routed)          1.580    12.057    u_idex/alu_b_ex[1]
    SLICE_X39Y37         LUT4 (Prop_lut4_I3_O)        0.354    12.411 r  u_idex/alu_result_out[22]_i_12/O
                         net (fo=3, routed)           0.722    13.133    u_idex/alu_result_out[22]_i_12_n_0
    SLICE_X41Y38         LUT4 (Prop_lut4_I2_O)        0.352    13.485 r  u_idex/alu_result_out[22]_i_9/O
                         net (fo=2, routed)           0.954    14.438    u_idex/alu_result_out[22]_i_9_n_0
    SLICE_X42Y39         LUT6 (Prop_lut6_I3_O)        0.326    14.764 r  u_idex/alu_result_out[18]_i_4/O
                         net (fo=1, routed)           0.820    15.584    u_idex/alu_result_out[18]_i_4_n_0
    SLICE_X35Y40         LUT6 (Prop_lut6_I4_O)        0.124    15.708 r  u_idex/alu_result_out[18]_i_1/O
                         net (fo=1, routed)           0.000    15.708    u_exmem/D[18]
    SLICE_X35Y40         FDRE                                         r  u_exmem/alu_result_out_reg[18]/D
```

### Analysis of the New Worst Path:
- **Family**: `exmem -> exmem` (ALU-to-ALU Back-to-Back Dependent Forwarding)
- **Startpoint**: `u_exmem/rd_f_out_reg[1]/C` (EX/MEM destination register index flop)
- **Endpoint**: `u_exmem/alu_result_out_reg[18]/D` (EX/MEM ALU result flop bit [18])
- **Datapath Delay**: 10.298 ns (Logic: 2.102 ns [20.4%], Route: 8.196 ns [79.6%])
- **Logic Levels**: 8
- **RTL Sequence**:
  1. `ex_mem_reg.sv`: `rd_mem[1]`
  2. `forwarding_unit.sv`: compares `rd_mem == rs2_ex`
  3. Forwarding mux: selects `rd2_fwd[1]`
  4. `operand_muxes.sv`: selects `alu_b_ex[1]`
  5. `alu.sv`: arithmetic carry and shifter logic computes `result[18]`
  6. `ex_mem_reg.sv`: latches into `alu_result_out_reg[18]`

This is the classic fundamental limit of a 5-stage RISC pipeline: EX-to-EX back-to-back forwarding through 32-bit arithmetic. It misses 100 MHz by merely **0.340 ns**.

---

## 4. Failing-Endpoint Family Classification @ 10.0 ns

At 10.0 ns (100.0 MHz), exactly **2 failing endpoints** exist in the entire processor (from `failing_paths_10ns_classified.csv`):

| Family | # Endpoints | Worst Slack (ns) | TNS Contribution (ns) | Logic Levels | Logic Delay (ns) | Route Delay (ns) | Startpoint Cell $\rightarrow$ Endpoint Cell | RTL Module & Signals Responsible |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: | :--- | :--- |
| **`exmem -> exmem`** | 1 | -0.340 | -0.340 | 8 | 2.102 (20.4%) | 8.196 (79.6%) | `u_exmem/rd_f_out_reg[1]` $\rightarrow$ `u_exmem/alu_result_out_reg[18]/D` | `ex_mem_reg.sv` (`rd_mem`) $\rightarrow$ `forwarding_unit.sv` $\rightarrow$ `operand_muxes.sv` $\rightarrow$ `alu.sv` $\rightarrow$ `ex_mem_reg.sv` (`alu_result_mem`) |
| **`idex -> exmem`** | 1 | -0.026 | -0.026 | 8 | 1.912 (19.2%) | 8.070 (80.8%) | `u_idex/rs2_f_out_reg[4]` $\rightarrow$ `u_exmem/alu_result_out_reg[17]/D` | `id_ex_reg.sv` (`rs2_f_ex`) $\rightarrow$ `forwarding_unit.sv` $\rightarrow$ `operand_muxes.sv` $\rightarrow$ `alu.sv` $\rightarrow$ `ex_mem_reg.sv` (`alu_result_mem`) |
| **Total** | **2** | **-0.340** | **-0.366** | - | - | - | - | - |

---

## 5. Verification & Correctness Evidence

1. **`sw/tests.c` (43 self-checking tests)**:
   - Status: **ALL 43 TESTS PASSED** (0 failures, Exit code 0).
   - Instructions: 109,256
   - Cycles: 149,260 (CPI = 1.366149)
   - Load-use stalls: 1,399
   - Taken branches/jumps: 12,867
2. **`sw/snake.c` (700 moves game limit)**:
   - Status: **PASSED** (Exit code 0, score 56 in 700 moves).
   - Instructions: **11,555,161** (exact match).
   - Cycles: **21,194,198** (CPI = 1.834176, exact match with Fix 2).
   - Load-use stalls: **2,894,457**
   - Taken branches/jumps: **2,248,192**
3. **Commit-Trace Verification (`tb_commit_trace.sv`)**:
   - Trace of every retired instruction (PC, opcode, rd, write data, store addr, store data) is **100% bit-for-bit identical to baseline**.
4. **Directed Hazard Test (`tb_hazard_test.sv`)**:
   - Status: **ALL 13 CHECKS PASSED** (0 errors).
