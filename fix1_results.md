# Fix 1 Results: Registered Branch Redirect

## 1. Executive Summary & Verdict

The goal of **Fix 1 (`fix1-registered-branch-redirect`)** was to break the critical combinational loop identified in `path_family_analysis.md`:
$$\text{DMEM BRAM clk-to-out} \longrightarrow \text{byte align} \longrightarrow \text{WB forwarding} \longrightarrow \text{EX branch compare} \longrightarrow \text{next-PC mux} \longrightarrow \text{IMEM BRAM address}$$

Fix 1 implemented registered branch redirect logic:
1. Branch/jump decision (`redirect_taken_ex`) and target address (`redirect_target_ex`) are sampled at the rising clock edge into two new MEM-stage registers: `redirect_taken_mem` (1 bit) and `redirect_target_mem` (32 bits).
2. The redirect is applied in the MEM stage to update `pc_reg` and flush instructions in EX, ID, and IF stages.
3. Wrong-path instruction flushes clear control signals via synchronous bubbles (`if_id_flush`, `id_ex_bubble`, `ex_mem_bubble`) and suppress false load-use stalls during squashed cycles.

### Timing Verdict:
* **14.5 ns constraint (68.97 MHz)**: **MET** ($\text{WNS} = \mathbf{+0.507\text{ ns}} \ge 0$, $\text{TNS} = 0.000\text{ ns}$, 0 failing endpoints). Baseline *violated* this constraint ($\text{WNS} = -0.491\text{ ns}$, 10 failing endpoints).
* **12.0 ns constraint (83.33 MHz)**: **NOT MET** ($\text{WNS} = \mathbf{-1.993\text{ ns}} < 0$, $\text{TNS} = -7.010\text{ ns}$, 13 failing endpoints). Baseline had $\text{WNS} = -2.991\text{ ns}$, $\text{TNS} = -94.757\text{ ns}$, 62 failing endpoints.
* **10.0 ns constraint (100.00 MHz)**: **NOT MET** ($\text{WNS} = \mathbf{-3.993\text{ ns}} < 0$, $\text{TNS} = -62.232\text{ ns}$, 36 failing endpoints). Baseline had $\text{WNS} = -4.991\text{ ns}$, $\text{TNS} = -312.355\text{ ns}$, 134 failing endpoints.
* **Estimated Maximum Operating Frequency ($F_{\max}$)**: **71.46 MHz** ($T_{\min} = 13.993\text{ ns}$). Baseline was **66.71 MHz** ($T_{\min} = 14.991\text{ ns}$). Fix 1 provides a **+7.12% clock frequency increase**.
* **Target 100 MHz Status**: **Not yet met**. As predicted in `path_family_analysis.md`, removing the branch-to-IMEM segment was necessary but not solely sufficient for 100 MHz. The remaining 36 failing paths all originate at the DMEM BRAM output (load-to-use forwarding into EX branch comparison and ALU).

---

## 2. Baseline vs. Fix 1 Comparison

