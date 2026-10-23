# Fix 3 Design Note: Analytical Branch & Jump Architectural Enhancements

## 1. Option Supported by Empirical Profiling Data

Based on the execution trace of `snake.c` (11,555,161 instructions, 21,194,198 cycles on Fix 2):

### Primary Recommendation: Option 1 — Decode-Stage Redirect of Unconditional JAL
- **Execution Data**: `snake.c` executes **423,032 JAL instructions** (3.66% of all retired instructions; 18.82% of all taken control transfers).
- **Current Cost**: Under Fix 1 and Fix 2, JAL is resolved in the EX stage and registered into MEM, imposing a **3-cycle penalty** (3 flush cycles: IF, ID, EX) totaling **1,269,096 lost cycles**.
- **Performance Impact of Option 1**:
  - Redirecting JAL at decode (ID stage) reduces its redirect penalty from 3 cycles to **1 cycle** (saving 2 cycles per JAL).
  - Cycle reduction: **846,064 cycles saved**.
  - New total execution cycles: **20,348,134 cycles**.
  - New CPI: **1.761** (down from 1.834).
  - Effective Throughput ($F_{\max}/\text{CPI}$ at 79.24 MHz): **45.00 MIPS** (vs. Fix 2's 43.20 MIPS and Baseline's 44.27 MIPS).
- **Design Advantage**:
  - JAL is **100% unconditional**: it has **zero misprediction risk**.
  - JAL has **no source register dependencies** (`rs1`/`rs2` unused): it **never suffers load-use stalls**.
  - JAL immediate is known combinatorially from `instr_id`: target calculation requires only a simple 32-bit adder ($PC_{ID} + \text{imm\_j}$) in ID.
  - **Option 1 alone beats the baseline throughput without implementing any speculative state recovery or branch predictors.**

### Secondary Option: Option 2 — Option 1 + Backward-Taken Branch Prediction (BTFNT)
- If higher throughput is desired:
  - Backward conditional branches are taken 61.74% of the time (1,314,771 taken vs 693,672 not taken).
  - Speculatively redirecting backward branches in ID saves 2 cycles on correct predictions (+2,629,542 cycles) and costs 3 cycles on mispredictions (-2,081,016 cycles), yielding a net gain of +548,526 cycles.
  - Net throughput reaches **46.24 MIPS** (break-even at 75.85 MHz).
  - *Trade-off*: Requires speculative execution management, recovery redirect logic on mispredict, and shadow PC tracking.

### Option Not Supported: Return Address Stack (RAS) for JALR
- In `snake.c`, total JALR returns (`rs1 == ra && rd == x0`) account for only **1,505 instructions** (0.013% of runtime). Even a 100% accurate RAS yields at most 4,515 cycles saved ($\Delta \text{CPI} = 0.00039$). The hardware overhead of a RAS is not justified by the workload.

---

## 2. RTL Modules and Signals That Change (Option 1)

Option 1 modifies only decode and fetch steering logic:

1. **`control_unit.sv`**:
   - Output new decode flag `jal_id`:
     ```verilog
     assign jal_id = (opcode == 7'b1101111);
     ```

2. **`rv32i_core_pipelined_full.sv`** (Top Module Wiring):
   - Instantiate a dedicated decode adder:
     ```verilog
     logic [31:0] pc_target_jal_id;
     assign pc_target_jal_id = pc_id + imm_ext_id;
     ```
   - Connect JAL redirect valid:
     ```verilog
     logic redirect_jal_id;
     assign redirect_jal_id = jal_id && !if_id_flush; // suppress if current ID instruction was flushed
     ```
   - Update Next-PC multiplexer priority:
     ```verilog
     always_comb begin
         if (redirect_taken_mem)      pc_next = redirect_target_mem;  // Priority 1: EX/MEM branch/jump
         else if (redirect_jal_id)    pc_next = pc_target_jal_id;     // Priority 2: ID JAL redirect
         else                         pc_next = pc_plus4_if;          // Default: sequential fetch
     end
     ```
   - Update IF flush logic:
     ```verilog
     assign if_id_flush = redirect_taken_mem || redirect_jal_id;
     ```
   - Pipeline propagation:
     - The JAL instruction in ID must still enter EX/MEM/WB normally to write `pc_plus4_id` into its link register `rd`.
     - `jump_ex` for JAL is suppressed or marked so it does not trigger a second redirect in EX/MEM.

