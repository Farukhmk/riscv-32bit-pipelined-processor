# Fix 3B Architectural Evaluation & Timing Results (`fix3b_results.md`)

## 1. Executive Summary

Branch `fix3b-decode-jal` implements decode-stage resolution of the unconditional direct jump instruction (`JAL`) atop the dedicated branch comparator architecture of Fix 3A (`fix3a-branch-comparator`).

### Key Achievements:
1. **Cycle Penalty Reduction**: In Fix 2 and Fix 3A, all control transfers (`BRANCH`, `JAL`, `JALR`) resolved in the EX stage with registered redirects latching in MEM, incurring a **3-cycle redirect penalty** (3 bubbles). Fix 3B decodes and resolves `JAL` directly in the Instruction Decode (ID) stage using `pc_id + imm_j`, reducing the JAL penalty to **1 bubble (1 cycle penalty)**.
2. **Cycle Count & CPI**: On the benchmark `snake.c`, total execution time dropped by exactly **786,480 cycles** ($2\text{ cycles saved} \times 393,240\text{ JALs}$), moving from 21,194,198 cycles to **20,407,718 cycles** (effective CPI improved from **1.834176** to **1.766113**). The measured cycle count matches the analytical prediction with **zero gap**.
3. **100% Correctness & Verification**:
   - `tests.c`: **43/43 PASSED**.
   - `snake.c`: Identical game outcome (Score 56, 700 moves, 11,555,161 retired instructions).
   - Commit-trace diff vs Baseline: **100% IDENTICAL** across all 11,555,161 retired instructions (matching PC, instruction word, destination register `rd`, register writeback data, store address, and store data).
   - Final Architectural State: Register file and data memory dumps are **bit-for-bit identical** to baseline.
   - Directed Hazard Test Suite: All **18/18 checks PASSED**, including back-to-back JALs, JAL in branch shadow, JAL after load-use stall, `rd=x0` vs `rd!=x0`, and self-relative JAL.
4. **FPGA Timing Closure**:
   - Target 10.0 ns (100.000 MHz): **WNS = +0.094 ns, TNS = 0.000 ns, 0 FAILING ENDPOINTS (MET)**.
   - Target 11.0 ns (90.909 MHz): **WNS = +0.206 ns, TNS = 0.000 ns, 0 FAILING ENDPOINTS (MET)**.
   - The design achieves timing closure at 100 MHz on an Artix-7 speed grade -1 FPGA (`xc7a100tcsg324-1`).

---

## 2. Microarchitecture Changes (Fix 3B)

Fix 3B modifies instruction decode and program counter multiplexing while leaving the EX branch comparator, registered EX redirect, hazard detection unit, and data memory BRAM registered forwarding unchanged:

### 2.1 ID JAL Decoder & Target Computation
In `rv32i_core_pipelined_full.sv`:
- Opcode `7'b1101111` is identified in ID (`is_jal_id = (opcode_id == 7'b1101111)`).
- The 20-bit signed immediate is extracted into `imm_j = {{12{instr_id[31]}}, instr_id[19:12], instr_id[20], instr_id[30:21], 1'b0}`.
- Target is computed in ID using IF/ID registers: `jal_target_id = pc_id + imm_j`.
- Active redirect is gated against pipeline hazards:
  ```verilog
  assign jal_taken_id = is_jal_id && !hazard_stall && !redirect_taken_mem && !redirect_taken_ex;
  ```

### 2.2 Next-PC Multiplexer & Pipeline Squashing
- The next PC multiplexer prioritizes MEM redirects (branches / JALRs) over ID redirects:
  ```verilog
  assign pc_src_mux = redirect_taken_mem ? 2'b01 : (jal_taken_id ? 2'b10 : 2'b00);
  ```
- When `jal_taken_id` asserts:
  - `pc_reg` is updated with `jal_target_id` immediately (`pc_write = ~hazard_stall || redirect_taken_mem || jal_taken_id`).
  - The sequential wrong-path instruction fetched during the ID cycle is squashed via `if_id_flush = redirect_taken_mem || jal_taken_id`.
  - Only **1 bubble** is inserted into the pipeline.
- To prevent a duplicate redirect when the JAL instruction reaches EX, `jump_in` of `id_ex_reg` is tied strictly to `jalr_id`:
  ```verilog
  .jump_in(jalr_id)
  ```
- Link address calculation (`rd = pc_id + 4`) continues to flow down the normal datapath, properly updating the register file at WB for both `rd != x0` and discarding for `rd == x0`.

