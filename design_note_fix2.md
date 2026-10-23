# Design Note: Fix 2 — Registered Load Forwarding & 2-Cycle Load-Use Hazard Resolution

**Branch**: `fix2-registered-load-forwarding` (branched from `fix1-registered-branch-redirect`)  
**Target Device**: Xilinx Artix-7 `xc7a100tcsg324-1` (Vivado 2025.1)  
**Goal**: Remove the combinational path `u_dmem BRAM -> byte align -> WB forwarding -> ALU / branch comparator`.

---

## 1. Problem Statement & Bottleneck Analysis

In `path_family_analysis.md` and `fix1_results.md`, all 36 remaining failing paths at 10.0 ns (and 13 at 12.0 ns) originate from the data memory Block RAM:
$$\text{u\_dmem BRAM (CLKARDCLK)} \xrightarrow{\text{2.45 ns}} \text{byte align / sign-extend} \xrightarrow{\text{1.50 ns}} \text{reg\_wd\_wb} \xrightarrow{\text{forwarding mux}} \text{ALU / branch comparator} \xrightarrow{\text{4.50 ns}} \text{ex\_mem\_reg / redirect\_reg}$$

* **Worst Path (`dmem -> redirect_taken_mem`)**: Slack = **-3.993 ns**, Datapath Delay = **13.986 ns** (13 logic levels).
* **Dominant Family (`dmem -> exmem`)**: Slack = **-3.042 ns**, Datapath Delay = **12.887 ns** (32 endpoints, 92.9% of total TNS).

### Root Cause:
In the baseline design, data memory Block RAM is addressed during the MEM stage, but its read latency is 1 clock cycle. The raw BRAM output (`bank_rd`) becomes valid only in the WB stage. In that WB stage, byte rotation and sign-extension happen combinatorially (`mem_rdata_mem`), and `forwarding_unit` forwards this un-registered value directly to the EX stage of a dependent instruction in the exact same clock cycle. 

Consequently, a single clock cycle must absorb:
1. BRAM clock-to-out delay (`2.454 ns`)
2. Byte alignment & sign extension LUTs (`~1.5 ns`)
3. WB-to-EX forwarding multiplexer (`~0.8 ns`)
4. EX stage ALU addition/subtraction or branch comparison (`~4.5 ns`)
5. Setup time at destination flip-flop (`~0.1 ns`)

Totaling nearly **14.0 ns**, preventing 100 MHz (10.0 ns) operation.

---

## 2. Proposed Architecture: Registered Load Forwarding

### 2.1 Which Signal is Registered
To completely remove the BRAM and byte-aligner from the EX-stage datapath:
1. **The load result is registered before forwarding**:
   The byte-aligned load data `mem_rdata_mem` is captured into the existing 32-bit pipeline register `mem_rdata_wb` at `posedge clk` (at the transition between WB and writeback completion).
2. **Forwarding multiplexer decoupling**:
   In `rv32i_core_pipelined_full.sv`, the EX-stage forwarding source for the WB stage (`fwd_data_wb`) is decoupled from the combinational `mem_rdata_mem`. Loads forward strictly from `mem_rdata_wb` (a flip-flop output):
   ```systemverilog
   always_comb begin
       unique case (result_src_wb)
           2'b00:   fwd_data_wb = alu_result_wb;  // flop
           2'b01:   fwd_data_wb = mem_rdata_wb;   // flop (registered load data)
           2'b10:   fwd_data_wb = pc_plus4_wb;    // flop
           default: fwd_data_wb = alu_result_wb;
       endcase
   end
   ```
3. **Static Timing Severance**:
   With `fwd_data_wb` sourced exclusively from flip-flops (`mem_rdata_wb`, `alu_result_wb`, `pc_plus4_wb`), the static path from `u_dmem BRAM` to `rd1_fwd` / `rd2_fwd` / `u_alu` / `u_bju` is **100% eliminated from the netlist**.

---

## 3. Hazard Detection & Dependent Stalling

Since the load result is now only available from a register one cycle later, dependent instructions in the pipeline must wait until the register is updated:

### 3.1 Two-Stage Load-Use Hazard Detection
The `hazard_detection_unit` is modified to detect load-use dependencies from both the **EX stage** and the **MEM stage**:
```systemverilog
module hazard_detection_unit (
    input  logic [4:0] rs1_id, rs2_id,
    input  logic [4:0] rd_ex, rd_mem,
    input  logic [1:0] result_src_ex, result_src_mem,
    output logic       stall
);
    always_comb begin
        if ((result_src_ex == 2'b01) && (rd_ex != 5'd0) &&
            ((rd_ex == rs1_id) || (rd_ex == rs2_id)))
            stall = 1'b1;
        else if ((result_src_mem == 2'b01) && (rd_mem != 5'd0) &&
            ((rd_mem == rs1_id) || (rd_mem == rs2_id)))
            stall = 1'b1;
        else
            stall = 1'b0;
    end
endmodule
```

### 3.2 Pipeline Behavior by Instruction Distance
* **Distance 1 (Immediate consumer)**:
  ```asm
  lw  x1, 0(x2)
  add x3, x1, x4
  ```
  * Cycle 3: `lw` in EX, `add` in ID $\rightarrow$ `stall = 1` (Cycle 1 stall). Bubble inserted into EX for Cycle 4.
  * Cycle 4: `lw` in MEM, `add` in ID $\rightarrow$ `stall = 1` (Cycle 2 stall). Bubble inserted into EX for Cycle 5.
  * Cycle 5: `lw` in WB. `add` enters EX at the end of Cycle 5.
  * Cycle 6: `add` executes in EX. `mem_rdata_wb` is valid.
  * **Penalty**: **2 stall cycles** (was 1 cycle in baseline).

* **Distance 2 (One independent instruction between load and use)**:
  ```asm
  lw  x1, 0(x2)
  sub x5, x6, x7
  add x3, x1, x4
  ```
  * Cycle 4: `lw` in MEM, `sub` in EX, `add` in ID $\rightarrow$ `stall = 1` (Cycle 1 stall).
  * Cycle 5: `lw` in WB, `sub` in MEM, `add` held in ID.
  * Cycle 6: `add` executes in EX.
  * **Penalty**: **1 stall cycle** (was 0 cycles in baseline).

* **Distance 3+ (Two or more independent instructions)**:
  * **Penalty**: **0 stall cycles** (register write-through or standard register file read).

---

## 4. Expected Cycle Cost & Performance Tradeoff

1. **Cycle Count Impact**:
   * On `snake.c`, baseline had **1,281,590 distance-1 load-use stalls**.
   * Distance-1 stalls will now cost 2 cycles (+1,281,590 cycles).
   * Any distance-2 dependencies will now cost 1 stall cycle instead of 0.
   * Total cycles on `snake.c` are estimated to rise from ~19.58M to ~21.5M - 22.5M cycles (a ~10-15% CPI increase).
2. **Frequency Gain**:
   * The ~4.0 ns BRAM clk-to-out + byte-steering delay is completely decoupled from the EX stage.
   * The new worst setup path will be pure register-to-register (ALU or branch compare), dropping datapath delay below 10.0 ns and allowing timing closure at **100 MHz** ($WNS \ge 0$).
