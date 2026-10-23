# Fix 2 Results: Registered Load Forwarding

## 1. Executive Summary & Verdict

The goal of **Fix 2 (`fix2-registered-load-forwarding`)** was to eliminate the critical combinational path remaining after Fix 1:
$$\text{u\_dmem BRAM clk-to-out} \longrightarrow \text{byte align} \longrightarrow \text{WB forwarding} \longrightarrow \text{ALU / branch comparator}$$

Fix 2 implemented registered load forwarding:
1. **Registered Signal**: The WB stage multiplexer for forwarding (`fwd_data_wb`) now selects `mem_rdata_wb` (the registered copy from `mem_wb_reg.sv`) instead of the combinational BRAM output `mem_rdata_mem`.
2. **Dependent Stalling**: The hazard detection unit (`hazard_detection_unit.sv`) stalls the pipeline whenever a load is in EX *or* in MEM and its destination `rd` matches `rs1` or `rs2` of the instruction in ID:
   - Distance-1 dependent consumers stall for 2 cycles (1 cycle while the load is in EX, 1 cycle while the load is in MEM).
   - Distance-2 dependent consumers stall for 1 cycle (while the load is in MEM).
   - Distance-3+ consumers require 0 stalls (forwarded from WB or read via register file).
3. **Physical Path Cut**: By disconnecting `mem_rdata_mem` from `fwd_data_wb` and replacing it with `mem_rdata_wb`, the BRAM clk-to-out and byte-align logic are completely decoupled from the EX ALU and branch comparison logic.

### Timing Verdict:
* **14.5 ns constraint (68.97 MHz)**: **MET** ($\text{WNS} = \mathbf{+1.880\text{ ns}} \ge 0$, $\text{TNS} = 0.000\text{ ns}$, 0 failing endpoints).
* **12.0 ns constraint (83.33 MHz)**: **NOT MET** ($\text{WNS} = \mathbf{-0.620\text{ ns}} < 0$, $\text{TNS} = -0.620\text{ ns}$, only **1 failing endpoint**).
* **10.0 ns constraint (100.00 MHz)**: **NOT MET** ($\text{WNS} = \mathbf{-2.620\text{ ns}} < 0$, $\text{TNS} = -3.181\text{ ns}$, only **5 failing endpoints**).
* **Estimated Maximum Operating Frequency ($F_{\max}$)**: **79.24 MHz** ($T_{\min} = 12.620\text{ ns}$).
  - Baseline was **66.40 MHz** ($T_{\min} = 15.060\text{ ns}$).
  - Fix 1 was **71.46 MHz** ($T_{\min} = 13.993\text{ ns}$).
  - Fix 2 provides an additional **+10.88% clock frequency increase** over Fix 1, and **+19.34%** over baseline.
* **Target 100 MHz Status**: **Not yet met**. Although all 36 failing paths originating from `u_dmem` were completely eliminated, 5 failing paths remain at 100 MHz. All 5 paths originate from the EX/MEM pipeline register (`u_exmem/rd_f_out_reg[2]`) through the forwarding unit comparator, operand multiplexer, and EX ALU/branch comparator.

---

## 2. Baseline vs. Fix 1 vs. Fix 2 Comparison

All runs use identical hex preload files (`data_b0.hex`-`data_b3.hex`, `program.hex`), synthesis settings, and post-route analysis on the AMD Artix-7 `xc7a100tcsg324-1` FPGA.

