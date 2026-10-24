# Ablation Design Note: Structural Independence & Feasibility Analysis

**Date:** October 24, 2026  
**Repository:** WSL `/mnt/c/Users/sharu/Desktop/riscv/fpgaimpimentation`, Windows mirror `C:\Users\sharu\Desktop\gptriscv\files`  
**Base Branches:** `v0_baseline` (commit `6f740af^` / `98b48bf`), `fix3b2-no-ex-dependency` (commit `a3b6b16`)  
**Status:** Pre-Implementation Architectural Specification (Part B)

---

## 1. Overview & Objectives

The optimization path from `v0_baseline` to `fix3b2-no-ex-dependency` (Fix 3B') introduced four discrete microarchitectural modifications:
1. **[F1] Registered Branch/Jump Redirect in EX/MEM**:
   Registers `redirect_taken_mem` and `redirect_target_mem` at the EX/MEM pipeline boundary, severing the direct combinational path from branch evaluation to the PC mux and instruction memory (IMEM) address bus.
2. **[F2] Registered Load Forwarding in MEM/WB**:
   Registers data memory read output (`dmem_rdata`) in the MEM/WB pipeline stage (`load_data_reg`), decoupling the slow asynchronous Block RAM read access time from downstream EX-stage operand muxes, at the cost of extending the load-use hazard penalty from 1 cycle to 2 cycles.
3. **[F3A] Dedicated Parallel Branch Comparator in EX**:
   Moves branch condition evaluation (`==`, `!=`, `<`, `>=`, `<u`, `>=u`) from the 32-bit ALU subtractor carry chain to a dedicated parallel magnitude and equality comparator inside `branch_jump_unit.sv`, allowing branch decisions to be computed concurrently with arithmetic execution.
4. **[F3B'] Decode-Stage Speculative JAL Resolution**:
   Decodes and computes unconditional jump target addresses (`PC + imm_j`) early in the ID stage using only IF/ID pipeline registers, reducing the JAL misprediction penalty from 3 cycles to 1 cycle. In Fix 3B', the speculative ID JAL redirect is severed from EX-stage branch status (`!redirect_taken_ex` eliminated), relying on the higher-priority registered MEM redirect flush for exact hazard resolution.

The purpose of this ablation study is to systematically isolate each microarchitectural contribution by evaluating:
- **Bottom-Up Single-Fix Variants**: Implementing exactly one modification on top of `v0_baseline`.
- **Top-Down Leave-One-Out (LOO) Variants**: Removing exactly one modification from the fully optimized `fix3b2` core.

---

## 2. Analysis of Single-Fix Variants on top of `v0_baseline`

### Variant (i): Fix 3A Alone (`v0_baseline` + Dedicated Branch Comparator)

* **Architectural Definition**: Retain the baseline 5-stage pipeline with combinational branch redirects (redirects directly from EX to PC and IMEM in the same cycle) and combinational load data forwarding (raw `dmem_rdata` forwarded from MEM to EX). Replace only the branch condition evaluation logic so that `branch_jump_unit.sv` evaluates branch conditions directly from forwarded operands (`alu_a_ex`, `alu_b_ex`) rather than inspecting the ALU subtractor status flags (`alu_zero`, `alu_negative`, `alu_overflow`).
* **Independence Assessment**: **FEASIBLE & INDEPENDENT**.
  - *Dependency on Fix 1 (Registered Redirect)*: None. The parallel comparator evaluates its condition within the EX stage and outputs `branch_taken_ex` directly to `pc_next_gen.sv` combinationally, identically to baseline.
  - *Dependency on Fix 2 (Registered Load Forwarding)*: None. The comparator operates on whatever operands are presented to EX (including combinational BRAM load data).
* **RTL Files and Signals Changed**:
  - `branch_jump_unit.sv`:
    - Remove inputs: `alu_zero_in`, `alu_negative_in`, `alu_overflow_in`.
    - Add inputs: `logic [31:0] rs1_val_in`, `logic [31:0] rs2_val_in`.
    - Implement parallel comparison logic:
      ```systemverilog
      wire eq  = (rs1_val_in == rs2_val_in);
      wire ltu = (rs1_val_in < rs2_val_in);
      wire lt  = ($signed(rs1_val_in) < $signed(rs2_val_in));
      ```
    - Drive `branch_taken_out` based on `funct3` using `eq`, `lt`, `ltu`.
  - `rv32i_core_pipelined_full.sv`:
    - Disconnect `alu_zero_ex`, `alu_negative_ex`, `alu_overflow_ex` from `branch_jump_unit`.
    - Connect `alu_a_ex` and `alu_b_ex` (or forwarded operands) directly to `branch_jump_unit`.
  - `alu.sv`:
    - Retain arithmetic operations; status flag outputs can remain unconnected.
* **Predicted Timing & Performance**:
  - Eliminates the ALU 32-bit adder carry chain from branch condition generation.
  - However, the combinational cross-stage loop from `u_dmem` through the new comparator into `pc_next` and the IMEM address pin remains active. Clock period is expected to improve moderately from 14.5 ns to $\sim 13.0 - 13.5\text{ ns}$.
  - Cycle counts and CPI will match `v0_baseline` identically (17,333,139 cycles on Snake; 273,371 cycles on Dhrystone).
* **Target Branch**: `ablation-fix3a-alone` branched from `v0_baseline`.

---

### Variant (ii): Fix 2 Alone (`v0_baseline` + Registered Load Forwarding)

* **Architectural Definition**: Register data memory read outputs (`dmem_rdata`) at the MEM/WB boundary (`load_data_reg`), requiring a 2-cycle load-use stall when an instruction in EX consumes data loaded in MEM. Retain combinational branch redirects from EX directly to the PC and IMEM address bus.
* **Independence Assessment**: **FEASIBLE & VALIDATED EMPIRICALLY** *(initially classified as NOT INDEPENDENT prior to implementation; see dated post-implementation note below)*.

> [!NOTE]
> **Empirical Validation Note (Dated: October 24, 2026):**  
> Contrary to the preliminary pre-implementation hypothesis below, Variant (ii) (`ablation-fix2-alone`) **was successfully built, fully evaluated, and validated**. It passed:
> - All 22 directed hazard checks in `hazard_test.S` (0 errors)
> - All 44 individual unit checks in `tests.c` (commit trace, regfile, and memory dump 100% bit-for-bit identical to baseline, exit 0)
> - All three deterministic bare-metal benchmark workloads with identical checksums:
>   - Dhrystone 2.1: 285,753 cycles (CPI 1.455088), CRC32 `0x48a37869`, exit 0
>   - Snake: 18,946,006 cycles (CPI 1.639614), CRC32 `0xecacf0d1`, exit 0
>   - CoreMark: 134,988,422 cycles (CPI 1.459772), CRC32 `0x623ee01d`, exit 0
>
> In Vivado physical synthesis, `ablation-fix2-alone` achieved an All-Three-Pass $F_{\max}$ of **80.00 MHz (12.5 ns)** and Best-of-Three $F_{\max}$ of **86.96 MHz (11.5 ns)**. The combinational PC priority logic `pc_write = ~hazard_stall || (pc_src_ex != 2'b00)` operated cleanly without race conditions or instruction loss. The original pre-implementation rationale is preserved below for historical context.

* **Original Pre-Implementation Technical Justification (Preserved for Context)**:
  1. **Timing Asymmetry & Bottleneck Persistence**:
     In `v0_baseline`, the critical path is 14.200 ns across 15 logic levels. Even when a branch is comparing non-load operands (e.g., an ALU instruction in EX/MEM forwarding to an ALU instruction in EX to a branch compare), the path `alu_result_exmem -> fwd_mux -> ALU -> branch_compare -> pc_mux -> imem_addr` already consumes $\sim 13.5\text{ ns}$. Registering load data in MEM/WB eliminates the load-forwarding path but leaves this 13.5 ns combinational loop through IF intact. Fix 2 cannot deliver its targeted 10.0 ns operating frequency without Fix 1.
  2. **Hazard Stall & Combinational PC Interaction**:
     Under a 2-cycle load-use hazard, the instruction in ID is stalled while the load advances from MEM to WB. If a branch is currently in EX, the hazard detection unit must freeze the pipeline. In `v0_baseline`, an EX branch redirect immediately changes the PC and squashes IF/ID. If a load-use stall simultaneously freezes PC and IF/ID, a priority conflict arises between `hazard_stall` (which holds PC) and `branch_taken_ex` (which redirects PC). In Fix 1, this conflict is cleanly resolved because branch redirects are registered at EX/MEM and unconditionally override `hazard_stall` in MEM. Without Fix 1's registered redirect stage, the interaction between multi-cycle load stalls and combinational EX redirects introduces glitching and structural race conditions in the PC multiplexer.
  3. **Original Conclusion**: Marked **NOT INDEPENDENT**. Fix 2 fundamentally relies on Fix 1's registered redirect boundary to establish a clean, decoupled execution stage.

---

### Variant (iii): Fix 1 Alone (`v0_baseline` + Registered Branch Redirect)

* **Architectural Definition**: Register branch and jump redirects at the EX/MEM boundary (`redirect_taken_mem_reg`, `redirect_target_mem_reg`), severing the EX-to-IF combinational loop. Retain combinational, unflopped load data forwarding from `u_dmem`.
* **Independence Assessment**: **FEASIBLE & INDEPENDENT**.
* **Status**: **ALREADY FULLY IMPLEMENTED & EVALUATED**.
  - Exists on branch `fix1-registered-branch-redirect`.
  - Timing: All three directives pass at **12.0 ns (83.33 MHz)**.
  - Cycle count: 19,581,331 cycles on Snake (1.694596 CPI); 305,951 cycles on Dhrystone (1.557938 CPI).

---

## 3. Analysis of Leave-One-Out (LOO) Variants on Fix 3B'

Full Fix 3B' combines:
$$\text{Full Fix 3B'} = \text{[F1: Registered Redirect]} + \text{[F2: Registered Load Fwd]} + \text{[F3A: Dedicated Comparator]} + \text{[F3B': Early ID JAL]}$$

We evaluate all four single-omission permutations:

| Variant Code | Description | Mathematical Composition | Architectural Feasibility | Implementation Status |
|:---|:---|:---:|:---:|:---:|
| **LOO 1** | Omit Early ID JAL | $\text{Fix 3B'} - \text{F3B'} = \text{F1} + \text{F2} + \text{F3A}$ | **FEASIBLE** | Already exists as **Fix 3A** (`fix3a-branch-comparator`) |
| **LOO 2** | Omit Dedicated Comparator | $\text{Fix 3B'} - \text{F3A} = \text{F1} + \text{F2} + \text{F3B'}$ | **FEASIBLE** | **Candidate for Part C** (`ablation-no-fix3a`) |
| **LOO 3** | Omit Registered Load Fwd | $\text{Fix 3B'} - \text{F2} = \text{F1} + \text{F3A} + \text{F3B'}$ | **FEASIBLE** | **Candidate for Part C** (`ablation-no-fix2`) |
| **LOO 4** | Omit Registered Redirect | $\text{Fix 3B'} - \text{F1} = \text{F2} + \text{F3A} + \text{F3B'}$ | **NOT INDEPENDENT** | Infeasible (violates Fix 3B' flush hierarchy) |

---

### LOO 1: Omit Early ID JAL (`Fix 3B' - F3B'`)
- **Composition**: Registered redirect (F1) + Registered load forwarding (F2) + Dedicated branch comparator (F3A). JAL is resolved in EX/MEM with a 3-cycle mispredict penalty.
- **Status**: Identically **Fix 3A** (`fix3a-branch-comparator`).
- **Timing & Performance**: Already verified. Meets timing at **8.0 ns (125.00 MHz)** across all three directives. Retires Snake in 21,194,198 cycles (1.834176 CPI) and Dhrystone in 318,333 cycles (1.620989 CPI).

---

### LOO 2: Omit Dedicated Branch Comparator (`Fix 3B' - F3A`)
- **Composition**: Registered redirect (F1) + Registered load forwarding (F2) + Early ID JAL (F3B'). Conditional branches revert to using the ALU subtractor carry chain in EX.
- **Independence Assessment**: **FEASIBLE**.
- **RTL Modifications (from `fix3b2-no-ex-dependency`)**:
  1. `branch_jump_unit.sv`: Revert to sampling ALU condition flags (`alu_zero_in`, `alu_negative_in`, `alu_overflow_in`).
  2. `rv32i_core_pipelined_full.sv`: Reconnect ALU condition outputs in EX to `branch_jump_unit`.
  3. `rv32i_core_pipelined_full.sv`: Keep `jal_taken_id = is_jal_id && !hazard_stall && !redirect_taken_mem` intact.
- **Predicted Timing**:
  - The critical path will shift from the internal EX adder to the ALU subtractor carry chain to `redirect_taken_mem_reg/D`.
  - Expected to close at **10.0 ns (100.00 MHz)** All-3-Pass, matching Fix 2.
- **Predicted Cycles & CPI**:
  - Re-evaluating branches with the ALU subtractor does not alter cycle counts.
  - Cycle count matches Fix 3B' exactly: **20,407,718 cycles on Snake (1.766113 CPI)** and **313,057 cycles on Dhrystone (1.594123 CPI)**.
- **Target Branch**: `ablation-no-fix3a` branched from `fix3b2-no-ex-dependency`.

---

### LOO 3: Omit Registered Load Forwarding (`Fix 3B' - F2`)
- **Composition**: Registered redirect (F1) + Dedicated branch comparator (F3A) + Early ID JAL (F3B'). Load data forwarding reverts to combinational unflopped BRAM read data (`dmem_rdata`).
- **Independence Assessment**: **FEASIBLE**.
- **RTL Modifications (from `fix3b2-no-ex-dependency`)**:
  1. `mem_wb_reg.sv`: Eliminate `load_data_reg` and register outputs.
  2. `forwarding_unit.sv`: Restore combinational MEM-stage load forwarding (`dmem_rdata -> EX`).
  3. `hazard_detection_unit.sv`: Restore 1-cycle load-use stall logic (`is_load_ex && (rd_ex == rs1_id || rd_ex == rs2_id)`).
- **Predicted Timing**:
  - The critical path will originate at `u_dmem/g_bank[*].mem_reg/CLKARDCLK` (BRAM clock-to-out), travel through operand forwarding muxes, through the dedicated branch comparator or ALU logic, and terminate at `u_exmem/alu_result_out_reg/D` or `redirect_taken_mem_reg/D`.
  - Expected All-3-Pass period: **11.0 ns to 12.0 ns** (83.33 to 90.91 MHz).
- **Predicted Cycles & CPI**:
  - Combines the 1-cycle JAL penalty of Fix 3B' with the 1-cycle load-use stall penalty of Fix 1!
  - Snake load-use stalls drop from 2,894,457 to 1,281,590 cycles (saving 1,612,867 cycles).
  - Total Snake cycles: $20,407,718 - 1,612,867 = \mathbf{18,794,851\text{ cycles}}$ ($\mathbf{1.626533\text{ CPI}}$).
  - Total Dhrystone cycles: $313,057 - 12,382 = \mathbf{300,675\text{ cycles}}$ ($\mathbf{1.531072\text{ CPI}}$).
- **Target Branch**: `ablation-no-fix2` branched from `fix3b2-no-ex-dependency`.

---

### LOO 4: Omit Registered Branch Redirect (`Fix 3B' - F1`)
- **Composition**: Registered load forwarding (F2) + Dedicated branch comparator (F3A) + Early ID JAL (F3B'), but with combinational branch redirect from EX to IF.
- **Independence Assessment**: **NOT INDEPENDENT (Architecturally Infeasible)**.
- **Technical Justification**:
  1. **Speculative JAL Safety Invariant Violation**:
     Fix 3B' eliminates `!redirect_taken_ex` from `jal_taken_id` because it relies on the registered redirect in MEM having top priority in the PC multiplexer and unconditionally flushing IF/ID, ID/EX, and EX/MEM. If branch redirects are combinational from EX, a taken branch in EX and a speculative JAL in ID simultaneously attempt to drive the PC in the same clock cycle.
  2. **Re-introduction of the Cross-Stage Critical Path**:
     If `branch_taken_ex` is given combinational priority over `jal_taken_id`, `jal_taken_id` must be gated by `!branch_taken_ex`. This directly reconstructs the 9-logic-level combinational loop spanning EX comparator $\rightarrow$ ID JAL gate $\rightarrow$ PC multiplexer $\rightarrow$ IMEM address pin that caused the Fix 3B frequency drop!
  3. **Conclusion**: Marked **NOT INDEPENDENT**.

---

## 4. Summary Matrix of Feasible Ablation Variants for Part C

From the rigorous architectural evaluation, the feasible ablation variants to be implemented and swept in Part C are:

| Variant Identifier | Classification | Base Branch | Core Composition | Purpose & Architectural Significance |
|:---|:---|:---:|:---:|:---|
| **`ablation-fix3a-alone`** | Bottom-Up Single-Fix | `v0_baseline` | Baseline + Dedicated Comparator | Measures the isolated frequency gain of replacing the ALU subtractor with a parallel comparator when cross-stage loops remain unflopped. |
| **`ablation-no-fix3a`** | Top-Down Leave-One-Out | `fix3b2-no-ex-dependency` | Full Fix 3B' minus Comparator (F1 + F2 + F3B') | Measures the isolated frequency and resource impact of the dedicated comparator in an otherwise fully pipelined core. |
| **`ablation-no-fix2`** | Top-Down Leave-One-Out | `fix3b2-no-ex-dependency` | Full Fix 3B' minus Load Reg (F1 + F3A + F3B') | Measures the performance trade-off of 1-cycle vs 2-cycle load-use stalls combined with early JAL resolution. |

*(Note: `fix1-alone` and `fix3b-alone` [LOO 1 / Fix 3A] already exist as clean, fully swept branches in the repository and require no reimplementation).*
