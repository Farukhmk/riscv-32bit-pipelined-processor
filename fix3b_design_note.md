# Fix 3B Design Note: Decode-Stage JAL Resolution (`fix3b-decode-jal`)

## 1. Executive Summary & Architectural Motivation

In Fix 2 (`fix2-registered-load-forwarding`) and Fix 3A (`fix3a-branch-comparator`), all control transfers—conditional branches (BEQ, BNE, BLT, BGE, BLTU, BGEU), unconditional direct jumps (JAL), and indirect jumps (JALR)—were resolved in the Execute (EX) stage, and their redirect was registered at the EX/MEM boundary (`redirect_taken_mem` and `redirect_target_mem`).

While registering branch redirection at EX/MEM successfully eliminated the long combinational critical path from the ALU to PC/BRAM, it imposed a fixed **3-cycle branch penalty** on every taken redirect:
* **Cycle $T$**: Instruction in EX stage evaluates target address and branch condition.
* **Cycle $T+1$**: Redirect registered in MEM stage; updates PC to target, asserts flushes.
* **Cycle $T+2$**: Target instruction fetched from instruction BRAM into IF/ID.
* **Cycle $T+3$**: Target instruction decoded in ID stage.
* **Total penalty**: 3 wrong-path instructions squashed (3 lost bubble cycles).

In the reference workload (`snake.c`), JAL executes **393,240 times** (100% taken). At 3 lost cycles each, JAL alone accounts for:
$$393,240 \times 3 = 1,179,720 \text{ lost penalty cycles}$$

### The Key Observation:
Unlike conditional branches (which require comparing two forwarded register operands) and JALR (which requires adding register operand `rs1` to an immediate), **JAL has zero register data dependencies**:
$$\text{Target}_{\text{JAL}} = \text{PC}_{\text{ID}} + \text{imm\_j}$$
Both $\text{PC}_{\text{ID}}$ (from `if_id_reg.pc_out`) and $\text{imm\_j}$ (from `instr_id[31:12]`) are **fully available in the Instruction Decode (ID) stage**.

By resolving JAL in ID:
1. Target PC is computed in ID and presented to `pc_reg` at the end of the ID cycle.
2. Only **one wrong-path instruction** (the sequential instruction fetched into IF while JAL was in ID) is squashed.
3. JAL penalty drops from **3 cycles to 1 cycle**, saving **2 cycles per JAL**.
4. Expected cycle savings on `snake.c`:
   $$\Delta \text{Cycles} = 393,240 \times 2 = 786,480 \text{ cycles}$$
   Expected total cycles:
   $$21,194,198 - 786,480 = \mathbf{20,407,718 \text{ cycles}}$$

---

## 2. Hardware Modifications & Signal Definitions

### 2.1 JAL Target & Redirect Computation in ID
In `rv32i_core_pipelined_full.sv`:
```systemverilog
// 1. JAL identification in ID
logic is_jal_id;
assign is_jal_id = (opcode_id == 7'b1101111);

// 2. Direct J-immediate extraction (slices straight from instr_id)
logic [31:0] imm_j;
assign imm_j = {{12{instr_id[31]}}, instr_id[19:12], instr_id[20], instr_id[30:21], 1'b0};

// 3. ID-stage target calculation
logic [31:0] jal_target_id;
assign jal_target_id = pc_id + imm_j;

// 4. Qualified JAL redirect signal
logic jal_taken_id;
assign jal_taken_id = is_jal_id && !hazard_stall && !redirect_taken_mem && !redirect_taken_ex;
```

### 2.2 Next-PC Generation (`pc_next`) & Memory Addressing
The instruction memory (`instr_mem_bram`) address input remains connected **strictly to `pc_out`** (a register output), preserving design rule M1:
* The Block RAM address port receives only the clean, registered `pc_out`.
* The `pc_next` multiplexer is updated with strict priority:
```systemverilog
always_comb begin
    if (redirect_taken_mem) begin
        // Priority 1 (highest): Registered EX/MEM redirect (conditional branches & JALR)
        pc_next = redirect_target_mem;
    end else if (jal_taken_id) begin
        // Priority 2: Early JAL redirect from ID stage
        pc_next = jal_target_id;
    end else begin
        // Priority 3: Sequential execution (PC + 4)
        pc_next = pc_plus4_if;
    end
end
```