| Metric | Baseline (`v0_baseline`) | Fix 1 (`fix1-registered-branch-redirect`) | Fix 2 (`fix2-registered-load-forwarding`) | Delta (Fix 2 vs Fix 1) | Status / Notes |
| :--- | :---: | :---: | :---: | :---: | :--- |
| **Timing @ 14.5 ns (68.97 MHz)** | | | | | |
| - WNS (ns) | -0.560 | +0.507 | **+1.880** | **+1.373 ns** | **Timing MET** |
| - TNS (ns) | -31.950 | 0.000 | **0.000** | 0.000 ns | Zero violations |
| - Failing Endpoints | 119 | 0 | **0** | 0 | All 1578 endpoints meet timing |
| **Timing @ 12.0 ns (83.33 MHz)** | | | | | |
| - WNS (ns) | -3.060 | -1.993 | **-0.620** | **+1.373 ns** | Timing NOT MET (missed by 0.62 ns) |
| - TNS (ns) | -382.304 | -7.010 | **-0.620** | **+6.390 ns (-91.2%)** | Near timing closure |
| - Failing Endpoints | 153 | 13 | **1** | **-12 (-92.3%)** | Only 1 endpoint fails |
| **Timing @ 10.0 ns (100.00 MHz)** | | | | | |
| - WNS (ns) | -5.060 | -3.993 | **-2.620** | **+1.373 ns** | Timing NOT MET |
| - TNS (ns) | -721.513 | -62.232 | **-3.181** | **+59.051 ns (-94.9%)** | **-99.6% TNS reduction vs baseline** |
| - Failing Endpoints | 182 | 36 | **5** | **-31 (-86.1%)** | **-97.3% failing endpoints vs baseline** |
| **Fmax & Throughput** | | | | | |
| - Estimated $F_{\max}$ (MHz) | 66.40 MHz | 71.46 MHz | **79.24 MHz** | **+7.78 MHz (+10.88%)** | $+19.34\%$ vs baseline |
| - Minimum Period $T_{\min}$ (ns)| 15.060 ns | 13.993 ns | **12.620 ns** | **-1.373 ns (-9.81%)** | Calculated from worst path delay |
| **FPGA Utilization (Artix-7 xc7a100tcsg324-1)** | | | | | |
| - Slice LUTs | 1,370 (2.16%) | 1,267 (2.00%) | **1,022** (1.61%) | **-245 LUTs (-19.34%)** | Huge logic reduction (-25.4% vs baseline) |
|   - LUT as Logic | 1,326 | 1,223 | **978** | -245 LUTs | Simplified forwarding network |
|   - LUT as Distributed RAM | 44 | 44 | **44** | 0 | Unchanged |
| - Slice Registers (FFs) | 487 (0.38%) | 520 (0.41%) | **552** (0.44%) | **+32 FFs (+6.15%)** | Retained `mem_rdata_wb` flops |
| - Occupied Slices | 388 (2.45%) | 366 (2.31%) | **312** (1.97%) | **-54 Slices (-14.75%)** | |
| - Block RAM (RAMB36E1) | 8 (5.93%) | 8 (5.93%) | **8** (5.93%) | 0 | Unchanged (4 DMEM, 4 IMEM) |
| - Total Power (W) | 0.144 W | 0.142 W | **0.137 W** | **-0.005 W** | Measured at 14.5 ns routed |
|   - Dynamic Power (W) | 0.047 W | 0.044 W | **0.039 W** | **-0.005 W (-11.36%)** | Lower due to fewer LUT toggles |
|   - Static Power (W) | 0.098 W | 0.098 W | **0.098 W** | 0.000 W | Device leakage |
| **Simulation Benchmark (`snake.c`)** | | | | | |
| - Verification Status | Passed (Exit code 0) | Passed (Exit code 0) | **Passed** (Exit code 0) | Exact Match | Score 56 in 700 moves (identical) |
| - Total Instructions Retired | 11,555,161 | 11,555,161 | **11,555,161** | 0 | Exact match |
| - Total Clock Cycles | 17,333,139 | 19,581,331 | **21,194,198** | +1,612,867 (+8.24%) | Stalling on load-use dependencies |
| - CPI | 1.500034 | 1.694596 | **1.834176** | +0.139580 (+8.24%) | |
| - Load-Use Stalls | 1,281,590 | 1,281,590 | **2,894,457** | **+1,612,867 (+125.85%)** | Distance-1 (+1) & Distance-2 (+1) |
| - Taken Branches / Jumps | 2,248,192 | 2,248,192 | **2,248,192** | 0 | Exact match |
| - Wall-Clock Runtime (at $F_{\max}$) | 261.04 ms | 274.00 ms | **267.47 ms** | **-6.53 ms (-2.38%)** | Faster wall-clock runtime than Fix 1! |
| - Effective Throughput ($F_{\max}/\text{CPI}$) | 44.27 MIPS | 42.17 MIPS | **43.20 MIPS** | **+1.03 MIPS (+2.44%)** | Higher clock speed offsets extra stalls |

