# Fix 3B' Evaluation & Timing Sweep Results (`fix3b2-no-ex-dependency`)

## 1. Executive Summary

**Fix 3B'** (`fix3b2-no-ex-dependency`) resolves the timing regression observed in Fix 3B by removing `&& !redirect_taken_ex` from the ID-stage JAL redirect assignment:
```systemverilog
// Fix 3B' (line 348 of rv32i_core_pipelined_full.sv):
assign jal_taken_id = is_jal_id && !hazard_stall && !redirect_taken_mem;
```
This single-line RTL edit severs the multi-stage combinational path from the EX-stage branch comparator carry chain to `imem` address. Because branch redirects are registered at EX/MEM, a taken branch in MEM asserts top priority in the PC mux and flushes IF/ID, ID/EX, and EX/MEM, guaranteeing that any transient speculative JAL redirect is cleanly squashed before committing to the register file.

### Key Results
- **Functional Validation**: 100% bit-for-bit identical trace, regfile, and memory dumps vs baseline on both `tests.c` (43/43 pass) and `snake.c`.
- **Snake Cycles**: Exactly **20,407,718 cycles** for 11,555,161 instructions (CPI = **1.766113**). Predicted gap: **0 cycles**.
- **Directed Hazard Tests**: **22/22 tests PASS** (including the 4 new directed tests for shadow JAL squashing and untaken branch bypass).
- **Timing Closure**:
  - At **8.0 ns (125.00 MHz)**: **ALL THREE DIRECTIVES PASS** (ExtraTimingOpt WNS = 0.000 ns, Explore WNS = +0.018 ns, Default WNS = +0.092 ns, 0 failing endpoints).
  - At **7.5 ns (133.33 MHz)**: **ExtraTimingOpt MET timing** with WNS = **+0.010 ns** (0 failing endpoints).
- **Performance Comparison vs Fix 3A**:
  - Fix 3A: $F_{\max} = 125.00\text{ MHz}$, $\text{CPI} = 1.834176 \implies \mathbf{68.15\text{ MIPS}}$.
  - Fix 3B' (at 8.0 ns): $F_{\max} = 125.00\text{ MHz}$, $\text{CPI} = 1.766113 \implies \mathbf{70.78\text{ MIPS}}$ (**+3.86% throughput gain** at matched frequency).
  - Fix 3B' (at 7.5 ns met with ExtraTimingOpt): $F_{\max} = 133.33\text{ MHz}$, $\text{CPI} = 1.766113 \implies \mathbf{75.50\text{ MIPS}}$ (**+10.79% throughput gain**).

---

## 2. Vivado Implementation & Frequency Sweep Results

All runs target `xc7a100tcsg324-1` using Vivado v2025.1 with the reference flow: `synth_design` $\rightarrow$ `opt_design` $\rightarrow$ `place_design` $\rightarrow$ `phys_opt_design` $\rightarrow$ `route_design -directive Explore` $\rightarrow$ `phys_opt_design`.

### Fix 3B' Timing Sweep Table

| Period (ns) | Directive | WNS (ns) | TNS (ns) | Failing Endpoints | Slice LUTs | Slice FFs | Total Power (W) | Timing Status |
|:---:|:---|:---:|:---:|:---:|:---:|:---:|:---:|:---:|
| **8.5** | ExtraTimingOpt | +0.276 | 0.000 | 0 | 1135 | 552 | 0.171 | **MET** |
| **8.5** | Explore | +0.145 | 0.000 | 0 | 1139 | 552 | 0.170 | **MET** |
| **8.5** | Default | +0.142 | 0.000 | 0 | 1145 | 552 | 0.170 | **MET** |
| **8.0** | ExtraTimingOpt | 0.000 | 0.000 | 0 | 1168 | 552 | 0.185 | **MET** |
| **8.0** | Explore | +0.018 | 0.000 | 0 | 1164 | 552 | 0.177 | **MET** |
| **8.0** | Default | +0.092 | 0.000 | 0 | 1169 | 552 | 0.176 | **MET** |
| **7.5** | ExtraTimingOpt | **+0.010** | **0.000** | **0** | **1180** | **552** | **0.186** | **MET** |
| **7.5** | Explore | -0.199 | -2.292 | 19 | 1189 | 567 | 0.188 | FAILED |
| **7.5** | Default | -0.489 | -9.421 | 33 | 1185 | 567 | 0.187 | FAILED |