| Metric | Baseline (`v0_baseline`) | Fix 1 (`fix1-registered-branch-redirect`) | Delta ($\Delta$) | Status / Notes |
| :--- | :---: | :---: | :---: | :--- |
| **Timing @ 14.5 ns (68.97 MHz)** | | | | |
| - WNS (ns) | -0.491 | **+0.507** | +0.998 ns | **Timing MET** |
| - TNS (ns) | -2.316 | **0.000** | +2.316 ns | Violations eliminated |
| - Failing Endpoints | 10 | **0** | -10 (-100%) | All paths meet timing |
| **Timing @ 12.0 ns (83.33 MHz)** | | | | |
| - WNS (ns) | -2.991 | **-1.993** | +0.998 ns | Timing NOT MET |
| - TNS (ns) | -94.757 | **-7.010** | +87.747 ns | **-92.6% TNS reduction** |
| - Failing Endpoints | 62 | **13** | -49 (-79.0%) | |
| **Timing @ 10.0 ns (100.00 MHz)** | | | | |
| - WNS (ns) | -4.991 | **-3.993** | +0.998 ns | Timing NOT MET |
| - TNS (ns) | -312.355 | **-62.232** | +250.123 ns | **-80.1% TNS reduction** |
| - Failing Endpoints | 134 | **36** | -98 (-73.1%) | |
| **Fmax & Throughput** | | | | |
| - Estimated $F_{\max}$ (MHz) | 66.71 MHz | **71.46 MHz** | +4.75 MHz (+7.12%) | Calculated from worst path delay |
| - Minimum Period $T_{\min}$ (ns)| 14.991 ns | **13.993 ns** | -0.998 ns (-6.66%) | |
| **FPGA Utilization (Artix-7 xc7a100tcsg324-1)** | | | | |
| - Slice LUTs | 1,370 (2.16%) | **1,267** (2.00%) | -103 LUTs (-7.52%) | Logic simplified by breaking loop |
|   - LUT as Logic | 1,326 | **1,223** | -103 LUTs | |
|   - LUT as Distributed RAM | 44 | **44** | 0 | Unchanged |
| - Slice Registers (FFs) | 487 (0.38%) | **520** (0.41%) | +33 FFs (+6.78%) | Exactly 32 target + 1 taken bit |
| - Occupied Slices | 388 (2.45%) | **366** (2.31%) | -22 Slices | |
| - Block RAM (RAMB36E1) | 8 (5.93%) | **8** (5.93%) | 0 | Unchanged (4 DMEM, 4 IMEM) |
| - Total Power (W) | 0.144 W | **0.142 W** | -0.002 W | Measured at 14.5 ns routed |
|   - Dynamic Power (W) | 0.047 W | **0.044 W** | -0.003 W | Lower due to fewer LUT toggles |
|   - Static Power (W) | 0.098 W | **0.098 W** | 0.000 W | Device leakage |
| **Simulation Benchmark (`snake.c`)** | | | | |
| - Verification Status | Passed (Exit code 0) | **Passed** (Exit code 0) | Match | Score 56 in 700 moves (identical) |
| - Total Instructions Retired | 11,555,161 | **11,555,161** | 0 | Exact match |
| - Total Clock Cycles | 17,333,139 | **19,581,331** | +2,248,192 (+12.97%) | Exact +1 cycle per taken branch |
| - CPI | 1.500034 | **1.694596** | +0.194562 (+12.97%) | |
| - Load-Use Stalls | 1,281,590 | **1,281,590** | 0 | Exact match |
| - Taken Branches / Jumps | 2,248,192 | **2,248,192** | 0 | Matches cycle delta exactly |
| - Wall-Clock Runtime (at $F_{\max}$) | 259.84 ms | **274.00 ms** | +14.16 ms (+5.45%) | $\text{Cycles} \times T_{\min}$ |
| - Effective Throughput ($F_{\max}/\text{CPI}$) | 44.47 MIPS | **42.17 MIPS** | -2.30 MIPS (-5.17%) | Temporary penalty before predictor |

---

## 3. The New Worst Path Family

### 3.1 Worst Setup Path at 10.0 ns: `dmem -> redirect_taken_mem`
* **Slack**: **-3.993 ns** (VIOLATED)
* **Startpoint**: `u_dmem/g_bank[0].mem_reg/CLKARDCLK` (rising edge-triggered cell RAMB36E1 clocked by `clk`)
* **Endpoint**: `redirect_taken_mem_reg/D` (rising edge-triggered cell FDCE clocked by `clk`)
* **Total Datapath Delay**: **13.986 ns**
  * **Logic Delay**: **4.893 ns** (34.985%)
  * **Routing Delay**: **9.093 ns** (65.015%)
  * **Logic Levels**: **13** (CARRY4=1, LUT2=1, LUT3=1, LUT4=1, LUT5=3, LUT6=6)
* **Clock Path Skew**: -0.003 ns (DCD: 5.018 ns, SCD: 5.280 ns, CPR: 0.259 ns)
* **Clock Uncertainty**: 0.035 ns