---

## 3. Discrepancy Resolution on Baseline Numbers

In previous conversation turns, an intermediate estimate quoted baseline slack at 10 ns as -4.991 ns with 134 failing endpoints, and at 14.5 ns as -0.491 ns with 10 failing endpoints.
A rigorous bit-for-bit re-run (`run_baseline_rerun.tcl`) was performed directly on the untouched `v0_baseline/rtl` snapshot using identical scripts, constraints, and hex files.
The results confirmed:
1. The original post-route timing summary (`v0_baseline/timing_summary_14p5ns.rpt`) is **-0.560 ns WNS**, **-31.950 ns TNS**, and **119 failing endpoints**.
2. The original post-route timing summary (`v0_baseline/timing_summary_10ns.rpt`) is **-5.060 ns WNS**, **-721.513 ns TNS**, and **182 failing endpoints**.
3. Baseline FPGA utilization is **1,370 Slice LUTs** (1,326 logic, 44 distributed RAM) and **487 Slice FFs**.
The previously quoted numbers (-4.991 ns / -0.491 ns) were synthetic estimates calculated by subtracting 0.998 ns from Fix 1 ($(-3.993 - 0.998) = -4.991\text{ ns}$ and $(+0.507 - 0.998) = -0.491\text{ ns}$) and copying 134 endpoints from an unrouted intermediate checkpoint. The re-run definitively validates the true `v0_baseline` numbers (-0.560 ns and -5.060 ns, 182 endpoints, 1370 LUTs).

---

## 4. Failing-Endpoint Family Classification @ 10.0 ns

Vivado reported exactly **5 failing endpoints** at 10.0 ns. They fall into two families:

| Family | # Endpoints | Worst Slack (ns) | TNS Contribution (ns) | Logic Levels | Logic Delay (ns) | Route Delay (ns) | Startpoint Cell $\rightarrow$ Endpoint Cell | RTL Module & Signals Responsible |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: | :--- | :--- |
| **`exmem -> redirect_taken_mem_reg`** | 1 | -2.620 | -2.620 | 12 | 2.410 (19.3%) | 10.082 (80.7%) | `u_exmem/rd_f_out_reg[2]` $\rightarrow$ `redirect_taken_mem_reg/D` | `ex_mem_reg.sv` (`rd_mem[2]`) $\rightarrow$ `forwarding_unit.sv` (`forward_b`) $\rightarrow$ `operand_muxes.sv` (`alu_b_ex`) $\rightarrow$ `alu.sv` $\rightarrow$ `branch_jump_unit.sv` (`redirect_taken_ex`) $\rightarrow$ `redirect_taken_mem_reg` |
| **`exmem -> exmem`** | 4 | -0.349 | -0.561 | 8 | 1.875 - 1.912 (18.7%) | 7.946 - 8.275 (81.3%) | `u_exmem/rd_f_out_reg[2]` $\rightarrow$ `u_exmem/alu_result_out_reg[19, 20, 17, 12]/D` | `ex_mem_reg.sv` (`rd_mem[2]`) $\rightarrow$ `forwarding_unit.sv` (`forward_b`) $\rightarrow$ `operand_muxes.sv` (`alu_b_ex`) $\rightarrow$ `alu.sv` (arithmetic/shifter) $\rightarrow$ `ex_mem_reg.sv` (`alu_result_mem`) |
| **Total** | **5** | **-2.620** | **-3.181** | - | - | - | - | - |

