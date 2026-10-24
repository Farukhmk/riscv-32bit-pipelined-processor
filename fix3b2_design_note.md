# Fix 3B' Design Note: Removing the EX Dependency from ID-Stage JAL Redirect

## 1. Overview & Objective

In **Fix 3B**, JAL target resolution was moved to the Decode (ID) stage. However, the ID-stage redirect signal was gated by the Execution (EX) stage branch outcome:
```systemverilog
// Fix 3B:
assign jal_taken_id = is_jal_id && !hazard_stall && !redirect_taken_mem && !redirect_taken_ex;
```
As diagnosed in `fix3b_diagnosis.md`, the inclusion of `!redirect_taken_ex` created an unbuffered combinational path spanning two stages:
$$\text{EX branch comparator carry chain} \rightarrow \text{redirect\_taken\_ex} \rightarrow \text{jal\_taken\_id (ID)} \rightarrow \text{pc\_src\_mux} \rightarrow \text{pc\_next} \rightarrow \text{imem address}$$
This critical path caused the maximum operating frequency to drop from **125.00 MHz** (Fix 3A, 8.0 ns target met) down to **105.26 MHz** (Fix 3B, failing 9.0 ns with WNS = -0.198 ns).

**Fix 3B'** removes the `!redirect_taken_ex` term from `jal_taken_id`:
```systemverilog
// Fix 3B':
assign jal_taken_id = is_jal_id && !hazard_stall && !redirect_taken_mem;
```
No other RTL changes are made.

---

## 2. Functional Safety Justification

In this processor pipeline, all branch and JALR redirects are registered at the boundary of EX/MEM. The redirect signal `redirect_taken_mem` acts in the Memory (MEM) stage.

