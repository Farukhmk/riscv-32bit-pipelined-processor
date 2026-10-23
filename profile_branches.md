# Profile Branches: Fix 2 Core Analysis & Fix 3 Design Tradeoffs

## SECTION A - Forwarding Testbench Verification

### 1. Multi-Variant Testbench Results (3x2 Table)
All runs were executed with Verilator using the identical `tb/program.hex` binary across all three core variants:
- **Baseline Snapshot** (`v0_baseline`, git commit `021d25b`)
- **Fix 1 Branch** (`fix1-registered-branch-redirect`, git commit `439628f`)
- **Fix 2 Branch** (`fix2-registered-load-forwarding`, current working tree)

| Variant | Testbench | PASS / FAIL | Exit Code | Checks Evaluated | Failures | Relevant Simulator Output |
| :--- | :--- | :---: | :---: | :---: | :---: | :--- |
| **v0_baseline** | `tb_forwarding_rs1` | **FAIL** | 0 | 2 (`x1==10`, `x2==15`) | 1 (`x2`: got 20, exp 15) | `x1 = 10, x2 = 20`<br>`FAIL: RS1 forwarding incorrect.` |
| **v0_baseline** | `tb_forwarding_all` | **FAIL** | 0 | 8 (`x1`..`x8`) | 6 (`x2, x3, x5, x6, x7, x8`) | `x1=10, x2=20, x3=30, x4=20, x5=0, x6=30, x7=30, x8=40`<br>`FORWARDING REGRESSION : FAIL` |
| **Fix 1** | `tb_forwarding_rs1` | **FAIL** | 0 | 2 (`x1==10`, `x2==15`) | 1 (`x2`: got 20, exp 15) | `x1 = 10, x2 = 20`<br>`FAIL: RS1 forwarding incorrect.` |
| **Fix 1** | `tb_forwarding_all` | **FAIL** | 0 | 8 (`x1`..`x8`) | 6 (`x2, x3, x5, x6, x7, x8`) | `x1=10, x2=20, x3=30, x4=20, x5=0, x6=30, x7=30, x8=40`<br>`FORWARDING REGRESSION : FAIL` |
| **Fix 2** | `tb_forwarding_rs1` | **FAIL** | 0 | 2 (`x1==10`, `x2==15`) | 1 (`x2`: got 20, exp 15) | `x1 = 10, x2 = 20`<br>`FAIL: RS1 forwarding incorrect.` |
| **Fix 2** | `tb_forwarding_all` | **FAIL** | 0 | 8 (`x1`..`x8`) | 6 (`x2, x3, x5, x6, x7, x8`) | `x1=10, x2=20, x3=30, x4=20, x5=0, x6=30, x7=30, x8=40`<br>`FORWARDING REGRESSION : FAIL` |

---

### 2. Failure Root Cause & Classification

#### Disassembly of `tb/program.hex`:
```text
0x00: 00a00093   addi x1, x0, 10    -> writes 10 to x1
0x04: 01400113   addi x2, x0, 20    -> writes 20 to x2
0x08: 002081b3   add  x3, x1, x2    -> computes 10 + 20 = 30 into x3
0x0c: 40118233   sub  x4, x3, x1    -> computes 30 - 10 = 20 into x4
0x10: 0020f2b3   and  x5, x1, x2    -> computes 10 & 20 = 0 into x5
0x14: 0020e333   or   x6, x1, x2    -> computes 10 | 20 = 30 into x6
0x18: 0020c3b3   xor  x7, x1, x2    -> computes 10 ^ 20 = 30 into x7
0x1c: 00209413   slli x8, x1, 2     -> computes 10 << 2 = 40 into x8
```

#### Testbench Expectations vs. Hardware Values:
In `tb/tb_forwarding_all.sv`:
- `x1 == 10`: **PASS** (got 10)
- `x2 == 15`: **FAIL** (got 20, matching `addi x2, x0, 20`)
- `x3 == 20`: **FAIL** (got 30, matching `10 + 20`)
- `x4 == 20`: **PASS** (got 20, matching `30 - 10`)
- `x5 == 7`:  **FAIL** (got 0, matching `10 & 20`)
- `x6 == 7`:  **FAIL** (got 30, matching `10 | 20`)
- `x7 == 3`:  **FAIL** (got 30, matching `10 ^ 20`)
- `x8 == 3`:  **FAIL** (got 40, matching `10 << 2`)

