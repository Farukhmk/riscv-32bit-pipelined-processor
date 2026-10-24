# Final Synthesis & Implementation Results: Normalized Evaluation of RV32I Core Variants

**Date:** October 24, 2026  
**Target Device:** Xilinx Artix-7 `xc7a100tcsg324-1`  
**EDA Tool:** Vivado v2025.1 (win64)  
**Implementation Flow:** `synth_design` $\rightarrow$ `opt_design` $\rightarrow$ `place_design` $\rightarrow$ `phys_opt_design` $\rightarrow$ `route_design -directive Explore` $\rightarrow$ `phys_opt_design`  
**Repository Branch:** `fix3b2-no-ex-dependency` (Git Tag: `v-final-fix3b2`)  
**Artifacts Generated:** `final_results.md`, `analysis/final_results.csv`, `analysis/sweep_results.csv`, `workload_results.md`

---

## 1. Executive Summary

This document presents the definitive, normalized architectural and physical implementation comparison across all six pipelined RV32I core variants:
1. **`v0_baseline`**: Reference 5-stage core with combinational branch redirects and unflopped load forwarding.
2. **`fix1-registered-branch-redirect`**: Registered branch/jump redirect in EX/MEM, cutting the cross-stage redirect loop into IF.
3. **`fix2-registered-load-forwarding`**: Registered load data forwarding in MEM/WB, eliminating asynchronous memory clock-to-out paths from EX.
4. **`fix3a-branch-comparator`**: Dedicated parallel equality and magnitude comparator in EX, bypassing the ALU subtractor for branches.
5. **`fix3b-decode-jal`**: Early unconditional JAL resolution in ID stage, but with an inadvertent combinational gate on `!redirect_taken_ex`.
6. **`fix3b2-no-ex-dependency`**: Optimized Fix 3B' with `!redirect_taken_ex` eliminated, allowing clean speculative ID-stage JAL redirects while preserving exact architectural state via higher-priority MEM flush.

Across two deterministic bare-metal benchmarks (**Snake**, 11,555,161 instructions; and **Dhrystone 2.1**, 196,382 instructions), the core achieves a net throughput improvement of **+53.9% MIPS on Snake** (up to **+58.5% MIPS** in Best-of-3) and **+58.3% MIPS on Dhrystone** (up to **+63.0% MIPS** in Best-of-3), while scaling core frequency from **68.97 MHz to 125.00 MHz** (All-3-Pass) and **133.33 MHz** (Best-of-3).

---

## 2. Unified Master Results Table

The table below synthesizes the physical implementation metrics and cycle-accurate performance for all six variants.

*Definitions*:
- **Best-of-3 $F_{\max}$**: Peak frequency (lowest period) where at least one placement directive (`ExtraTimingOpt`, `Explore`, or `Default`) achieved $WNS \ge 0.000\text{ ns}$.
- **All-3-Pass $F_{\max}$**: The highest robust frequency (lowest period) where **all three** placement directives (`ExtraTimingOpt`, `Explore`, and `Default`) simultaneously met timing ($WNS \ge 0.000\text{ ns}$).
- **CPI**: Reconciled architectural cycles per instruction (Dhrystone: 196,382 inst; Snake: 11,555,161 inst).
- **MIPS**: Effective execution rate calculated as $F_{\max} / \text{CPI}$.
- **LUTs / FFs**: Resource utilization at the robust All-3-Pass clock period.
- **Power**: Total on-chip power measured at the common clock frequency of **66.67 MHz (15.0 ns)** across all variants.

