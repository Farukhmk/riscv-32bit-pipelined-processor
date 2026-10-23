# Profile Branches v2: Reconciled Branch & Jump Profile for Fix 2

This report documents the exact architectural reconciliation of the branch profile for `snake.c` on the **Fix 2** core (`fix2-registered-load-forwarding`), addressing and resolving the discrepancy in earlier instrumentation.

---

## 1. Discrepancy Root Cause Analysis

In the original profiling (`analysis/tb_profile_snake.sv`), branch events were evaluated combinational-style in the EX stage (`if (v_ex)`).
In **Fix 2**, the branch redirect is registered in the MEM stage (`redirect_taken_mem`). When a branch $B$ evaluates taken in EX at Cycle $T$, the following pipeline dynamics occur:
1. At Cycle $T+1$, branch $B$ enters the MEM stage and asserts `redirect_taken_mem = 1`.
2. Simultaneously at Cycle $T+1$, the sequential instruction fetched along the fall-through path ($B+1$) enters the EX stage with `v_ex = 1`.
3. At the end of Cycle $T+1$, `ex_mem_bubble = redirect_taken_mem` asserts, squashing instruction $B+1$ from ever entering MEM or retiring in WB.
4. However, because `tb_profile_snake.sv` inspected `v_ex` in the EX stage at Cycle $T+1$, instruction $B+1$ was erroneously sampled! If $B+1$ was a branch or jump (frequent in compiler branch sequences, epilogues, and jump tables), it was counted as a phantom branch/jump event.

### The Fix:
In `analysis/tb_profile_snake_v2.sv`, instruction profiling is attached strictly to **architectural retirement at the WB stage** (`v_wb == 1`), carrying forward the resolved branch metadata through the pipeline registers. Any squashed wrong-path instruction (cleared by `ex_mem_bubble` or `id_ex_bubble`) never asserts `v_wb`, guaranteeing that:
1. Every retired instruction is counted exactly once.
2. Every taken redirect committed by a retired instruction matches the hardware flush counter identically.

---

## 2. Reconciled Branch & Jump Profile Table

Execution on `snake.c` (700 moves limit, score 56, 11,555,161 retired instructions, 21,194,198 cycles):

| Category | Instruction Count | Taken | Not Taken | Forward | Backward | Redirects Pipeline? | Penalty Cycles Each | Total Lost Cycles |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| **BEQ** | 2,076,461 | 676,184 | 1,400,277 | 1,491,052 | 585,409 | YES (if taken) | 3 | 2,028,552 |
| **BNE** | 1,074,823 | 845,353 | 229,470 | 156,067 | 918,756 | YES (if taken) | 3 | 2,536,059 |
| **BLT** | 311,343 | 167,468 | 143,875 | 155,411 | 155,932 | YES (if taken) | 3 | 502,404 |
| **BGE** | 156,014 | 142,825 | 13,189 | 155,292 | 722 | YES (if taken) | 3 | 428,475 |
| **BLTU** | 79 | 18 | 61 | 0 | 79 | YES (if taken) | 3 | 54 |
| **BGEU** | 39,331 | 20,096 | 19,235 | 2,372 | 36,959 | YES (if taken) | 3 | 60,288 |
| **JAL** | 393,240 | 393,240 | 0 | 1 | 393,239 | YES (always) | 3 | 1,179,720 |
| **JALR** | 3,008 | 3,008 | 0 | 1,504 | 1,504 | YES (always) | 3 | 9,024 |
| **TOTAL** | **4,054,299** | **2,248,192** | **1,806,107** | **1,961,699** | **2,092,600** | - | - | **6,744,576** |

---

## 3. Hardware Counter Exact Reconciliation

All metrics reconcile with **zero discrepancy**:

| Metric | Hardware Core Counter | Profile Monitor Sum | Discrepancy |
| :--- | :---: | :---: | :---: |
| **Taken Branches & Jumps** | 2,248,192 | 2,248,192 | **0** |
| **Branch Flush Penalty Cycles** | 6,744,576 | 6,744,576 | **0** |
| **Retired Instructions** | 11,555,161 | 11,555,161 | **0** |
| **Load-Use Stall Cycles** | 2,894,457 | 2,894,457 | **0** |
| **Total Cycles Elapsed** | 21,194,198 | 21,194,198 | **0** |

### Complete Cycle Accounting:
$$\text{Total Cycles} = \text{Retired Instructions} + \text{Branch Penalty Cycles} + \text{Load-Use Stall Cycles} + \text{Pipeline Overhead}$$
$$21,194,198 = 11,555,161 + 6,744,576 + 2,894,457 + 4$$
- Baseline CPI = 1.000000 (ideal single-cycle retirement)
- Branch overhead per instruction = $\frac{6,744,576}{11,555,161} = 0.583685$ cycles/inst
- Load-use stall overhead per instruction = $\frac{2,894,457}{11,555,161} = 0.250490$ cycles/inst
- Pipeline fill / exit drain overhead = 4 cycles
- **Effective CPI** = **1.834176** ($21,194,198 / 11,555,161$)

---

## 4. Empirical Cycle Measurement of JAL in Fix 2