*Note: In accordance with standard verification rules, a target is met only if WNS $\ge 0.000\text{ ns}$.*

---

## 3. Worst Timing Path Analysis

### Worst Path at 7.5 ns (Best Met Period with ExtraTimingOpt)
- **Clock Period**: 7.500 ns (133.33 MHz)
- **Slack (WNS)**: **+0.010 ns (MET)**
- **Source**: `u_idex/rs2_f_out_reg[2]/C` (rising edge, clocked by `clk`)
- **Destination**: `u_exmem/alu_result_out_reg[24]/D` (rising edge, clocked by `clk`)
- **Data Path Delay**: 7.579 ns
- **Logic Delay**: 2.695 ns (35.558%)
- **Route Delay**: 4.884 ns (64.442%)
- **Logic Levels**: 13 (6 CARRY4, 1 LUT2, 1 LUT3, 5 LUT6)
- **RTL Path Breakdown**:
  1. `u_idex/rs2_f_out_reg[2]/Q` launches EX register `rs2_ex[2]`.
  2. Forwarding logic evaluates hazards for store/ALU operand: `store_data_out[31]_i_11` $\rightarrow$ `store_data_out[31]_i_3` $\rightarrow$ `u_muxes/rd2_fwd[4]`.
  3. ALU B multiplexer selects forwarded operand `alu_b_ex[4]`.
  4. ALU adder carry chain computes arithmetic sum: `CARRY4` chain from bit 0 to bit 24 (`u_idex/alu_result_out_reg[7]_i_7` $\rightarrow$ `reg[27]_i_7/O[0]`).
  5. Result multiplexing LUTs (`alu_result_out[24]_i_2`, `alu_result_out[24]_i_1`) drive `u_exmem/alu_result_out_reg[24]/D`.

### Worst Path at 8.0 ns (All Directives Met)
- **Clock Period**: 8.000 ns (125.00 MHz)
- **Slack (WNS)**: **0.000 ns (MET)**
- **Source**: `u_memwb/rd_f_out_reg[1]/C`
- **Destination**: `u_exmem/alu_result_out_reg[23]/D`
- **Data Path Delay**: 7.881 ns
- **Logic Delay**: 2.673 ns (33.915%)
- **Route Delay**: 5.208 ns (66.085%)
- **Logic Levels**: 13 (6 CARRY4, 1 LUT2, 1 LUT3, 1 LUT4, 4 LUT6)
- **RTL Path**: MEM/WB register `rd_wb[1]` forwarding match $\rightarrow$ ALU B operand mux $\rightarrow$ 32-bit arithmetic adder carry chain $\rightarrow$ EX/MEM ALU result register.

**Key Timing Conclusion**: The critical path in Fix 3B' has completely reverted from the problematic inter-stage `EX branch comparator -> ID JAL -> imem address` path back to the standard intra-EX ALU execution path. The ID-stage JAL redirect is no longer on the critical path.

---

## 4. Architectural Comparison across Variants

| Metric | v0_baseline | Fix 1 (Reg Branch) | Fix 2 (Reg Load Fwd) | Fix 3A (Branch Comp) | Fix 3B (Decode JAL) | Fix 3B' (No EX Dep) |
|---|:---:|:---:|:---:|:---:|:---:|:---:|
| **Snake Instructions** | 11,555,161 | 11,555,161 | 11,555,161 | 11,555,161 | 11,555,161 | **11,555,161** |
| **Snake Cycles** | 17,333,139 | 19,581,331 | 21,194,198 | 21,194,198 | 20,407,718 | **20,407,718** |
| **CPI** | 1.500034 | 1.694596 | 1.834176 | 1.834176 | 1.766113 | **1.766113** |
| **Best Met Period (ns)** | 12.0 | 11.0 | 10.0 | 8.0 | 9.5 | **7.5** (8.0 all dir) |
| **Fmax_met (MHz)** | 83.33 | 90.91 | 100.00 | 125.00 | 105.26 | **133.33** (125.00) |
| **Throughput (MIPS)** | 55.55 | 53.65 | 54.52 | 68.15 | 59.60 | **75.50** (**70.78**) |
| **Slice LUTs** | 1056 | 1060 | 1109 | 1128 | 1107 | **1180** (1168) |
| **Slice FFs** | 558 | 561 | 561 | 568 | 560 | **552** |
| **Total Power (W)** | 0.144 | 0.150 | 0.159 | 0.176 | 0.165 | **0.186** (0.185) |