```
Location             Delay type                Incr(ns)  Path(ns)    Netlist Resource(s)
----------------------------------------------------------------------------------------
(clock clk rise edge)                             0.000     0.000 r  
BUFGCTRL_X0Y16       BUFG                         0.096     3.602 r  clk_IBUF_BUFG_inst/O
RAMB36_X0Y13         RAMB36E1 (Prop)              2.454     7.734 r  u_dmem/g_bank[0].mem_reg/DOADO[4]
                     net (fo=4, routed)           1.576     9.310    u_dmem/g_bank[0].mem_reg_n_31
SLICE_X2Y56          LUT6 (Prop)                  0.124     9.434 r  u_dmem/regs_reg_r1_0_31_24_29_i_18/O
                     net (fo=1, routed)           0.779    10.212    u_memwb/data2[12]
SLICE_X1Y65          LUT5 (Prop)                  0.124    10.336 r  u_memwb/regs_reg_r1_0_31_24_29_i_12/O
                     net (fo=3, routed)           0.616    10.952    u_memwb/funct3_r_reg[1]_11
SLICE_X0Y65          LUT5 (Prop)                  0.124    11.076 r  u_memwb/regs_reg_r1_0_31_24_29_i_6/O
                     net (fo=5, routed)           1.009    12.085    u_exmem/reg_wd_wb[28]
SLICE_X10Y57         LUT5 (Prop)                  0.124    12.209 r  u_exmem/store_data_out[28]_i_1/O
                     net (fo=2, routed)           0.656    12.865    u_idex/D[24]
SLICE_X11Y57         LUT3 (Prop)                  0.152    13.017 r  u_idex/result0_carry__6_i_12/O
                     net (fo=7, routed)           1.031    14.048    u_idex/alu_b_ex[28]
SLICE_X8Y66          LUT2 (Prop)                  0.326    14.374 r  u_idex/result0_carry__6_i_7/O
SLICE_X8Y66          CARRY4 (Prop)                0.544    14.918 f  u_alu/result0_carry__6/O[2]
                     net (fo=1, routed)           0.438    15.356    u_idex/alu_result_out_reg[31][27]
SLICE_X9Y68          LUT6 (Prop)                  0.301    15.657 f  u_idex/alu_result_out[30]_i_14/O
SLICE_X10Y70         LUT4 (Prop)                  0.124    16.355 f  u_idex/alu_result_out[30]_i_6/O
SLICE_X10Y70         LUT6 (Prop)                  0.124    16.971 f  u_idex/alu_result_out[30]_i_1/O
                     net (fo=2, routed)           0.971    17.942    u_idex/alu_ctrl_out_reg[2]_0[30]
SLICE_X8Y68          LUT6 (Prop)                  0.124    18.066 r  u_idex/redirect_taken_mem_i_6/O
SLICE_X7Y67          LUT6 (Prop)                  0.124    18.988 r  u_idex/redirect_taken_mem_i_2/O
SLICE_X7Y67          LUT6 (Prop)                  0.124    19.266 r  u_idex/redirect_taken_mem_i_1/O
                     net (fo=1, routed)           0.000    19.266    redirect_taken_mem
SLICE_X7Y67          FDCE                                         r  redirect_taken_mem_reg/D
----------------------------------------------------------------------------------------
```

### 3.2 RTL Signals and Modules Responsible
1. **Source Cell**: `data_mem_bram.sv` (`u_dmem/g_bank[0].mem_reg`). Clock-to-out access delay consumes **2.454 ns**.
2. **Byte Align & Sign Extension**: `data_mem_bram.sv` and `mem_wb_reg.sv` (`data2[12]`, `reg_wd_wb[28]`). Takes 3 LUT levels (LUT6, LUT5, LUT5) to shift and sign-extend the raw byte into `reg_wd_wb`.
3. **WB Forwarding Multiplexer**: `operand_muxes.sv` (`alu_b_ex[28]`). Forwards `reg_wd_wb` into the EX stage when a load is immediately followed by a dependent instruction.
4. **Branch Condition Comparator**: `branch_jump_unit.sv` / `alu.sv` (`result0_carry__6`, `redirect_taken_mem_i_*`). Performs equality / magnitude comparison between forwarded operands to produce `branch_taken_ex`.
5. **Destination Cell**: `redirect_taken_mem_reg/D` (`rv32i_core_pipelined_full.sv`). The newly introduced branch taken register.

**Physical Meaning**: Registering the redirect successfully removed the IMEM address multiplexer and the IF/ID flush path, which saved **~0.998 ns** of datapath delay (14.896 ns in baseline $\rightarrow$ 13.986 ns in Fix 1). However, the upstream segment—forwarding load data from the previous instruction into the branch comparator within the same cycle—remains purely combinational.

---

## 4. Failing-Endpoint Family Classification at 10.0 ns

Every failing path out of the 36 failing endpoints at 10.0 ns was extracted from Vivado post-route timing analysis and classified by its architectural stage startpoint and endpoint:

| Family | Endpoints | Worst Slack | Best Slack | TNS Contribution | Logic Levels (min-max, avg) | Worst Datapath Delay | Avg Logic Delay | Avg Route Delay | Responsible RTL Module / Signals |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :--- |
| **`dmem -> redirect_taken_mem`** | **1** | **-3.993 ns** | -3.993 ns | **-3.993 ns** (6.4%) | 13 - 13 (13.0) | 13.986 ns | 4.893 ns (35.0%) | 9.093 ns (65.0%) | `u_dmem` $\rightarrow$ byte align $\rightarrow$ WB fwd $\rightarrow$ `u_bj_unit` branch compare $\rightarrow$ `redirect_taken_mem_reg/D` |
| **`dmem -> exmem (ALU result)`** | **32** | **-3.042 ns** | -0.813 ns | **-57.838 ns** (92.9%) | 7 - 15 (9.2) | 12.887 ns | 4.053 ns (34.6%) | 7.655 ns (65.4%) | `u_dmem` $\rightarrow$ byte align $\rightarrow$ WB fwd $\rightarrow$ ALU arithmetic/shift $\rightarrow$ `u_exmem/alu_result_out_reg[31:0]` |
| **`dmem -> redirect_target_mem`** | **3** | **-0.226 ns** | -0.045 ns | **-0.403 ns** (0.6%) | 11 - 11 (11.0) | 9.901 ns | 4.525 ns (46.1%) | 5.297 ns (53.9%) | `u_dmem` $\rightarrow$ byte align $\rightarrow$ WB fwd $\rightarrow$ JALR target adder $\rightarrow$ `redirect_target_mem_reg[31,30,28]/D` |
| **TOTAL** | **36** | **-3.993 ns** | **-0.045 ns** | **-62.234 ns** (100.0%) | **7 - 15 (9.5)** | **13.986 ns** | **4.116 ns (35.2%)** | **7.575 ns (64.8%)** | |

### Comparison to Baseline Path Families:
| Baseline Family | Baseline Endpoints | Fix 1 Endpoints | Status in Fix 1 |
| :--- | :---: | :---: | :--- |
| `dmem -> imem_addr` | 12 | **0** | **ELIMINATED** (Next-PC mux decoupled from EX stage) |
| `dmem -> dmem_addr` | 12 | **0** | **ELIMINATED** |
| `regfile -> imem_addr` | 12 | **0** | **ELIMINATED** |
| `idex -> imem_addr` | 12 | **0** | **ELIMINATED** |
| `dmem -> ifid_flush` | 32 | **0** | **ELIMINATED** (IF/ID flush driven by flop, not combinational) |
| `regfile -> exmem` | 11 | **0** | **MET TIMING** (Slack $> +0.626\text{ ns}$) |
| `idex -> exmem` | 11 | **0** | **MET TIMING** |
| `dmem -> exmem` | 32 | **32** | Persists as dominant failing group (Worst slack improved from -3.149 to -3.042 ns) |
| `dmem -> redirect_taken_mem` | 0 (did not exist) | **1** | New registered branch redirect endpoint (Slack = -3.993 ns) |
| `dmem -> redirect_target_mem` | 0 (did not exist) | **3** | New registered JALR target endpoint (Worst slack = -0.226 ns) |

---

## 5. Architectural Findings & Key Conclusions

1. **100% of All Remaining Failing Paths Originate in DMEM**:
   * Out of 1,546 total timing endpoints in the design, **only 36 fail** at 10.0 ns.
   * **All 36 failing paths start at `u_dmem/g_bank[*].mem_reg/CLKARDCLK`**.
   * Zero paths starting at `reg_file` fail timing.
   * Zero paths starting at `id_ex_reg` fail timing.
   * Zero paths starting at `pc_reg` fail timing.
2. **The Branch-to-IMEM Combinational Loop is Completely Broken**:
   * In baseline, 48 paths reached `u_imem/mem_reg/ADDRBWRADDR[*]`. In Fix 1, **zero paths reach IMEM address pins with timing violations**.
   * The next-PC generation logic is now driven by registered signals, allowing the instruction fetch stage to run without waiting for EX branch comparison.
3. **The Remaining Bottleneck for 100 MHz**:
   * As proved by the classification table, **92.9% of the remaining TNS** belongs to the `dmem -> exmem` load-use ALU forwarding family (-57.838 ns across 32 endpoints).
   * The single worst path (-3.993 ns) is load-to-branch condition forwarding (`dmem -> redirect_taken_mem`).
   * Because both families originate from `u_dmem`, achieving 100 MHz requires breaking the combinational load-use forwarding path from unaligned Block RAM output. Specifically:
     * Either inserting a pipeline register on the DMEM read path / enabling BRAM output register, or
     * Implementing a load-to-use stall for branch/ALU operations so load data is registered in `mem_wb_reg` before forwarding.
4. **Verification Integrity**:
   * Neither 100 MHz nor 83.33 MHz can be claimed as met ($WNS < 0$).
   * 68.97 MHz (14.5 ns) is verified and met ($WNS = +0.507\text{ ns} \ge 0$).