---

## 3. Simulation & Empirical Verification

### 3.1 Software Test Suites & Commit Tracing

| Test / Benchmark | Metric / Check | Expected | Measured | Status |
|---|---|---|---|---|
| `tests.c` | Self-checking test suite | 43/43 Pass | 43/43 Pass | **PASS** |
| `snake.c` | Moves completed | 700 moves | 700 moves | **PASS** |
| `snake.c` | Final Score | 56 | 56 | **PASS** |
| `snake.c` | Retired Instructions | 11,555,161 | 11,555,161 | **PASS** |
| Commit Trace Diff | Trace diff vs Baseline | 0 diffs | 0 diffs | **IDENTICAL (100%)** |
| Architecture State | Register file dump diff | 0 diffs | 0 diffs | **IDENTICAL (100%)** |
| Architecture State | Data memory dump diff | 0 diffs | 0 diffs | **IDENTICAL (100%)** |

### 3.2 Extended Directed Hazard Test Suite (`hazard_test.S` & `tb_hazard_test.sv`)

| Test Case | Scenario Description | Fix 3B Result | Baseline Result |
|---|---|---|---|
| **Test 1** | Load -> ALU consumer at distance 1 (1 stall bubble) | **PASS** | **PASS** |
| **Test 2** | Load -> ALU consumer at distance 2 (1 stall bubble) | **PASS** | **PASS** |
| **Test 3** | Load -> ALU consumer at distance 3 (0 stall bubbles) | **PASS** | **PASS** |
| **Test 4** | Load -> Store data (`sw rs2`) at distance 1 | **PASS** | **PASS** |
| **Test 5** | Load -> Store data (`sw rs2`) at distance 2 | **PASS** | **PASS** |
| **Test 6** | Load -> `BEQ` operand at distance 1 | **PASS** | **PASS** |
| **Test 7** | Load -> `BNE` operand at distance 2 | **PASS** | **PASS** |
| **Test 8** | Load -> `BLT` operand at distance 3 | **PASS** | **PASS** |
| **Test 9** | Load -> `JALR rs1` at distance 1 | **PASS** | **PASS** |
| **Test 10** | Load -> `JALR rs1` at distance 2 | **PASS** | **PASS** |
| **Test 11** | Back-to-back dependent ALU operations (RAW hazard) | **PASS** | **PASS** |
| **Test 12** | Branch immediately following a branch (control hazard) | **PASS** | **PASS** |
| **Test 13** | Load in the shadow of a taken branch (must not execute) | **PASS** | **PASS** |
| **Test 14 (JAL)** | JAL in shadow of a taken branch (must be squashed) | **PASS** | **PASS** |
| **Test 15 (JAL)** | JAL right after a load-use stall (stalled JAL redirects once) | **PASS** | **PASS** |
| **Test 16 (JAL)** | Back-to-back JALs (JAL target is another JAL) | **PASS** | **PASS** |
| **Test 17 (JAL)** | JAL link address: `rd=x0` (no write) and `rd!=x0` (`PC+4`) | **PASS** | **PASS** |
| **Test 18 (JAL)** | JAL with zero offset / jump to next instruction | **PASS** | **PASS** |

---

## 4. Empirical Cycle & Branch Profile Reconciliation

Measurements were captured using cycle-accurate monitors (`tb_profile_snake_fix3b.sv`) tracking hardware pipeline events across the entire 11,555,161 instruction run of `snake.c`.

### 4.1 Measured Execution Breakdown
* **Retired Instructions**: 11,555,161
* **Load-Use Stalls**: 2,894,457 cycles
  - Distance 1 stalls: 1,281,590 cycles
  - Distance 2 stalls: 1,612,867 cycles
* **Taken Branch / Jump Redirects**: 2,248,192
  - EX/MEM Redirects (Conditional Branches & JALR): 1,854,952 events
  - ID Redirects (JAL): 393,240 events
* **Control Penalty Breakdown**:
  - EX/MEM Redirect penalty: $1,854,952 \times 3\text{ penalty cycles} = 5,564,856\text{ cycles}$
  - ID JAL Redirect penalty: $393,240 \times 1\text{ penalty cycle} = 393,240\text{ cycles}$
  - Total control penalty cycles: $5,564,856 + 393,240 = 5,958,096\text{ cycles}$
* **Pipeline Drain / Init**: 4 cycles