### 2.3 PC Write & Pipeline Flush Controls
* **PC Write Enable**: PC updates if no stall, OR if an EX/MEM redirect occurs, OR if JAL redirects in ID:
  ```systemverilog
  assign pc_write = ~hazard_stall || redirect_taken_mem || jal_taken_id;
  ```
* **IF/ID Flush**: Squashes the wrong-path instruction in IF when either redirect fires:
  ```systemverilog
  assign if_id_flush = redirect_taken_mem || jal_taken_id;
  ```
* **ID/EX Pipeline Register**: JAL itself **must NOT be squashed**; it must advance into EX so its link address (`pc_plus4`) can travel to WB:
  ```systemverilog
  assign id_ex_bubble = hazard_stall || redirect_taken_mem; // jal_taken_id does NOT flush ID/EX!
  ```
* **EX Stage Jump Control**: Only JALR asserts `jump_ex`. In `id_ex_reg`, `.jump_in` is driven by `jalr_id` (not `jump_id`). JAL does not trigger a second redirect in EX/MEM.

---

## 3. Pipeline Timing & Squashing Behavior

### 3.1 Cycle-by-Cycle Execution of JAL in Fix 3B
Suppose JAL is at `0x00000024`, jumping to `0x00000018`:

| Cycle | IF Stage (`pc_out`, BRAM) | ID Stage (`instr_id`, `pc_id`) | EX Stage | MEM Stage | WB Stage | Note |
|:---:|:---:|:---:|:---:|:---:|:---:|:---|
| $T$ | Addr `0x24` (fetching JAL) | Previous instr | ... | ... | ... | Normal fetch |
| $T+1$ | Addr `0x28` (fetching sequential) | **JAL** at `0x24`<br>`jal_taken_id = 1`<br>`pc_next = 0x18`<br>`if_id_flush = 1` | Previous instr | ... | ... | JAL decoded in ID.<br>PC loads `0x18`.<br>`if_id_reg.valid <= 0`. |
| $T+2$ | Addr `0x18` (fetching target) | **NOP (Bubble)** (squashed `0x28`) | **JAL** in EX (`pc+4 = 0x28`) | Previous instr | ... | One wrong-path instr squashed in ID. |
| $T+3$ | Addr `0x1C` (fetching target+4) | **Target** at `0x18` | NOP | **JAL** in MEM | ... | Target arrives in ID! |
| $T+4$ | ... | Target+4 | Target at `0x18` | NOP | **JAL RETIRES** | JAL commits link addr in WB. |
| $T+5$ | ... | ... | Target+4 | Target at `0x18` | NOP (1 bubble in WB) | Only 1 bubble cycle observed! |
| $T+6$ | ... | ... | ... | Target+4 | **Target RETIRES** | Target commits. |

**Measured JAL Cost**: 1 retirement cycle + **1 lost bubble cycle = 2 cycles total** (reduced from 4 cycles total / 3 lost cycles in Fix 2/3A).

---

## 4. Corner Case & Hazard Analysis

### 4.1 JAL in the Shadow of a Taken Branch / JALR
* **Scenario**: Instruction $N$ in EX is a taken conditional branch or JALR (`redirect_taken_ex == 1`). Instruction $N+1$ in ID is a JAL.
* **Resolution**: The JAL in ID is on the wrong path and must never redirect the PC.
* **RTL Mechanism**: `jal_taken_id` is qualified by `!redirect_taken_ex && !redirect_taken_mem`. When the branch in EX evaluates as taken, `redirect_taken_ex` immediately suppresses `jal_taken_id = 0`. On the following clock cycle, the branch enters MEM, asserting `redirect_taken_mem = 1` and flushing both `if_id_reg` and `id_ex_reg`. The shadow JAL is converted to a bubble and squashed completely without affecting PC.

### 4.2 Stalled JAL Must Not Redirect Twice
* **Scenario**: JAL is in ID, but a pipeline stall is active (`hazard_stall == 1`).
* **Resolution**:
  1. A JAL instruction does not use `rs1` or `rs2`. However, if any condition asserts `hazard_stall`, `jal_taken_id` is gated by `!hazard_stall`.
  2. While stalled, `jal_taken_id = 0`. The PC is held, `if_id_reg` holds the JAL, and bubbles are inserted into `id_ex_reg`.
  3. When the stall deasserts, `jal_taken_id` becomes `1` for **exactly one clock cycle**, redirecting the PC and advancing JAL into EX.
  4. It is impossible for JAL to redirect twice because it only asserts `jal_taken_id` once on the cycle it departs ID.