### Performance Delta: Fix 3B' vs Fix 3A
- **CPI Improvement**: $\frac{1.834176 - 1.766113}{1.834176} = \mathbf{3.71\%}$ reduction in cycles per instruction (786,480 cycles saved).
- **At 8.0 ns (125.00 MHz matched clock)**:
  - Fix 3A: 68.15 MIPS
  - Fix 3B': 70.78 MIPS ($\mathbf{+3.86\%}$ throughput gain)
- **At 7.5 ns (133.33 MHz)**:
  - Fix 3B': 75.50 MIPS ($\mathbf{+10.79\%}$ throughput gain over Fix 3A)

---

## 5. Functional Validation Evidence

### Software Verification
1. **`tests.c`**:
   - 43/43 tests executed and reported `PASS`.
   - `tests_fix3b2.trace` vs `tests_baseline.trace`: **0 diffs (100% identical)**.
   - `tests_fix3b2_reg.dump` vs `tests_baseline_reg.dump`: **0 diffs (100% identical)**.
   - `tests_fix3b2_mem.dump` vs `tests_baseline_mem.dump`: **0 diffs (100% identical)**.
2. **`snake.c`**:
   - Console game execution completed with exit code 0.
   - Retired Instructions: **11,555,161**
   - Simulated Cycles: **20,407,718** (Predicted: 20,407,718, Gap = **0**).
   - `snake_fix3b2.trace` vs `snake_baseline.trace`: **0 diffs (100% identical)**.
   - `snake_fix3b2_reg.dump` vs `snake_baseline_reg.dump`: **0 diffs (100% identical)**.
   - `snake_fix3b2_mem.dump` vs `snake_baseline_mem.dump`: **0 diffs (100% identical)**.

### Directed Hazard Test Suite (22 Checks)
The directed hazard suite (`hazard_test.S` / `tb_hazard_test.sv`) was extended with tests 19–22:
- **Test 1**: load $\rightarrow$ ALU consumer dist 1: **PASS**
- **Test 2**: load $\rightarrow$ ALU consumer dist 2: **PASS**
- **Test 3**: load $\rightarrow$ ALU consumer dist 3: **PASS**
- **Test 4**: load $\rightarrow$ SW rs2 dist 1: **PASS**
- **Test 5**: load $\rightarrow$ SW rs2 dist 2: **PASS**
- **Test 6**: load $\rightarrow$ Branch dist 1: **PASS**
- **Test 7**: load $\rightarrow$ Branch dist 2: **PASS**
- **Test 8**: load $\rightarrow$ Branch dist 3: **PASS**
- **Test 9**: load $\rightarrow$ JALR rs1 dist 1: **PASS**
- **Test 10**: load $\rightarrow$ JALR rs1 dist 2: **PASS**
- **Test 11**: Back-to-back ALU ops: **PASS**
- **Test 12**: Branch after branch: **PASS**
- **Test 13**: Shadow load squashed: **PASS**
- **Test 14**: Shadow JAL squashed: **PASS**
- **Test 15**: JAL after load-use stall: **PASS**
- **Test 16**: Back-to-back JALs: **PASS**
- **Test 17**: JAL `rd=x0` and `rd!=x0`: **PASS**
- **Test 18**: JAL to next instruction: **PASS**
- **Test 19** *(New)*: Taken BEQ immediately followed by JAL (target != branch target, `rd=x1`, verify `x1` unchanged): **PASS**
- **Test 20** *(New)*: Taken JALR immediately followed by JAL (target != JALR target, `rd=x1`, verify `x1` unchanged): **PASS**
- **Test 21** *(New)*: Not-taken branch followed by JAL (JAL redirects normally, link address correct): **PASS**
- **Test 22** *(New)*: JAL two instructions behind a taken branch (`rd=x1`, verify `x1` unchanged): **PASS**

**Result**: 22/22 checks passed, 0 errors, passed bitmask = `0x3FFFFF`.