| Metric | `v0_baseline` | `fix1` | `fix2` | `fix3a` | `fix3b` | `fix3b2` (Fix 3B') |
|:---|:---:|:---:|:---:|:---:|:---:|:---:|
| **Best-of-3 Period (ns)** | 14.0 ns | 12.0 ns | 9.5 ns | 8.0 ns | 9.5 ns | **7.5 ns** |
| **Best-of-3 $F_{\max}$ (MHz)** | 71.43 MHz | 83.33 MHz | 105.26 MHz | 125.00 MHz | 105.26 MHz | **133.33 MHz** |
| *Best Directive & WNS* | Extra (+0.026) | Extra (+0.115) | Extra (+0.029) | Explore (+0.171) | Extra (+0.094) | **Extra (+0.010)** |
| **All-3-Pass Period (ns)** | 14.5 ns | 12.0 ns | 10.0 ns | 8.0 ns | 9.5 ns | **8.0 ns** |
| **All-3-Pass $F_{\max}$ (MHz)** | 68.97 MHz | 83.33 MHz | 100.00 MHz | 125.00 MHz | 105.26 MHz | **125.00 MHz** |
| *All-3 WNS Spread (ns)* | +0.010 to +0.093 | +0.061 to +0.115 | +0.141 to +0.284 | +0.043 to +0.171 | +0.006 to +0.094 | **0.000 to +0.092** |
| **CPI (Dhrystone 2.1)** | **1.392037** | 1.557938 | 1.620989 | 1.620989 | 1.594123 | **1.594123** |
| **CPI (Snake)** | **1.500034** | 1.694596 | 1.834176 | 1.834176 | 1.766113 | **1.766113** |
| **MIPS (Best $F_{\max}$, Dhrystone)** | 51.31 | 53.49 | 64.94 | 77.11 | 66.03 | **83.64** |
| **MIPS (Best $F_{\max}$, Snake)** | 47.62 | 49.18 | 57.39 | 68.15 | 59.60 | **75.50** |
| **MIPS (All-3-Pass, Dhrystone)** | 49.54 | 53.49 | 61.69 | 77.11 | 66.03 | **78.41** |
| **MIPS (All-3-Pass, Snake)** | 45.98 | 49.18 | 54.52 | 68.15 | 59.60 | **70.78** |
| **Slice LUTs (at All-3-Pass)** | 1,383 | 1,372 | 1,071 | 1,128 | 1,104 | 1,168 |
| **Slice FFs (at All-3-Pass)** | 487 | 520 | 552 | 568 | 560 | 552 |
| **Power at 66.67 MHz (W)** | 0.145 W | 0.139 W | 0.136 W | 0.136 W | 0.136 W | **0.136 W** |
| **Limiting Path Family** | MEM $\rightarrow$ EX $\rightarrow$ IF loop | MEM $\rightarrow$ EX redirect | EX Sub $\rightarrow$ Compare | Internal EX shift/ALU | False EX $\rightarrow$ ID $\rightarrow$ IF | **Internal EX adder carry** |

---

## 3. Ordered Progression of the Limiting Critical Path

The evolution across variants illustrates how architectural pipelining successfully cuts multi-stage combinational paths until logic delays are dominated solely by intra-stage arithmetic:

```mermaid
flowchart TD
    A["v0_baseline (14.5 ns / 68.97 MHz)<br>MEM->EX->IF Cross-Stage Loop<br>(DMEM read -> ALU -> Branch Compare -> PC -> IMEM)"] 
    -->|Register redirect in EX/MEM| B["fix1 (12.0 ns / 83.33 MHz)<br>MEM->EX Cross-Stage Path<br>(DMEM read -> ALU -> Branch Compare -> Redirect Reg)"]
    B -->|Register load forwarding in MEM/WB| C["fix2 (10.0 ns / 100.00 MHz)<br>EX Subtraction to Branch Compare<br>(MEM/WB Flop -> ALU Subtractor Carry Chain -> Redirect Reg)"]
    C -->|Dedicated parallel comparator in EX| D["fix3a (8.0 ns / 125.00 MHz)<br>Internal EX Data Path<br>(EX/MEM Flop -> Operand Mux -> ALU Shifter/Logic -> EX/MEM Reg)"]
    D -.->|Early JAL with !redirect_taken_ex dependency| E["fix3b (9.5 ns / 105.26 MHz) [REGRESSION]<br>False EX->ID->IF Cross-Stage Path<br>(EX Compare -> !redirect_taken_ex -> ID JAL -> PC -> IMEM)"]
    E -->|Remove !redirect_taken_ex dependency| F["fix3b2 (8.0 ns All-3 / 7.5 ns Best / 133.33 MHz)<br>Internal EX Adder Carry Chain<br>(MEM/WB Flop -> Operand Mux -> ALU 32-bit Adder -> EX/MEM Reg)"]

    style A fill:#ffcccc,stroke:#cc0000,stroke-width:2px
    style B fill:#ffe6cc,stroke:#d97706,stroke-width:2px
    style C fill:#fff2cc,stroke:#b45309,stroke-width:2px
    style D fill:#d5e8d4,stroke:#27ae60,stroke-width:2px
    style E fill:#f8cecc,stroke:#b85450,stroke-width:2px
    style F fill:#bbf7d0,stroke:#16a34a,stroke-width:3px
```

### 1. `v0_baseline` $\rightarrow$ `fix1`: Severing the EX-to-IF Loop
- **Baseline Critical Path**: Initiates at `u_dmem/g_bank[3].mem_reg/CLKARDCLK` (BRAM clock-to-out), traverses the MEM/WB forwarding mux, enters EX operand muxes, travels the entire 32-bit ALU addition carry chain, passes through branch comparison, through the PC mux, and arrives at the Instruction BRAM address input `regs_reg_r1_0_31_0_5_i_19/ADDRARDADDR[8]` (IMEM fetch). Total delay: 14.200 ns (15 logic levels).
- **Transformation**: `fix1` inserts the `redirect_taken_mem_reg` and `redirect_target_mem_reg` pipeline registers in the EX/MEM stage.
- **Result**: The combinational path no longer reaches the IF stage or `imem`. The critical path now stops cleanly at `redirect_taken_mem_reg/D`, shortening the period from 14.5 ns to **12.0 ns (+20.8% frequency boost)**.

### 2. `fix1` $\rightarrow$ `fix2`: Decoupling Memory Clock-to-Out from EX
- **Fix 1 Critical Path**: Still begins at the Data Memory BRAM output (`u_dmem/g_bank[1].mem_reg/CLKARDCLK`), traversing raw BRAM read output through forwarding muxes into EX comparison logic before reaching `redirect_taken_mem_reg/D`.
- **Transformation**: `fix2` registers the load data in MEM/WB (`load_data_reg`) and forwards only registered data. Load-to-use hazards now stall for 2 cycles instead of 1.
- **Result**: BRAM clock-to-out is completely isolated from the execution stage. The critical path startpoint shifts from a BRAM macro cell to a standard slice flip-flop (`u_memwb/rd_f_out_reg[0]/C`). The minimum period drops from 12.0 ns to **10.0 ns (+20.0% frequency boost)**.

### 3. `fix2` $\rightarrow$ `fix3a`: Eliminating ALU Subtraction from Branch Evaluation
- **Fix 2 Critical Path**: Originates at `u_memwb/rd_f_out_reg[0]/C`, travels through operand forwarding, and executes a full 32-bit ALU subtract (`result0_carry`) to evaluate branch condition flags (`zero`, `negative`, `overflow`) before latching into `redirect_taken_mem_reg/D`. Total delay: 9.667 ns (16 logic levels).
- **Transformation**: `fix3a` introduces a dedicated parallel comparator in EX that computes signed/unsigned magnitude and equality directly on forwarded operands in parallel with the ALU adder.
- **Result**: The branch condition path is decoupled from the ALU adder carry chain. The critical path becomes strictly internal to EX data execution (`u_exmem/rd_f_out_reg[3]/C` $\rightarrow$ ALU shifter/logic $\rightarrow$ `u_exmem/alu_result_out_reg[22]/D`), dropping the period from 10.0 ns to **8.0 ns (+25.0% frequency boost)**.

### 4. `fix3a` $\rightarrow$ `fix3b`: The False Cross-Stage Dependency Regression
- **Motivation**: In Fix 2 and Fix 3A, every JAL incurs a 3-cycle mispredict flush because it redirects from MEM. Fix 3B decodes JAL early in ID to reduce the penalty to 1 cycle.
- **The Bug**: Line 348 of Fix 3B RTL assigned `jal_taken_id = is_jal_id && !hazard_stall && !redirect_taken_mem && !redirect_taken_ex`. The term `!redirect_taken_ex` combinationally coupled the EX branch comparator carry chain into the ID JAL redirect and back out to the `imem` address pin (`imm_ext_i_11/ADDRARDADDR[9]`).
- **Result**: A 9-logic-level combinational loop spanning EX $\rightarrow$ ID $\rightarrow$ IF was created, causing a timing regression from 8.0 ns back up to **9.5 ns (-15.8% frequency drop)**.

### 5. `fix3b` $\rightarrow$ `fix3b2`: True ID-Stage Resolution (Fix 3B')
- **Transformation**: In `fix3b2`, `&& !redirect_taken_ex` is deleted. JAL speculatively redirects in ID. If a preceding branch in EX evaluates as taken, it registers in MEM on the next cycle, and because the registered MEM redirect has top priority in the PC multiplexer and unconditionally asserts `flush_if_id`, `flush_id_ex`, and `flush_ex_mem`, any transient wrong-path JAL redirect is squashed before reaching writeback.
- **Result**: The combinational EX $\rightarrow$ ID $\rightarrow$ IF link is broken. The critical path returns to the internal EX adder carry chain (`u_memwb/rd_f_out_reg[1]/C` $\rightarrow$ ALU adder $\rightarrow$ `u_exmem/alu_result_out_reg[23]/D`). Timing closure is fully restored to **8.0 ns (125.00 MHz) All-3-Pass**, and achieves **7.5 ns (133.33 MHz)** Best-of-3 with ExtraTimingOpt!

---

## 4. Worst Timing Path Breakdown at All-3-Pass Period

| Variant | Period & WNS | Startpoint Cell | Endpoint Cell | Logic / Route Split | RTL Functional Signals |
|:---|:---:|:---|:---|:---:|:---|
| **`v0_baseline`** | 14.5 ns<br>+0.023 ns | `u_dmem/g_bank[3].mem_reg/CLKARDCLK` | `regs_reg_r1_0_31_0_5_i_19/ADDRARDADDR[8]` | 4.980 ns (35.1%) logic<br>9.220 ns (64.9%) route | `dmem_rdata` $\rightarrow$ `memwb/fwd` $\rightarrow$ `alu_b_ex` $\rightarrow$ `alu_result` $\rightarrow$ `taken` $\rightarrow$ `pc_next` $\rightarrow$ `imem_addr` |
| **`fix1`** | 12.0 ns<br>+0.115 ns | `u_dmem/g_bank[1].mem_reg/CLKARDCLK` | `redirect_taken_mem_reg/D` | 3.818 ns (32.4%) logic<br>7.967 ns (67.6%) route | `dmem_rdata` $\rightarrow$ `memwb/fwd` $\rightarrow$ `alu_a_ex` $\rightarrow$ `alu_result` $\rightarrow$ `taken` $\rightarrow$ `redirect_taken_mem` |
| **`fix2`** | 10.0 ns<br>+0.284 ns | `u_memwb/rd_f_out_reg[0]/C` | `redirect_taken_mem_reg/D` | 3.129 ns (32.4%) logic<br>6.538 ns (67.6%) route | `rd_f_out` $\rightarrow$ `rd2_fwd` $\rightarrow$ `alu_b_ex` $\rightarrow$ `result0_carry` (sub) $\rightarrow$ `taken` $\rightarrow$ `redirect_taken_mem` |
| **`fix3a`** | 8.0 ns<br>+0.043 ns | `u_exmem/rd_f_out_reg[3]/C` | `u_exmem/alu_result_out_reg[22]/D` | 1.448 ns (18.3%) logic<br>6.456 ns (81.7%) route | `rd_f_out` $\rightarrow$ `rd1_fwd` $\rightarrow$ `alu_a_ex` $\rightarrow$ shifter/logic $\rightarrow$ `alu_result_out` |
| **`fix3b`** | 9.5 ns<br>+0.094 ns | `u_memwb/rd_f_out_reg[4]/C` | `imm_ext_i_11/ADDRARDADDR[9]` | 2.273 ns (26.1%) logic<br>6.445 ns (73.9%) route | `rd_f_out` $\rightarrow$ `taken` (EX) $\rightarrow$ `!redirect_taken_ex` $\rightarrow$ `jal_taken_id` (ID) $\rightarrow$ `pc_next` $\rightarrow$ `imem_addr` |
| **`fix3b2`** | 8.0 ns<br>0.000 ns | `u_memwb/rd_f_out_reg[1]/C` | `u_exmem/alu_result_out_reg[23]/D` | 2.673 ns (33.9%) logic<br>5.208 ns (66.1%) route | `rd_f_out` $\rightarrow$ `rd2_fwd` $\rightarrow$ `alu_b_ex` $\rightarrow$ `result0_carry` (add) $\rightarrow$ `alu_result_out` |

---

## 5. Normalized Power Comparison at Matched Frequency (66.67 MHz / 15.0 ns)

To ensure a scientifically valid, normalized power comparison without confounding frequency scaling effects ($P \propto C \cdot V^2 \cdot f$), total on-chip power was measured under identical vector-less activity propagation at **66.67 MHz (15.0 ns)** across all six variants:

| Variant | Total Power at 66.67 MHz (W) | Device Static Power (W) | Dynamic Power (W) | Power Delta vs Baseline |
|:---|:---:|:---:|:---:|:---:|
| **`v0_baseline`** | **0.145 W** | 0.098 W | 0.047 W | Reference |
| **`fix1`** | **0.139 W** | 0.098 W | 0.041 W | -4.1% (-6 mW) |
| **`fix2`** | **0.136 W** | 0.098 W | 0.038 W | -6.2% (-9 mW) |
| **`fix3a`** | **0.136 W** | 0.098 W | 0.038 W | -6.2% (-9 mW) |
| **`fix3b`** | **0.136 W** | 0.098 W | 0.038 W | -6.2% (-9 mW) |
| **`fix3b2`** | **0.136 W** | 0.098 W | 0.038 W | **-6.2% (-9 mW)** |

### Power Observations
1. **Dynamic Power Reduction**: As combinational cross-stage loops are pipelined with registers (`fix1` and `fix2`), false glitches and spurious transitions across the ALU carry chain and memory decoders are suppressed, lowering dynamic power from 47 mW to 38 mW.
2. **Iso-Frequency Equivalence**: Across `fix2`, `fix3a`, `fix3b`, and `fix3b2`, total power is identically **0.136 W** at 66.67 MHz. The additional comparator logic in Fix 3A and the ID-stage JAL adder in Fix 3B/3B' do not measurably increase dynamic dissipation under standard activity rates.

---

## 6. Throughput & Speedup Synthesis

Comparing throughput across variants reveals the interplay between cycle efficiency (CPI) and clock rate ($F_{\max}$):

1. **Trade-off of Pipelining (Fix 1 & Fix 2)**:
   - Registering branch redirects and load forwarding increases the penalty of control transfers and load-use dependencies. CPI increases from 1.500 to 1.834 on Snake (+22.3% cycle penalty).
   - However, clock frequency increases from 68.97 MHz to 100.00 MHz (+45.0% frequency gain).
   - Net throughput advances from **45.98 MIPS to 54.52 MIPS (+18.6% net gain)**.
2. **Frequency Unlocking (Fix 3A)**:
   - Dedicated comparison logic delivers an iso-CPI frequency jump to 125.00 MHz (+25.0% frequency boost), elevating throughput to **68.15 MIPS (+48.2% over baseline)**.
3. **CPI Recovery + Peak Frequency (Fix 3B' / `fix3b2`)**:
   - Resolving JAL early in the ID stage saves 786,480 cycles on Snake, reducing CPI from 1.834 to 1.766.
   - Eliminating the `!redirect_taken_ex` dependency fully preserves the 125.00 MHz All-3-Pass timing closure, and unlocks **133.33 MHz** Best-of-3 timing.
   - At 125.00 MHz All-3-Pass, throughput reaches **70.78 MIPS (+53.9% net gain)**.
   - At 133.33 MHz Best-of-3, throughput reaches **75.50 MIPS (+58.5% net gain)**.