### 4.2 Exact Cycle Reconciliation
$$\text{Total Cycles} = 11,555,161\text{ (Base)} + 5,958,096\text{ (Branch/JAL)} + 2,894,457\text{ (Stalls)} + 4\text{ (Drain)} = \mathbf{20,407,718}$$

### 4.3 Prediction Comparison
* **Fix 2 / Fix 3A Cycles**: 21,194,198 cycles
* **Analytical Prediction**:
  $$\text{Predicted Cycles} = 21,194,198 - (2 \times 393,240) = \mathbf{20,407,718}\text{ cycles}$$
* **Empirical Measurement**: **20,407,718 cycles**
* **Discrepancy / Gap**: **0 cycles (EXACT MATCH)**

---

## 5. Vivado Timing & Implementation Results

Both runs utilized native physical synthesis and implementation with:
- `place_design -directive ExtraTimingOpt`
- `phys_opt_design` (post-place)
- `route_design -directive Explore`
- `phys_opt_design` (post-route)

### 5.1 Results Summary

| Target Period | Target Frequency | Placement Directive | Routing Directive | WNS (ns) | TNS (ns) | Failing Endpoints | $F_{\max}$ (MHz) | Timing Status | Slice LUTs | Slice FFs | Total Power (W) |
|---|---|---|---|---|---|---|---|---|---|---|---|
| **10.000 ns** | 100.000 MHz | `ExtraTimingOpt` | `Explore` | **+0.094** | **0.000** | **0** | **100.95** | **MET (WNS $\ge 0$)** | 1107 | 552 | 0.161 W |
| **11.000 ns** | 90.909 MHz | `ExtraTimingOpt` | `Explore` | **+0.206** | **0.000** | **0** | **92.64** | **MET (WNS $\ge 0$)** | 1106 | 552 | 0.154 W |

> **TIMING STATUS**:
> - At 10.0 ns (100.000 MHz), WNS is **+0.094 ns** with **0 failing endpoints**.
> - Timing requirements are **FULLY MET** at 100 MHz.

---

## 6. Master Cross-Architecture Comparison Table

| Architecture Variant | Target Clock (ns) | WNS (ns) | TNS (ns) | Failing Endpoints | $F_{\max}$ (MHz) | Timing Status | Slice LUTs | Slice FFs | Total Power (W) | snake.c Cycles | CPI | $F_{\max} / \text{CPI}$ (MIPS) |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| **v0_baseline** | 10.000 | -5.060 | -629.479 | 182 | 66.40 | VIOLATED | 1370 | 550 | 0.127 | 21,194,198 | 1.834176 | 36.20 |
| **Fix 1** (Reg Load Fwd) | 10.000 | -3.864 | -501.996 | 174 | 72.13 | VIOLATED | 1419 | 582 | 0.133 | 21,194,198 | 1.834176 | 39.33 |
| **Fix 2** (Cut DMem Comb) | 10.000* | -0.560 | -0.710 | 2 | 94.69 | VIOLATED* | 1042 | 550 | 0.143 | 21,194,198 | 1.834176 | 51.63 |
| **Fix 3A** (Branch Comp) | 10.000 | +0.681 | 0.000 | 0 | 107.31 | **MET** | 1051 | 552 | 0.157 | 21,194,198 | 1.834176 | 58.51 |
| **Fix 3B** (ID JAL Decode) | 10.000 | **+0.094** | **0.000** | **0** | **100.95** | **MET** | 1107 | 552 | 0.161 | **20,407,718** | **1.766113** | **57.16** |
| **Fix 3B** (ID JAL Decode) | 11.000 | **+0.206** | **0.000** | **0** | **92.64** | **MET** | 1106 | 552 | 0.154 | **20,407,718** | **1.766113** | **52.46** |

*\*Note: Fix 2 was evaluated under re-timing from a 14.5 ns baseline checkpoint. Fix 3A and Fix 3B are natively synthesized and placed/routed against their target constraints.*

---

## 7. Critical Path Analysis at 10.0 ns

### 7.1 Path Properties
* **Slack**: **+0.094 ns** (MET)
* **Startpoint**: `u_exmem/rd_f_out_reg[1]/C` (EX/MEM pipeline register for rd address)
* **Endpoint**: `u_exmem/alu_result_out_reg[22]/D` (EX/MEM pipeline register for ALU result bit 22)
* **Path Group**: `clk`
* **Path Type**: Setup (Max at Slow Process Corner)
* **Requirement**: 10.000 ns
* **Data Path Delay**: 9.849 ns
  - **Logic Delay**: 1.908 ns (19.37%)
  - **Route Delay**: 7.941 ns (80.63%)