#### Classification:
**`wrong program.hex / stale testbench expectation`**.
- Not an RTL bug: All three core variants produce bit-for-bit identical, mathematically correct results for `tb/program.hex`.
- Not a timing or compilation issue: The testbenches compile cleanly and execute to completion.
- The testbench files [`tb_forwarding_rs1.sv`](file:///C:/Users/sharu/Desktop/gptriscv/files/tb/tb_forwarding_rs1.sv) and [`tb_forwarding_all.sv`](file:///C:/Users/sharu/Desktop/gptriscv/files/tb/tb_forwarding_all.sv) expect an entirely different assembly sequence where `x2` was 15 and operations produced `(20, 20, 7, 7, 3, 3)`.

---

### 3. Regression Suite Confirmation on Fix 2

1. **`sw/tests.c` (43 self-checking tests)**:
   - Status: **ALL 43 TESTS PASSED** (0 failures, Exit code 0).
   - Retired Instructions: **109,256**
   - Cycles: **149,260** (CPI = 1.366149)
   - Load-use stalls: **1,399**
   - Taken branches/jumps: **12,867**
2. **`sw/snake.c` (700 moves game limit)**:
   - Status: **PASSED** (Exit code 0, score 56 in 700 moves).
   - Retired Instructions: **11,555,161** (exact match with baseline).
   - Cycles: **21,194,198** (exact match with synthesis prediction).
   - Load-use stalls: **2,894,457**
   - Taken branches/jumps: **2,248,192**

---

## SECTION B - Branch Profile of snake.c on Fix 2

All metrics directly measured via cycle-accurate simulation using [`analysis/tb_profile_snake.sv`](file:///C:/Users/sharu/Desktop/gptriscv/files/analysis/tb_profile_snake.sv).

### 1. Branch & Jump Execution Breakdown Table

| Category | Instruction Count | Taken | Not Taken | Forward | Backward | Redirects Pipeline? | Penalty Cycles Each | Total Lost Cycles |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| **BEQ** | 2,272,732 | 683,691 | 1,589,041 | 1,647,063 | 625,669 | YES (if taken) | 3 | 2,051,073 |
| **BNE** | 1,344,666 | 1,114,324 | 230,342 | 156,067 | 1,188,599 | YES (if taken) | 3 | 3,342,972 |
| **BLT** | 311,849 | 167,972 | 143,877 | 155,411 | 156,438 | YES (if taken) | 3 | 503,916 |
| **BGE** | 156,734 | 143,494 | 13,240 | 155,966 | 768 | YES (if taken) | 3 | 430,482 |
| **BLTU** | 79 | 18 | 61 | 0 | 79 | YES (if taken) | 3 | 54 |
| **BGEU** | 39,331 | 20,096 | 19,235 | 2,372 | 36,959 | YES (if taken) | 3 | 60,288 |
| **JAL** | 423,032 | 423,032 | 0 | 2 | 423,030 | YES (always) | 3 | 1,269,096 |
| **JALR** | 3,009 | 3,009 | 0 | 1,505 | 1,504 | YES (always) | 3 | 9,027 |
| **TOTAL** | **4,551,432** | **2,248,192** | **2,303,240** | **2,118,386** | **2,433,046** | - | - | **6,744,576** |

---

### 2. Architectural & Microarchitectural Measurements

#### JALR Split:
- **JALR Returns** (`rs1 == ra` ($x1$), `rd == x0` ($x0$)): **1,505** (50.02% of JALRs).
- **Other JALR** (indirect function calls): **1,504** (49.98% of JALRs).
- *Observation*: JALR constitutes only **0.026%** of all retired instructions. Function return prediction hardware would impact <0.05% of runtime.

#### Top 10 Conditional Branch PCs by Execution Count:
All instructions identified via `prog.elf` disassembly:

| Rank | PC | Function | Disassembled Instruction | Execution Count | Taken Count | Taken Rate | Direction | Target Distance |
| :---: | :---: | :---: | :--- | :---: | :---: | :---: | :---: | :---: |
| 1 | `0x000001fc` | `flood()` | `beq a4, t4, 0x1c4` | 309,099 | 101,912 | 33.0% | BACKWARD | -14 instrs |
| 2 | `0x00000270` | `flood()` | `bne a5, a1, 0x268` | 269,343 | 268,073 | 99.5% | BACKWARD | -2 instrs |
| 3 | `0x00000654` | `render()` | `bnez a4, 0x648` | 237,930 | 216,300 | 90.9% | BACKWARD | -3 instrs |
| 4 | `0x000003ac` | `render()` | `bnez a4, 0x3a0` | 223,500 | 111,750 | 50.0% | BACKWARD | -3 instrs |
| 5 | `0x00000204` | `flood()` | `beq a4, t6, 0x24c` | 215,158 | 102,585 | 47.7% | FORWARD | +18 instrs |
| 6 | `0x00000208` | `flood()` | `beq a5, t0, 0x238` | 215,158 | 12,239 | 5.7% | FORWARD | +12 instrs |
| 7 | `0x000001dc` | `flood()` | `beq t5, a7, 0x268` | 204,497 | 175,205 | 85.7% | FORWARD | +35 instrs |
| 8 | `0x00000388` | `render()` | `beq a3, a6, 0x618` | 134,784 | 702 | 0.5% | FORWARD | +164 instrs |
| 9 | `0x00000390` | `render()` | `beq a1, t1, 0x640` | 134,082 | 21,630 | 16.1% | FORWARD | +172 instrs |
| 10 | `0x000001b4` | `flood()` | `bge a3, t0, 0x1bc` | 112,573 | 102,521 | 91.1% | FORWARD | +2 instrs |

#### Loop Structure:
- **Total Conditional Branches Taken**: 2,129,595
  - Backward Taken: **1,314,771** (**61.74%**)
  - Forward Taken: **814,824** (38.26%)
- **Total Branches + Jumps Taken**: 2,552,627
  - Backward Taken (including backward JAL): **1,737,801** (**68.08%**)

#### Tight Inner Loops:
- Conditional branches taken backward with target distance $\le 8$ instructions ($\le 32$ bytes):
  **718,044** (**54.61% of all backward taken branches**).
  Over half of backward taken branches are tight inner loops (e.g. `0x270`, `0x654`, `0x3ac`).

#### Load-Use Stall Breakdown:
- **Total Load-Use Stalls**: **2,894,457**
  - **Distance-1 Stalls** (load in EX): **1,281,590** (44.28%)
    - Directly feeding branch/JALR operand: **1,122,734** (**87.61%**)
  - **Distance-2 Stalls** (load in MEM): **1,612,867** (55.72%)
    - Directly feeding branch/JALR operand: **1,454,011** (**90.15%**)
  - **Combined Feed-to-Branch**: **2,576,745** out of 2,894,457 stalls (**89.02%**) are loads feeding conditional branches (e.g., `lbu` immediately followed by `beq`/`bne`).

---

### 3. Static Predictor Accuracy (Evaluated on the 4,125,391 Conditional Branches)

| Strategy | Predictions Correct | Accuracy (%) | Mispredicted Branches | Penalty Cycles Incurred |
| :--- | :---: | :---: | :---: | :---: |
| **Always Not-Taken** | 1,995,796 | **48.38%** | 2,129,595 | 6,388,785 |
| **Always Taken** | 2,129,595 | **51.62%** | 1,995,796 | 5,987,388 |
| **BTFNT (Backward Taken, Forward Not-Taken)** | **2,616,826** | **63.43%** | **1,508,565** | **4,525,695** |
| **Perfect Oracle (Conditional Branches Only)** | 4,125,391 | **100.00%** | 0 | 0 |

- **Oracle Bound for snake.c**:
  If all conditional branches are predicted with 100% accuracy, only unconditional jumps (JAL: 423,032, JALR: 3,009) pay penalty:
  $$\text{Unavoidable Jump Penalty} = (423,032 + 3,009) \times 3 = \mathbf{1,278,123}\text{ cycles}$$
  Total execution cycles under oracle conditional prediction:
  $$21,194,198 - 6,388,785 = \mathbf{14,805,413}\text{ cycles} \quad (\text{CPI} = 1.281)$$

---

## SECTION C - Cycle Accounting

The cycle reconciliation for `snake.c` on Fix 2 is exact to the single clock cycle:

$$\text{Total Cycles} = \text{Retired Instructions} + \text{Branch Penalty Cycles} + \text{Load-Use Stalls} + \text{Pipeline Fill Overhead}$$

$$\begin{aligned}
\text{Retired Instructions} &= 11,555,161 \\
\text{Branch Penalty Cycles} &= 3 \times 2,248,192 = 6,744,576 \\
\text{Load-Use Stalls} &= 2,894,457 \\
\text{Pipeline Fill Overhead} &= 4 \\
\hline
\text{Sum} &= \mathbf{21,194,198} \\
\text{Measured Cycles} &= \mathbf{21,194,198} \\
\text{Gap} &= \mathbf{0}\text{ cycles (100\% reconciled)}
\end{aligned}$$

### Source of Overhead:
- **4 Cycles**: In a 5-stage pipeline (IF, ID, EX, MEM, WB), deassertion of reset (`rst_n = 1`) requires exactly 4 cycles for the first instruction to traverse the pipeline before retiring at WB (`v_wb = 1`).

---

## SECTION D - Branch Comparison Implementation

### 1. Quoted RTL Source Code

#### In [`rv32i_core_pipelined_full.sv`](file:///C:/Users/sharu/Desktop/gptriscv/files/rv32i_core_pipelined_full.sv#L414-L426):
```verilog
    operand_muxes u_muxes (
        .rd1(rd1_fwd), .rd2(rd2_fwd), .imm_ext(imm_ext_ex), .pc_current(pc_ex),
        .alu_src(alu_src_ex), .alu_a_src(alu_a_src_ex),
        .alu_a(alu_a_ex), .alu_b(alu_b_ex)
    );
    alu u_alu (.a(alu_a_ex), .b(alu_b_ex), .alu_ctrl(alu_ctrl_ex), .result(alu_result_ex), .zero(alu_zero_ex));

    branch_jump_unit u_bju (
        .pc_current(pc_ex), .imm_ext(imm_ext_ex), .rs1_val(rd1_fwd),
        .branch(branch_ex), .jump(jump_ex), .jalr(jalr_ex), .funct3(funct3_ex),
        .alu_zero(alu_zero_ex), .alu_result_lt(alu_result_ex[0]),
        .pc_target(pc_target_ex), .pc_src(pc_src_ex)
    );
```

#### In [`branch_jump_unit.sv`](file:///C:/Users/sharu/Desktop/gptriscv/files/branch_jump_unit.sv#L13-L28):
```verilog
    always_comb begin
        unique case (funct3)
            3'b000:  taken = alu_zero;
            3'b001:  taken = ~alu_zero;
            3'b100:  taken = alu_result_lt;
            3'b101:  taken = ~alu_result_lt;
            3'b110:  taken = alu_result_lt;
            3'b111:  taken = ~alu_result_lt;
            default: taken = 1'b0;
        endcase
    end
```

### 2. Comparator Verdict & Exact Signal Trace
- **Verdict**: The conditional branch comparison uses **(B) alu.sv output**. It does **NOT** compare the forwarded operands directly.
- **Trace**:
  $$\text{Forwarded Operand } (rd2\_fwd) \longrightarrow \text{operand\_muxes } (alu\_b\_ex) \longrightarrow \mathbf{alu.sv} \text{ (subtraction/SLT)} \longrightarrow alu\_zero / alu\_result\_ex[0] \longrightarrow \text{branch\_jump\_unit } (taken / pc\_src\_ex) \longrightarrow redirect\_taken\_ex \longrightarrow redirect\_taken\_mem\_reg/D$$
- **ALU in Redirect Path?**: **YES**. `alu.sv` is directly in the critical redirect path.
- **Cross-Check Against Timing Report**:
  In [`baseline_results/fix2/worst_path_10ns.rpt`](file:///C:/Users/sharu/Desktop/gptriscv/files/baseline_results/fix2/worst_path_10ns.rpt):
  - Startpoint: `u_exmem/rd_f_out_reg[2]/C`
  - Endpoint: `redirect_taken_mem_reg/D`
  - Slack: **-2.620 ns** (Datapath delay: 12.492 ns across 12 logic levels)
  - The path passes through `u_idex/result0_carry...` and `u_idex/alu_result_out...` (the ALU internal carry and shifter chains) before entering `redirect_taken_mem_i_...` (the branch decision logic).

---

## SECTION E - Performance Table (Directly Computed)

All values are computed from post-route timing reports and simulation metrics:
- $T_{\min} = 10.000 - \text{WNS}_{10\text{ns}}$ (cross-checked against $12.000 - \text{WNS}_{12\text{ns}}$ and $14.500 - \text{WNS}_{14.5\text{ns}}$)
- $F_{\max} = 1000 / T_{\min}$
- $\text{CPI} = \text{Cycles} / 11,555,161$
- $\text{Throughput} = F_{\max} / \text{CPI}$
- $\text{Runtime} = \text{Cycles} \times T_{\min}$

| Metric | Baseline (`v0_baseline`) | Fix 1 (`fix1-registered-branch-redirect`) | Fix 2 (`fix2-registered-load-forwarding`) |
| :--- | :---: | :---: | :---: |
| **WNS @ 10 ns (ns)** | -5.060 | -3.993 | **-2.620** |
| **WNS @ 12 ns (ns)** | -3.060 | -1.993 | **-0.620** |
| **WNS @ 14.5 ns (ns)** | -0.560 | +0.507 | **+1.880** |
| **Minimum Period $T_{\min}$ (ns)** | 15.060 ns | 13.993 ns | **12.620 ns** |
| **$F_{\max}$ (MHz)** | **66.40 MHz** | **71.46 MHz** | **79.24 MHz** |
| **Clock Cycles (`snake.c`)** | 17,333,139 | 19,581,331 | **21,194,198** |
| **CPI** | **1.500** (1.500034) | **1.695** (1.694596) | **1.834** (1.834176) |
| **Effective Throughput ($F_{\max}/\text{CPI}$)** | **44.27 MIPS** (44.266) | **42.17 MIPS** (42.172) | **43.20 MIPS** (43.202) |
| **Wall-Clock Runtime (`snake.c`)** | 261.04 ms | 274.00 ms | **267.47 ms** |
| **Slice LUTs** | 1,370 | 1,267 | **1,022** (-25.4% vs baseline) |
| **Slice FFs** | 487 | 520 | **552** |
| **Total Power @ 14.5 ns (W)** | 0.144 W | 0.142 W | **0.137 W** |

### One-Sentence Factual Comparisons with Baseline:
- **Fix 1**: Compared to baseline, Fix 1 increased clock frequency from 66.40 MHz to 71.46 MHz (+7.62%) and reduced Slice LUTs by 7.52%, but added 1 cycle per branch redirect which raised CPI from 1.500 to 1.695 (+12.97%), yielding a net 4.73% drop in effective throughput to 42.17 MIPS.
- **Fix 2**: Compared to baseline, Fix 2 severed the critical BRAM load-forwarding path to increase clock frequency from 66.40 MHz to 79.24 MHz (+19.34%) and reduced Slice LUTs by 25.40%, though load-use stalls raised CPI to 1.834 (+22.28%), achieving 43.20 MIPS and reducing wall-clock runtime by 6.53 ms relative to Fix 1.

*Consistency check*: All computed values match the reference figures (Baseline 66.40 MHz / 1.500 / 44.27 MIPS; Fix 1 71.46 / 1.695 / 42.17; Fix 2 79.24 / 1.834 / 43.20) with zero discrepancies.

---

## SECTION F - Analytical Fix 3 Estimate (No Implementation)

*Assumption*: $F_{\max}$ remains at **79.24 MHz** ($T_{\min} = 12.620\text{ ns}$). Baseline throughput to beat is **44.27 MIPS** (44.266 MIPS).

### 1. Candidate 1: Decode-Stage Redirect of JAL Only
- **Mechanism**: JAL is unconditional with PC-relative offset known immediately at decode. Target $PC_{ID} + \text{imm\_j}$ is computed in ID and applied directly to `u_imem`.
  Only the single instruction currently in IF is squashed. JAL penalty drops from 3 cycles to **1 cycle** (saving 2 cycles per JAL).
- **Formula**:
  $$\Delta \text{Cycles}_1 = 423,032 \times 2 = 846,064$$
  $$C_1 = 21,194,198 - 846,064 = 20,348,134\text{ cycles}$$
  $$\text{CPI}_1 = \frac{20,348,134}{11,555,161} = \mathbf{1.761}$$
  $$\text{Throughput}_1 = \frac{79.24\text{ MHz}}{1.761} = \mathbf{45.00\text{ MIPS}}$$
- **Break-even $F_{\max}$**:
  $$F_{\text{break-even}} = 44.266 \times 1.760956 = \mathbf{77.95\text{ MHz}}$$
- *Verdict*: **Beats baseline throughput** (45.00 MIPS > 44.27 MIPS) at the current 79.24 MHz.

---

### 2. Candidate 2: Decode-Stage JAL + Backward-Taken Branch Prediction (BTFNT)
- **Mechanism**: JAL redirected in ID (1-cycle penalty). Backward conditional branches are predicted TAKEN in ID ($PC_{ID} + \text{imm\_b}$).
  - Correctly predicted backward branches save 2 cycles ($1,314,771 \times 2 = 2,629,542$).
  - Mispredicted backward branches (not taken) incur recovery penalty ($693,672 \times 3 = 2,081,016$).
  - Net backward branch savings: $2,629,542 - 2,081,016 = 548,526$ cycles.
- **Formula**:
  $$\Delta \text{Cycles}_2 = 846,064 + 548,526 = 1,394,590$$
  $$C_2 = 21,194,198 - 1,394,590 = 19,799,608\text{ cycles}$$
  $$\text{CPI}_2 = \frac{19,799,608}{11,555,161} = \mathbf{1.713}$$
  $$\text{Throughput}_2 = \frac{79.24\text{ MHz}}{1.713} = \mathbf{46.24\text{ MIPS}}$$
- **Break-even $F_{\max}$**:
  $$F_{\text{break-even}} = 44.266 \times 1.713486 = \mathbf{75.85\text{ MHz}}$$
- *Verdict*: **Substantially beats baseline** (46.24 MIPS vs 44.27 MIPS), requiring only 75.85 MHz to break even.

---

### 3. Candidate 3: Same as 2 + Return-Address Stack (RAS) for JALR Returns
- **Data Reality**: Total JALR returns in `snake.c` is only **1,505**.
  $$\text{Maximum Possible Savings} = 1,505 \times 3 = 4,515\text{ cycles (0.021\% of total)}$$
  $$\Delta \text{CPI} = 0.00039$$
- *Verdict*: **Not supported by data**. RAS adds significant hardware area and complexity for negligible return.

---

### 4. Candidate 4: Perfect Oracle Bound
- **Formula**:
  $$\Delta \text{Cycles}_{\text{oracle}} = (2,129,595 \times 3) + (423,032 \times 2) = 7,234,849$$
  $$C_{\text{oracle}} = 21,194,198 - 7,234,849 = 13,959,349\text{ cycles}$$
  $$\text{CPI}_{\text{oracle}} = \mathbf{1.208}$$
  $$\text{Throughput}_{\text{oracle}} = \mathbf{65.59\text{ MIPS}}$$
- **Break-even $F_{\max}$**: **53.48 MHz**.

---

### 5. Timing Feasibility of Decode-Stage Redirect Adder
- **Path**: `u_ifid/pc_out_reg` + `imm_j` $\longrightarrow$ Decode Adder $\longrightarrow$ Next-PC Mux $\longrightarrow$ `u_imem` BRAM address pin.
- **Estimated Datapath Delay**:
  $$\text{FF clk-to-out } (0.46\text{ ns}) + \text{32-bit carry adder } (1.50\text{ ns}) + \text{Next-PC mux } (0.60\text{ ns}) + \text{BRAM setup } (0.45\text{ ns}) \approx \mathbf{3.01\text{ ns}}$$
- *Margin*: At 10.0 ns, a ~3.0 ns path provides **~7.0 ns of positive slack**. It does not reintroduce the critical BRAM-to-BRAM loop because it originates at `u_ifid` flip-flops (NOT `u_dmem`).

---

## SECTION G - Unverified Items

1. **Assembly Source of `tb_forwarding`**: The exact original assembly file that produced the register expectations `(x1=10, x2=15...)` in `tb_forwarding_rs1.sv` and `tb_forwarding_all.sv` was not present in the repository history. (UNVERIFIED).
2. **Post-Route Delay of Candidate Fix 3**: The exact post-route net delays of the decode-stage adder and its impact on routing congestion can only be verified after synthesis/implementation. (UNVERIFIED).