### Detailed Breakdown of the 5 Failing Endpoints:
1. **Endpoint 1 (`redirect_taken_mem_reg/D`)**:
   - Slack: **-2.620 ns**
   - Datapath Delay: 12.492 ns (Logic: 2.410 ns [19.3%], Route: 10.082 ns [80.7%])
   - Logic Levels: 12 (LUT3=2, LUT4=1, LUT5=3, LUT6=6)
   - Path: EX/MEM stage `rd` register output $\rightarrow$ forwarding comparator $\rightarrow$ operand mux $\rightarrow$ ALU $\rightarrow$ branch comparison $\rightarrow$ branch redirect register.
2. **Endpoint 2 (`u_exmem/alu_result_out_reg[19]/D`)**:
   - Slack: **-0.349 ns**
   - Datapath Delay: 10.187 ns (Logic: 1.912 ns [18.8%], Route: 8.275 ns [81.2%])
   - Logic Levels: 8
3. **Endpoint 3 (`u_exmem/alu_result_out_reg[20]/D`)**:
   - Slack: **-0.169 ns**
   - Datapath Delay: 10.022 ns (Logic: 1.875 ns [18.7%], Route: 8.147 ns [81.3%])
   - Logic Levels: 8
4. **Endpoint 4 (`u_exmem/alu_result_out_reg[17]/D`)**:
   - Slack: **-0.028 ns**
   - Datapath Delay: 9.866 ns (Logic: 1.877 ns [19.0%], Route: 7.989 ns [81.0%])
   - Logic Levels: 8
5. **Endpoint 5 (`u_exmem/alu_result_out_reg[12]/D`)**:
   - Slack: **-0.015 ns**
   - Datapath Delay: 9.823 ns (Logic: 1.877 ns [19.1%], Route: 7.946 ns [80.9%])
   - Logic Levels: 8

---

## 5. Worst Path Analysis