* **Logic Levels**: 8 (LUT3=2, LUT4=1, LUT6=5)
* **Clock Skew**: -0.050 ns
* **Clock Uncertainty**: 0.035 ns

### 7.2 Point-to-Point Path Breakdown

| Cell / Net Resource | Cell Type | Incr (ns) | Path Time (ns) | Function Description |
|---|---|---|---|---|
| `u_exmem/rd_f_out_reg[1]/C` | FDRE | 0.000 | 5.417 | Clock launch edge |
| `u_exmem/rd_f_out_reg[1]/Q` | FDRE (Prop) | 0.456 | 5.873 | EX/MEM destination register bit 1 |
| `u_exmem/Q[1]` | net (fo=7) | 1.032 | 6.905 | Routing to forwarding comparator |
| `u_exmem/store_data_out[31]_i_7/O` | LUT6 | 0.124 | 7.029 | Forwarding address match logic |
| `u_exmem/p_9_in` | net (fo=6) | 0.889 | 7.918 | Routing |
| `u_exmem/store_data_out[31]_i_2/O` | LUT3 | 0.152 | 8.070 | Forwarding control signal multiplexer |
| `u_exmem/store_data_out[31]_i_2_n_0` | net (fo=32) | 0.940 | 9.010 | Forwarding select net fanout |
| `u_exmem/store_data_out[1]_i_1/O` | LUT6 | 0.326 | 9.336 | Operand muxing (`rd2_fwd[1]`) |
| `u_muxes/rd2_fwd[1]` | net (fo=7) | 1.272 | 10.608 | Routing to ALU B input |
| `u_muxes/alu_result_out[1]_i_6/O` | LUT3 | 0.124 | 10.732 | ALU input multiplexer |
| `u_idex/alu_b_ex[1]` | net (fo=89) | 1.288 | 12.020 | High-fanout ALU B operand routing |
| `u_idex/alu_result_out[26]_i_10/O` | LUT6 | 0.124 | 12.144 | ALU barrel shifter stage 1 |
| `u_idex/alu_result_out[26]_i_10_n_0` | net (fo=7) | 0.813 | 12.957 | Routing |
| `u_idex/alu_result_out[26]_i_8/O` | LUT4 | 0.150 | 13.107 | ALU barrel shifter stage 2 |
| `u_idex/alu_result_out[26]_i_8_n_0` | net (fo=2) | 0.878 | 13.985 | Routing |
| `u_idex/alu_result_out[22]_i_4/O` | LUT6 | 0.328 | 14.313 | ALU result multiplexer stage |
| `u_idex/alu_result_out[22]_i_4_n_0` | net (fo=1) | 0.829 | 15.142 | Routing |
| `u_idex/alu_result_out[22]_i_1/O` | LUT6 | 0.124 | 15.266 | Final ALU operation select |
| `u_exmem/alu_result_out_reg[22]/D` | FDRE | 0.000 | 15.266 | Setup requirement met (+0.094 ns) |

### 7.3 Architectural Insight
Notice that:
1. **The DMem BRAM read path is completely absent**: The combinational path through data memory removed in Fix 2 remains completely severed.
2. **The Branch comparator path is not critical**: In Fix 3A, the branch condition was decoupled from the ALU. Here, the branch path has positive slack.
3. **The ID JAL decode adder (`pc_id + imm_j`) is not critical**: JAL address computation in ID takes only 3 logic levels and easily closes timing.
4. **The Critical Path is pure EX ALU forwarding**: The worst path is standard EX-stage data-forwarding through the 32-bit barrel shifter into the EX/MEM pipeline latch, which closes timing at 100 MHz.

---

## 8. Failing-Endpoint Family Table at 10.0 ns

| Endpoint Family | Startpoint Class | Endpoint Class | Failing Endpoints Count | Worst Slack (ns) | Status |
|---|---|---|---|---|---|
| **All Families** | — | — | **0** | **+0.094** | **MET (0 failing)** |

> **Zero Failing Endpoints**:
> As verified in `baseline_results/fix3b/target_10ns/timing_summary.rpt` and `failing_paths_classified.csv`, exactly **0 timing endpoints violate setup constraints** at 10.0 ns (100.000 MHz). No failing families exist.