---

## 3. New Timing Path Analysis (Estimate)

### Decode-Stage Redirect Path:
$$\text{IF/ID PC Register } (u\_ifid/pc\_out\_reg) \longrightarrow \text{32-bit Carry Adder} \longrightarrow \text{Next-PC Mux} \longrightarrow \text{u\_imem BRAM Address Pin}$$

### Datapath Delay Breakdown (Estimated from Existing Routed Netlists):
| Segment | Component / Net | Estimated Delay | Basis / Evidence |
| :--- | :--- | :---: | :--- |
| **Startpoint** | `u_ifid/pc_out_reg[*]/C -> Q` | ~0.456 ns | Measured FDRE clk-to-out (`worst_path_10ns.rpt`) |
| **Logic** | 32-bit Carry Chain (`CARRY4` x 8) | ~1.480 ns | Standard Artix-7 CARRY4 propagation |
| **Routing** | Adder output to Next-PC Mux | ~0.650 ns | Intra-slice/local routing |
| **Logic** | Next-PC 3:1 Mux (`LUT6`) | ~0.124 ns | Measured LUT6 delay |
| **Routing** | Mux to `u_imem` BRAM `ADDRARDADDR` | ~0.850 ns | Inter-tile routed net to BRAM column |
| **Endpoint** | `u_imem/mem_reg_*/ADDRARDADDR` setup | ~0.450 ns | Measured RAMB36E1 setup time |
| **Total Estimated Delay** | | **~4.010 ns** | **ESTIMATE** |

### Timing Feasibility Verdict:
- At 10.0 ns constraint (100 MHz), a ~4.01 ns path leaves **+5.99 ns of positive slack**.
- Crucially, this path **does NOT reintroduce the critical BRAM-to-BRAM loop**:
  - The startpoint is a register (`u_ifid/pc_out_reg`), NOT a BRAM output.
  - The path does not traverse the ALU, byte alignment, or forwarding comparators.
- Therefore, $F_{\max}$ will remain bounded by the existing EX forwarding path (**79.24 MHz**) with zero degradation.

---

## 4. Flush, Hazard, and Pipeline Interactions

1. **MEM Redirect vs. ID JAL Collision**:
   - If a branch in MEM evaluates as taken in the exact cycle a JAL is in ID, the MEM redirect **must take absolute priority**.
   - `redirect_taken_mem` asserts `if_id_flush`, squashing the JAL in ID before its decode redirect can corrupt the PC.
2. **Load-Use Stall Interaction**:
   - JAL uses only an immediate (`imm_j`) and does not read `rs1` or `rs2`.
   - The hazard detection unit never asserts `stall` for a JAL in ID.
3. **Suppression of Redundant EX Redirect**:
   - Because JAL target redirection occurred in ID, its `jump` control signal must not trigger `redirect_taken_ex` when it enters EX.
   - In `id_ex_reg.sv`, `jump_in` for JAL is cleared to 0 (or `jal_ex` is ignored by `branch_jump_unit`), while retaining `result_src_ex = 2'b10` so `pc_plus4` is properly written back to `rd`.

---

## 5. Verification & Test Plan

1. **Micro-benchmarks**:
   - Single JAL instruction: verify link register `rd == PC + 4` and next instruction fetched from target with exactly 1 bubble cycle.
   - Back-to-back JAL instructions: verify successive 1-cycle redirects without pipeline lockup.
   - JAL in shadow of taken branch: verify branch in MEM squashes JAL in ID.
   - JAL in shadow of untaken branch: verify JAL executes normally.
2. **Full Regression**:
   - Execute `sw/tests.c` in Verilator (must maintain 43/43 PASS).
   - Execute `sw/snake.c` in Verilator:
     - Verify identical game score (56 in 700 moves).
     - Verify retired instructions remain exactly 11,555,161.
     - Verify cycle count decreases by exactly 846,064 cycles ($21,194,198 \rightarrow 20,348,134$).