### 4.3 Link Register Writeback (`rd == x0` vs. `rd != x0`)
* **Scenario**: JAL with `rd = x0` (unconditional jump `j label`) vs. JAL with `rd != x0` (function call `jal ra, func`).
* **Resolution**:
  1. For both cases, `result_src_id = 2'b10` (`pc_plus4_id`) and `reg_we_id = 1` travel through `id_ex_reg`, `ex_mem_reg`, and `mem_wb_reg` into the Writeback stage.
  2. In WB, `reg_wd_wb = pc_plus4_wb`.
  3. In `reg_file.sv`:
     ```systemverilog
     if (we && (rd != 5'd0)) begin
         regs[rd] <= wd;
     end
     ```
     - For `rd == x0`: The write is ignored; `x0` remains hardwired to 0.
     - For `rd != x0`: `pc_plus4` is written into `regs[rd]`.
  4. Furthermore, standard WB forwarding (`forward_a = 2'b10` / `forward_b = 2'b10`) and register file write-through ensure that if the instruction at `jal_target` immediately consumes `rd`, it receives `pc_plus4` with zero stall cycles.

---

## 5. Critical Path & Timing Estimation

> **[ESTIMATE]**: Path lengths below are analytical estimates derived from Fix 3A post-route timing reports and Vivado cell library primitives. Final numbers will be verified via full place-and-route.

### 5.1 New Path: ID JAL Target to PC Register
$$\text{u\_ifid/pc\_out\_reg[i]} \longrightarrow \text{32-bit Adder (imm\_j)} \longrightarrow \text{pc\_next MUX} \longrightarrow \text{u\_pc/pc\_out\_reg[i]/D}$$

* **Cell Delays**:
  * `u_ifid/pc_out_reg/C -> Q` ($T_{\text{cko}}$): $\approx 0.45\text{ ns}$
  * 32-bit carry chain (`CARRY4` x 8 slices): $\approx 1.25\text{ ns}$
  * `pc_next` 3:1 multiplexer (`LUT3` / `LUT5`): $\approx 0.12\text{ ns}$
  * Setup time into `u_pc/pc_out_reg/D` ($T_{\text{setup}}$): $\approx 0.03\text{ ns}$
* **Routing Delay Estimate**:
  * Slices located adjacent to PC register: $\approx 2.2 - 2.8\text{ ns}$
* **Total Estimated Path Delay**:
  $$T_{\text{data}} \approx 0.45 + 1.25 + 0.12 + 2.50 = \mathbf{4.32\text{ ns}}$$
* **Slack Estimate at 10.0 ns (100 MHz)**:
  $$\text{Slack}_{\text{est}} \approx 10.00\text{ ns} - 4.32\text{ ns} - 0.04\text{ ns (skew/jitter)} \approx \mathbf{+5.64\text{ ns}}$$

### 5.2 Control Path: JAL Opcode to `pc_write` / `if_id_flush`
$$\text{u\_imem/instr\_if (BRAM DOUT)} \longrightarrow \text{Opcode Match (LUT6)} \longrightarrow \text{jal\_taken\_id (LUT4)} \longrightarrow \text{pc\_write (LUT3)} \longrightarrow \text{u\_pc/pc\_out\_reg/CE}$$

* **Cell Delays**:
  * BRAM clock-to-output: $\approx 2.10\text{ ns}$
  * 2 logic levels (`LUT6` + `LUT4`): $\approx 0.25\text{ ns}$
  * Routing: $\approx 2.50\text{ ns}$
  * Setup: $\approx 0.05\text{ ns}$
* **Total Estimated Delay**: $\approx 4.90\text{ ns}$
* **Slack Estimate at 10.0 ns**: $\approx \mathbf{+5.06\text{ ns}}$

**Conclusion**: The ID-stage JAL computation is comfortably fast ($\sim 4.5\text{ ns}$ vs 10.0 ns budget) and will not constrain the 100 MHz target frequency.