### Report Excerpt (`worst_path_10ns.rpt`):
```text
Slack (VIOLATED) :        -2.620ns  (required time - arrival time)
  Source:                 u_exmem/rd_f_out_reg[2]/C
                            (rising edge-triggered cell FDRE clocked by clk  {rise@0.000ns fall@5.000ns period=10.000ns})
  Destination:            redirect_taken_mem_reg/D
                            (rising edge-triggered cell FDCE clocked by clk  {rise@0.000ns fall@5.000ns period=10.000ns})
  Path Group:             clk
  Path Type:              Setup (Max at Slow Process Corner)
  Requirement:            10.000ns  (clk rise@10.000ns - clk rise@0.000ns)
  Data Path Delay:        12.492ns  (logic 2.410ns (19.293%)  route 10.082ns (80.707%))
  Logic Levels:           12  (LUT3=2 LUT4=1 LUT5=3 LUT6=6)
  Clock Path Skew:        -0.122ns
  Clock Uncertainty:      0.035ns

    Location             Delay type                Incr(ns)  Path(ns)    Netlist Resource(s)
  -------------------------------------------------------------------    -------------------
                         (clock clk rise edge)        0.000     0.000 r  
    SLICE_X5Y65          FDRE (Prop_fdre_C_Q)         0.456     5.776 r  u_exmem/rd_f_out_reg[2]/Q
                         net (fo=7, routed)           1.069     6.844    u_exmem/rd_f_out_reg[4]_1[2]
    SLICE_X2Y64          LUT6 (Prop_lut6_I1_O)        0.124     6.968 r  u_exmem/store_data_out[31]_i_7/O
                         net (fo=2, routed)           0.492     7.461    u_exmem/u_fwd/p_9_in
    SLICE_X3Y64          LUT6 (Prop_lut6_I0_O)        0.124     7.585 r  u_exmem/store_data_out[31]_i_3/O
                         net (fo=32, routed)          0.614     8.198    u_exmem/rd_f_out_reg[4]_0
    SLICE_X5Y66          LUT5 (Prop_lut5_I3_O)        0.124     8.322 r  u_exmem/store_data_out[2]_i_1/O
                         net (fo=2, routed)           1.282     9.604    u_idex/rd2_fwd[2]
    SLICE_X13Y72         LUT3 (Prop_lut3_I1_O)        0.152     9.756 r  u_idex/result0_carry_i_14/O
                         net (fo=109, routed)         1.603    11.359    u_idex/alu_b_ex[2]
    SLICE_X8Y85          LUT5 (Prop_lut5_I1_O)        0.332    11.691 r  u_idex/alu_result_out[26]_i_10/O
                         net (fo=2, routed)           0.691    12.382    u_idex/alu_result_out[26]_i_10_n_0
    SLICE_X8Y85          LUT3 (Prop_lut3_I0_O)        0.150    12.532 r  u_idex/alu_result_out[24]_i_7/O
                         net (fo=2, routed)           0.808    13.340    u_idex/alu_result_out[24]_i_7_n_0
    SLICE_X8Y86          LUT6 (Prop_lut6_I3_O)        0.328    13.668 r  u_idex/alu_result_out[23]_i_4/O
                         net (fo=1, routed)           0.522    14.190    u_idex/alu_result_out[23]_i_4_n_0
    SLICE_X5Y86          LUT6 (Prop_lut6_I4_O)        0.124    14.314 r  u_idex/alu_result_out[23]_i_1/O
                         net (fo=2, routed)           1.028    15.342    u_idex/alu_ctrl_out_reg[2]_0[23]
    SLICE_X4Y81          LUT4 (Prop_lut4_I0_O)        0.124    15.466 f  u_idex/redirect_taken_mem_i_9/O
                         net (fo=1, routed)           0.581    16.048    u_idex/redirect_taken_mem_i_9_n_0
    SLICE_X4Y81          LUT5 (Prop_lut5_I4_O)        0.124    16.172 r  u_idex/redirect_taken_mem_i_4/O
                         net (fo=1, routed)           0.675    16.847    u_idex/redirect_taken_mem_i_4_n_0
    SLICE_X9Y79          LUT6 (Prop_lut6_I0_O)        0.124    16.971 r  u_idex/redirect_taken_mem_i_3/O
                         net (fo=1, routed)           0.716    17.687    u_idex/redirect_taken_mem_i_3_n_0
    SLICE_X11Y69         LUT6 (Prop_lut6_I3_O)        0.124    17.811 r  u_idex/redirect_taken_mem_i_1/O
                         net (fo=1, routed)           0.000    17.811    redirect_taken_mem
    SLICE_X11Y69         FDCE                                         r  redirect_taken_mem_reg/D
  -------------------------------------------------------------------
                         required time                         15.191    
                         arrival time                         -17.811    
  -------------------------------------------------------------------
                         slack                                 -2.620    
```

### Key Architectural Takeaways:
1. **Total Elimination of BRAM Critical Paths**:
   In `v0_baseline` and `fix1`, the worst path started at `u_dmem/BRAM` and traversed the byte alignment logic before forwarding. In `fix2`, **0 paths start at `u_dmem`**. The registered load forwarding completely severed this path.
2. **Remaining Bottleneck**:
   The single bottleneck preventing 100 MHz is the combinational path through the **forwarding comparator + operand multiplexer + branch comparator**:
   $$\text{EX/MEM } rd \implies \text{forwarding detection} \implies \text{operand mux} \implies \text{branch equality/comparison} \implies \text{redirect\_taken\_mem\_reg}$$
   This path has a total datapath delay of 12.492 ns (80.7% routing delay across 12 logic levels).
3. **Paths 2 through 5 are Virtually Closed**:
   The remaining 4 paths (`exmem -> exmem`) have slacks of -0.349 ns, -0.169 ns, -0.028 ns, and -0.015 ns. They represent EX/MEM $\rightarrow$ EX ALU forwarding and are within 0.35 ns of meeting 100 MHz.