When `redirect_taken_mem` is asserted:
1. **PC Priority**: In the PC multiplexer, `redirect_taken_mem` has highest priority:
   $$\text{pc\_src\_mux} = \text{redirect\_taken\_mem} \;?\; 2\text{'b01} : (\text{jal\_taken\_id} \;?\; 2\text{'b10} : 2\text{'b00})$$
   Thus, `pc_next` unconditionally selects `redirect_target_mem`.
2. **Pipeline Flushes**:
   - `if_id_flush = redirect_taken_mem || jal_taken_id;` $\rightarrow$ Clears IF/ID to a NOP.
   - `id_ex_bubble = hazard_stall || redirect_taken_mem;` $\rightarrow$ Injects bubble into ID/EX.
   - `ex_mem_bubble = redirect_taken_mem;` $\rightarrow$ Injects bubble into EX/MEM, clearing `reg_we_mem <= 0` and `rd_mem <= 0`.

### Why Removing `!redirect_taken_ex` is Completely Safe
When a taken branch (or JALR) is in the EX stage, an immediately following instruction in the ID stage is in its shadow.
If that shadow instruction is a JAL:
- **During the branch's EX cycle (Cycle $T$)**: `jal_taken_id` evaluates to 1 speculatively. `pc_next` takes `jal_target_id`, and `if_id_flush` clears the instruction in IF. JAL enters the ID/EX register.
- **During the branch's MEM cycle (Cycle $T+1$)**: The branch reaches MEM, asserting `redirect_taken_mem = 1`.
  - `redirect_taken_mem` overrides the PC to the true branch target `redirect_target_mem`.
  - `ex_mem_bubble = 1` clears the EX/MEM register. The shadow JAL in EX is squashed: its `reg_we` and `rd` are cleared to 0. **The shadow JAL's link register write never enters MEM or WB, so the architectural register file is never corrupted.**
  - `if_id_flush = 1` flushes whatever was fetched at JAL's speculative target.
- **Cycle $T+2$**: The correct branch target instruction arrives at the IF stage. The pipeline resumes with zero architectural side effects.

The speculative JAL redirect only persists for a single transient cycle in the PC register and is discarded before committing. It is functionally identical to standard speculative execution.

---

## 3. Cycle-by-Cycle Pipeline Traces

### Case 1: JAL Immediately Behind a Taken Conditional Branch

Program:
```assembly
0x100: BEQ x1, x2, target_B   # Taken branch (target_B = 0x200)
0x104: JAL x3, target_J       # Shadow JAL (target_J = 0x300, link rd = x3)
0x108: Instr_108
...
0x200: Target_B_instr         # Correct branch target
0x300: Target_J_instr         # Wrong speculative target
```

| Cycle | IF (Fetch) | ID (Decode) | EX (Execute) | MEM (Memory) | WB (Writeback) | Key Signals & Events |
|---|---|---|---|---|---|---|
| **C1** | BEQ (0x100) | - | - | - | - | `pc_next` = 0x104 |
| **C2** | JAL (0x104) | BEQ (0x100) | - | - | - | `pc_next` = 0x108 |
| **C3** | Instr_108 | JAL (0x104) | BEQ (0x100) | - | - | **BEQ evaluated taken** in EX (`redirect_taken_ex=1`, target=0x200). JAL in ID speculatively asserts `jal_taken_id=1`. `pc_next`=0x300. `if_id_flush`=1. |
| **C4** | Target_J (0x300) | NOP (flushed) | JAL (0x104) | BEQ (0x100) | - | **BEQ in MEM**: `redirect_taken_mem=1` (target=0x200). `pc_next`=0x200 overrides 0x300. `ex_mem_bubble=1` **squashes JAL in EX**. `if_id_flush=1` **flushes Target_J**. |
| **C5** | Target_B (0x200) | NOP (flushed) | NOP (bubble) | NOP (squashed JAL) | BEQ (0x100) | BEQ retires. Squashed JAL in MEM has `reg_we_mem=0`, `rd_mem=0`. Target_B fetched. |
| **C6** | Target_B+4 | Target_B (0x200)| NOP | NOP | NOP | Target_B in ID. Register `x3` is completely untouched. |

**Result**: Correct branch target executed. Shadow JAL produces no architectural change to `x3` or memory.

---

### Case 2: JAL Immediately Behind a Taken JALR

Program:
```assembly
0x100: JALR x1, 0(x5)         # Taken JALR (target_R = 0x240, link rd = x1)
0x104: JAL x2, target_J       # Shadow JAL (target_J = 0x300, link rd = x2)
...
0x240: Target_R_instr         # Correct JALR target
0x300: Target_J_instr         # Wrong speculative target
```

| Cycle | IF (Fetch) | ID (Decode) | EX (Execute) | MEM (Memory) | WB (Writeback) | Key Signals & Events |
|---|---|---|---|---|---|---|
| **C1** | JALR (0x100) | - | - | - | - | `pc_next` = 0x104 |
| **C2** | JAL (0x104) | JALR (0x100) | - | - | - | `pc_next` = 0x108 |
| **C3** | Instr_108 | JAL (0x104) | JALR (0x100) | - | - | **JALR evaluated in EX**: ALU calculates target 0x240 (`redirect_taken_ex=1`). JAL in ID speculatively asserts `jal_taken_id=1`. `pc_next`=0x300. `if_id_flush`=1. |
| **C4** | Target_J (0x300) | NOP (flushed) | JAL (0x104) | JALR (0x100) | - | **JALR in MEM**: `redirect_taken_mem=1` (target=0x240). `pc_next`=0x240 overrides 0x300. `ex_mem_bubble=1` **squashes JAL in EX**. `if_id_flush=1` **flushes Target_J**. |
| **C5** | Target_R (0x240) | NOP (flushed) | NOP (bubble) | NOP (squashed JAL) | JALR (0x100) | JALR retires, writes `x1 = 0x104`. Squashed JAL has `reg_we_mem=0`, `rd_mem=0`. Target_R fetched. |
| **C6** | Target_R+4 | Target_R (0x240)| NOP | NOP | NOP | Target_R in ID. Register `x2` is completely untouched. |

**Result**: Correct JALR target executed. JAL link register `x2` is untouched.

---

### Case 3: JAL Right After a Load-Use Stall

Program:
```assembly
0x100: LW x1, 0(x2)           # Load into x1
0x104: JAL x3, target_J       # JAL immediately follows LW (target_J = 0x300)
...
0x300: Target_J_instr
```
*(Note: A JAL instruction does not use `rs1` or `rs2`. However, if the immediate field bits `instr[19:15]` happen to match `rd_ex` or `rd_mem`, or if JAL follows an instruction that stalls):*

| Cycle | IF (Fetch) | ID (Decode) | EX (Execute) | MEM (Memory) | WB (Writeback) | Key Signals & Events |
|---|---|---|---|---|---|---|
| **C1** | LW (0x100) | - | - | - | - | `pc_next` = 0x104 |
| **C2** | JAL (0x104) | LW (0x100) | - | - | - | `pc_next` = 0x108 |
| **C3** | Instr_108 | JAL (0x104) | LW (0x100) | - | - | If `hazard_stall=1` (due to bitfield match): `jal_taken_id=0` (gated by `!hazard_stall`). IF/ID holds JAL. `id_ex_bubble=1`. `pc_en=0`. |
| **C4** | Instr_108 (held)| JAL (0x104) (held)| NOP (bubble)| LW (0x100) | - | If distance-2 load stall: `hazard_stall=1`, JAL remains held in ID, `jal_taken_id=0`. |
| **C5** | Instr_108 (held)| JAL (0x104) | NOP | NOP | LW (0x100) | Stall clears: `hazard_stall=0`. `jal_taken_id=1`. `pc_next`=0x300. `if_id_flush`=1. |
| **C6** | Target_J (0x300)| NOP (flushed) | JAL (0x104) | NOP | NOP | JAL enters EX (`pc_ex=0x104, rd=x3`). |
| **C7** | Target_J+4 | Target_J (0x300)| NOP | JAL (0x104) | NOP | JAL in MEM. |
| **C8** | ... | Target_J+4 | Target_J | NOP | JAL (0x104) | JAL retires, writes `x3 = 0x108`. |

**Result**: While stalled, `!hazard_stall` prevents `jal_taken_id` from asserting. JAL redirects exactly once when the stall resolves.

---

### Case 4: Back-to-Back JALs

Program:
```assembly
0x100: JAL x1, 0x200          # JAL_A (target = 0x200, link rd = x1)
0x104: JAL x2, 0x300          # Sequential fetch on wrong path (squashed)
...
0x200: JAL x3, 0x400          # JAL_B at target of JAL_A (target = 0x400, link rd = x3)
...
0x400: Target_B_instr         # Target of JAL_B
```

| Cycle | IF (Fetch) | ID (Decode) | EX (Execute) | MEM (Memory) | WB (Writeback) | Key Signals & Events |
|---|---|---|---|---|---|---|
| **C1** | JAL_A (0x100) | - | - | - | - | `pc_next` = 0x104 |
| **C2** | JAL_wrong (0x104)| JAL_A (0x100)| - | - | - | JAL_A in ID: `jal_taken_id=1`, `pc_next`=0x200. `if_id_flush`=1. |
| **C3** | JAL_B (0x200) | NOP (flushed)| JAL_A (0x100)| - | - | JAL_wrong squashed. JAL_B fetched. JAL_A in EX (`rd=x1`). |
| **C4** | Target_B_wrong (0x204)| JAL_B (0x200)| NOP | JAL_A (0x100)| - | JAL_B in ID: `jal_taken_id=1`, `pc_next`=0x400. `if_id_flush`=1. |
| **C5** | Target_B (0x400) | NOP (flushed)| JAL_B (0x200)| NOP | JAL_A (0x100)| JAL_A retires, writes `x1 = 0x104`. Target_B fetched. |
| **C6** | Target_B+4 | Target_B (0x400)| NOP | JAL_B (0x200)| NOP | JAL_B in MEM. |
| **C7** | ... | Target_B+4 | Target_B | NOP | JAL_B (0x200)| JAL_B retires, writes `x3 = 0x204`. |

**Result**: Each JAL executes cleanly with exactly 1 bubble cycle (2 cycles total per JAL). Target resolution and link register writes are completely correct.

---

### Case 5: JAL Behind Taken Branch with rd=x0 and rd!=x0

Program:
```assembly
0x100: BEQ x0, x0, target_B   # Always taken (target_B = 0x200)
0x104: JAL x1, target_J       # rd = x1 != x0 (or rd = x0)
...
0x200: Target_B_instr
```

| Cycle | Pipeline State | Control Actions | Architectural State |
|---|---|---|---|
| **C3** | BEQ in EX, JAL in ID | BEQ evaluates taken (`redirect_taken_ex=1`). JAL in ID speculatively asserts `jal_taken_id=1`. | PC updated to `target_J`. JAL link calculation (`0x108`) prepared for `rd_ex = x1` (or `x0`). |
| **C4** | BEQ in MEM, JAL in EX | `redirect_taken_mem=1`. Highest priority PC override: `pc_next = 0x200`. `ex_mem_bubble = 1` asserted. | **EX/MEM register is synchronously cleared**: `reg_we_mem <= 0`, `rd_mem <= 0`. JAL link write is completely erased. |
| **C5** | BEQ in WB, Bubble in MEM | BEQ retires. EX/MEM bubble advances to MEM/WB: `reg_we_wb <= 0`, `rd_wb <= 0`. | **No write to x1 occurs** in WB. `x1` remains pristine. |

Whether `rd` is `x0` or `x1` (or any non-zero register), the link write is intercepted and zeroed in EX/MEM before reaching WB. The wrong-path link write never touches the register file.

---

## 4. Summary of Functional Invariants

1. **Top Priority of Registered MEM Redirect**: `redirect_taken_mem` overrides any ID-stage redirect in the PC multiplexer.
2. **Three-Stage Flushing on Branch**: A taken branch in MEM flushes IF/ID (`if_id_flush`), ID/EX (`id_ex_bubble`), and EX/MEM (`ex_mem_bubble`), destroying any instructions fetched or decoded in its shadow.
3. **Transient Speculation**: The ID-stage JAL redirect only influences the PC for 1 cycle. If the preceding instruction was a taken branch/JALR, the speculative fetch is annulled before execution or commit.
4. **Timing Path Relief**: Cutting `!redirect_taken_ex` breaks the long combinational path from EX comparator carry chain to `imem` address, restoring high-frequency timing closure.