From cycle-accurate simulation trace of `tb_profile_snake_v2.sv`:
```text
[EMPIRICAL JAL MEASUREMENT]
Cycle 14: JAL instruction at PC 0x00000024 retires in WB
Cycle 18: Target instruction at PC 0x00000018 retires in WB
  -> Delta = 4 cycles from JAL retire to target retire
  -> Pipeline bubbles observed in WB: 3 cycles
  -> Total penalty lost cycles = 3
```

### Detailed Pipeline Timeline for JAL:
- **Cycle $T$**: JAL is in IF (address presented to BRAM).
- **Cycle $T+1$**: JAL is in ID (instruction decoded).
- **Cycle $T+2$**: JAL is in EX (computes PC target $P + imm$, `redirect_taken_ex = 1`).
- **Cycle $T+3$**: JAL is in MEM (`redirect_taken_mem = 1` updates PC to target $T_0$, flushes IF/ID and ID/EX).
- **Cycle $T+4$**: JAL is in WB (**RETIRES**). Meanwhile target $T_0$ is fetched in IF.
- **Cycle $T+5$**: Bubble in WB (target in ID).
- **Cycle $T+6$**: Bubble in WB (target in EX).
- **Cycle $T+7$**: Bubble in WB (target in MEM).
- **Cycle $T+8$**: Target $T_0$ in WB (**RETIRES**).

**Result**: A JAL costs **4 cycles total** (1 normal retirement cycle + **3 penalty cycles lost**).

---

## 5. Architectural Characteristics & Static Branch Predictors

### Loop Structure & JALR Split:
- **JALR Total**: 3,008
  - Return (`rs1 == ra` ($x1$), `rd == x0`): **1,504** (50.0%)
  - Other (indirect jump/table): **1,504** (50.0%)
- **Conditional Branches Taken**: 1,851,944
  - Backward Taken: **1,045,250** (**56.44%**)
  - Forward Taken: **806,694** (43.56%)
- **Tight Inner Loops**:
  - Backward taken branches with distance $\le 8$ instructions ($\le 32$ bytes): **471,697** (**45.13% of all backward taken branches**).

### Static Predictor Accuracy (on 3,658,051 Conditional Branches):
1. **Always Not Taken**:
   - Correct: 1,806,107
   - Accuracy: **49.37%**
2. **Always Taken**:
   - Correct: 1,851,944
   - Accuracy: **50.63%**
3. **BTFNT (Backward Taken, Forward Not Taken)**:
   - Correct: 2,198,750
   - Accuracy: **60.11%**
4. **Perfect Oracle Bound**:
   - If conditional branch mispredictions paid the 3-cycle penalty while correctly predicted branches paid 0 cycles, lost cycles on conditional branches would drop from 5,555,832 to:
   $$(3,658,051 - 2,198,750) \times 3 = 4,377,903 \text{ cycles (under BTFNT)}$$
   - Oracle bound (0 conditional branch penalty, only unavoidable JAL/JALR):
   $$(393,240 + 3,008) \times 3 = 1,188,744 \text{ cycles}$$

---

## 6. Top 15 Conditional Branch PCs

| Rank | PC | Function | Disassembly | Exec Count | Taken Count | Taken Rate | Direction |
| :---: | :---: | :---: | :--- | :---: | :---: | :---: | :---: |
| 1 | `0x000001fc` | `flood()` | `beq a4, t4, 0x1c4` | 309,099 | 101,912 | 33.0% | BACKWARD |
| 2 | `0x00000654` | `render()` | `bnez a4, 0x648` | 237,930 | 216,300 | 90.9% | BACKWARD |
| 3 | `0x000003ac` | `render()` | `bnez a4, 0x3a0` | 223,500 | 111,750 | 50.0% | BACKWARD |
| 4 | `0x00000204` | `flood()` | `beq a4, t6, 0x24c` | 215,158 | 102,585 | 47.7% | FORWARD |
| 5 | `0x000001dc` | `flood()` | `beq t5, a7, 0x268` | 204,497 | 175,205 | 85.7% | FORWARD |
| 6 | `0x00000388` | `render()` | `beq a3, a6, 0x618` | 134,784 | 702 | 0.5% | FORWARD |
| 7 | `0x00000390` | `render()` | `beq a1, t1, 0x640` | 134,082 | 21,630 | 16.1% | FORWARD |
| 8 | `0x000001b4` | `flood()` | `bge a3, t0, 0x1bc` | 112,573 | 102,521 | 91.1% | FORWARD |
| 9 | `0x000001c0` | `flood()` | `bge t3, t0, 0x1d4` | 112,573 | 101,912 | 90.5% | FORWARD |
| 10 | `0x000001c8` | `flood()` | `bne t2, s6, 0x1d4` | 112,573 | 9,988 | 8.9% | FORWARD |
| 11 | `0x00000250` | `flood()` | `bge a4, t4, 0x240` | 112,573 | 7,971 | 7.1% | BACKWARD |
| 12 | `0x00000208` | `flood()` | `beq a5, t0, 0x238` | 112,573 | 6,441 | 5.7% | FORWARD |
| 13 | `0x0000039c` | `render()` | `bne s3, a5, 0x3ac` | 112,452 | 702 | 0.6% | FORWARD |
| 14 | `0x00000238` | `flood()` | `bne s0, s7, 0x228` | 112,302 | 111,560 | 99.3% | BACKWARD |
| 15 | `0x000003b8` | `render()` | `bne a2, s2, 0x37c` | 111,750 | 105,214 | 94.2% | BACKWARD |

---
