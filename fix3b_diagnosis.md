# Fix 3B Frequency Drop Diagnostic Report (`fix3b_diagnosis.md`)

## 1. Executive Summary

In the normalized frequency sweep on the Artix-7 (`xc7a100tcsg324-1`), **Fix 3A** achieved an operating period of **8.5 ns (117.65 MHz)** with $WNS = +0.044\text{ ns}$ (0 failing endpoints). In contrast, **Fix 3B** experienced a frequency drop, closing at **9.5 ns (105.26 MHz)** and failing timing at **9.0 ns** with $WNS = -0.115\text{ ns}$ (11 failing endpoints).

This report investigates the architectural root cause of the frequency regression between Fix 3A and Fix 3B. The analysis shows that an unnecessary combinational cross-stage dependency was introduced in Fix 3B: the decode-stage JAL redirect signal (`jal_taken_id`) was combinationally gated with `!redirect_taken_ex` (the un-registered branch comparison result from the EX stage). This re-introduced a long combinational path spanning:
$$\text{ID/EX register} \longrightarrow \text{EX forwarding mux} \longrightarrow \text{BJU comparator} \longrightarrow \text{ID JAL gate} \longrightarrow \text{PC next mux} \longrightarrow \text{Instruction Memory BRAM address pin}$$

---

## 2. RTL Implementation of ID-Stage JAL Redirect & Shadow Squash (Part 2a)

In `rv32i_core_pipelined_full.sv` on branch `fix3b-decode-jal`:

### 2.1 JAL Decode & Target Computation (Lines 345–349)
```systemverilog
345:     assign is_jal_id     = (opcode_id == 7'b1101111);
346:     assign imm_j         = {{12{instr_id[31]}}, instr_id[19:12], instr_id[20], instr_id[30:21], 1'b0};
347:     assign jal_target_id = pc_id + imm_j;
348:     assign jal_taken_id  = is_jal_id && !hazard_stall && !redirect_taken_mem && !redirect_taken_ex;
```

### 2.2 Un-Registered EX Branch Comparison Generation (Line 265)
```systemverilog
263:     logic        redirect_taken_ex;
264: 
265:     assign redirect_taken_ex = (pc_src_ex != 2'b00);
```

### 2.3 Next-PC Source Multiplexer Selection (Line 284)
```systemverilog
284:     assign pc_src_mux = redirect_taken_mem ? 2'b01 : (jal_taken_id ? 2'b10 : 2'b00);
```

### 2.4 Program Counter Update & Pipeline Flush Logic (Lines 305–307)
```systemverilog
305:     assign if_id_flush = redirect_taken_mem || jal_taken_id;      // branch/jump in MEM or JAL in ID -> kill wrong-path fetch
306:     assign if_id_stall = hazard_stall;                           // load-use stall
307:     assign pc_write    = ~hazard_stall || redirect_taken_mem || jal_taken_id; // redirect always updates PC
```

### 2.5 Program Counter Generation (Lines 286–290)
```systemverilog
286:     pc_reg u_pc (.clk(clk), .rst_n(rst_n), .pc_write(pc_write), .pc_next(pc_next), .pc_out(pc_out));
287:     pc_next_gen u_pcnext (
288:         .pc_current(pc_out), .branch_target(redirect_target_mem), .jump_target(jal_target_id),
289:         .pc_src(pc_src_mux), .pc_next(pc_next)
290:     );
```

---

## 3. Signals Feeding `pc_next` and `imem` Address (Part 2b)

### 3.1 Signals Feeding `pc_next`
In module `pc_next_gen` (`pc_next_gen.sv`), `pc_next` is multiplexed based on `pc_src_mux`:
```systemverilog
always_comb begin
    case (pc_src)
        2'b01:   pc_next = branch_target; // redirect_target_mem
        2'b10:   pc_next = jump_target;   // jal_target_id
        default: pc_next = pc_current + 32'd4;
    endcase
end
```

The driving signals and their timing classification are:
1. `pc_current` (`pc_out`): **Synchronous** output of register `u_pc` (FDCE/FDRE).
2. `branch_target` (`redirect_target_mem`): **Synchronous** output of pipeline register `redirect_target_mem` (always_ff in lines 267–280).
3. `jump_target` (`jal_target_id = pc_id + imm_j`): **Synchronous** adder output computed strictly from IF/ID registers `pc_id` and `instr_id`.
4. `pc_src_mux`: **2-bit control signal** generated in line 284:
   - Bit 0 (`redirect_taken_mem`): **Synchronous** output of registered pipeline flop `redirect_taken_mem` (line 276).
   - Bit 1 (`jal_taken_id`): **COMBINATIONAL** signal defined as:
     `is_jal_id && !hazard_stall && !redirect_taken_mem && !redirect_taken_ex`

### 3.2 Combinational Origin of Signals in `pc_src_mux`
* `is_jal_id`: Combinational decode from register `instr_id` (1 LUT).
* `hazard_stall`: Combinational check comparing ID `rs1/rs2` against EX `rd` (1–2 LUTs).
* `redirect_taken_mem`: **Synchronous** flop output (0 logic delay).
* **`redirect_taken_ex`**: **COMBINATIONAL** output of the EX branch comparator (`u_bju`), which is driven by:
  - EX register `pc_ex`
  - Operand multiplexer outputs `rd1_fwd` and `rd2_fwd`
  - EX/MEM forwarding comparator and MEM/WB forwarding comparator
  - 32-bit comparator carry chain rippling through CARRY4 primitives in `u_bju`

### 3.3 Signals Feeding `imem` Address
In `rv32i_core_pipelined_full.sv` line 300:
```systemverilog
instr_mem_bram #(.MEM_DEPTH_WORDS(4096), .INIT_FILE("program.hex")) u_imem (
    .clk(clk), .en(~hazard_stall), .addr(pc_out), .instr(instr_if)
);
```
During synthesis and physical optimization, the Instruction Memory BRAM (`RAMB36E1`) has synchronous address registers (`ADDRARDADDR`). Vivado can absorb the register `pc_reg` directly into the BRAM address register ports. Consequently, the input to `ADDRARDADDR` is driven combinationally by `pc_next` (which contains `pc_src_mux` and `jal_taken_id`).

---

## 4. Quoted Critical Path at 9.0 ns in Fix 3B (Part 2c)

From `analysis/sweep_work/fix3b/target_9.0ns_ExtraTimingOpt/worst_path.rpt`:

```text
Slack (VIOLATED) :        -0.115ns  (required time - arrival time)
  Source:                 u_idex/rs1_f_out_reg[4]/C
                            (rising edge-triggered cell FDRE clocked by clk  {rise@0.000ns fall@4.500ns period=9.000ns})
  Destination:            imm_ext_i_8/ADDRARDADDR[5]
                            (rising edge-triggered cell RAMB36E1 clocked by clk  {rise@0.000ns fall@4.500ns period=9.000ns})
  Path Group:             clk
  Path Type:              Setup (Max at Slow Process Corner)
  Requirement:            9.000ns  (clk rise@9.000ns - clk rise@0.000ns)
  Data Path Delay:        8.256ns  (logic 2.112ns (25.581%)  route 6.144ns (74.419%))
  Logic Levels:           9  (CARRY4=3 LUT6=6)
  Clock Path Skew:        -0.258ns (DCD - SCD + CPR)
    Destination Clock Delay (DCD):    5.202ns = ( 14.202 - 9.000 ) 
    Source Clock Delay      (SCD):    5.659ns
    Clock Pessimism Removal (CPR):    0.199ns
  Clock Uncertainty:      0.035ns  ((TSJ^2 + TIJ^2)^1/2 + DJ) / 2 + PE

    Location             Delay type                Incr(ns)  Path(ns)    Netlist Resource(s)
  -------------------------------------------------------------------    -------------------
                         (clock clk rise edge)        0.000     0.000 r  
                         propagated clock network latency
                                                      5.659     5.659    
    SLICE_X11Y44         FDRE                         0.000     5.659 r  u_idex/rs1_f_out_reg[4]/C
    SLICE_X11Y44         FDRE (Prop_fdre_C_Q)         0.456     6.115 r  u_idex/rs1_f_out_reg[4]/Q
                         net (fo=2, routed)           0.820     6.935    u_idex/rs1_ex[4]
    SLICE_X10Y43         LUT6 (Prop_lut6_I0_O)        0.124     7.059 f  u_idex/redirect_target_mem[31]_i_19/O
                         net (fo=3, routed)           1.111     8.169    u_memwb/alu_result_out[31]_i_14_0
    SLICE_X9Y44          LUT6 (Prop_lut6_I3_O)        0.124     8.293 r  u_memwb/redirect_target_mem[31]_i_17/O
                         net (fo=32, routed)          0.722     9.015    u_exmem/alu_result_out[31]_i_7_0
    SLICE_X9Y42          LUT6 (Prop_lut6_I4_O)        0.124     9.139 r  u_exmem/redirect_target_mem[7]_i_9/O
                         net (fo=9, routed)           1.129    10.268    u_exmem/rd1_fwd[6]
    SLICE_X8Y46          LUT6 (Prop_lut6_I0_O)        0.124    10.392 r  u_exmem/redirect_taken_mem_i_70/O
                         net (fo=1, routed)           0.000    10.392    u_exmem/redirect_taken_mem_i_70_n_0
    SLICE_X8Y46          CARRY4 (Prop_carry4_S[2]_CO[3])
                                                      0.380    10.772 r  u_exmem/redirect_taken_mem_reg_i_46/CO[3]
                         net (fo=1, routed)           0.000    10.772    u_exmem/redirect_taken_mem_reg_i_46_n_0
    SLICE_X8Y47          CARRY4 (Prop_carry4_CI_CO[3])
                                                      0.117    10.889 r  u_exmem/redirect_taken_mem_reg_i_24/CO[3]
                         net (fo=1, routed)           0.000    10.889    u_exmem/redirect_taken_mem_reg_i_24_n_0
    SLICE_X8Y48          CARRY4 (Prop_carry4_CI_CO[2])
                                                      0.229    11.118 r  u_exmem/redirect_taken_mem_reg_i_5/CO[2]
                         net (fo=1, routed)           0.667    11.785    u_exmem/u_bju/data0
    SLICE_X8Y50          LUT6 (Prop_lut6_I5_O)        0.310    12.095 r  u_exmem/redirect_taken_mem_i_2/O
                         net (fo=4, routed)           0.669    12.764    u_idex/taken
    SLICE_X8Y51          LUT6 (Prop_lut6_I3_O)        0.124    12.888 r  u_idex/imm_ext_i_23_comp/O
                         net (fo=4, routed)           1.027    13.915    u_idex_n_189
    RAMB36_X0Y12         RAMB36E1                                     r  imm_ext_i_8/ADDRARDADDR[5]
  -------------------------------------------------------------------    -------------------
                         required time                         13.800    
                         arrival time                         -13.915    
  -------------------------------------------------------------------
                         slack                                 -0.115 ns (VIOLATED)
```

### 4.1 Stage-by-Stage Mapping to RTL

| Path Segment | Cell / Net | Delay (ns) | RTL Signal / Module Equivalent | Functional Description |
|---|---|---|---|---|
| **1. Launch** | `u_idex/rs1_f_out_reg[4]/C` -> `Q` | 0.456 | `rs1_f_out` in `id_ex_reg.sv` | Source operand register bit in EX stage |
| **2. Forwarding Detection** | `redirect_target_mem[31]_i_19` & `_i_17` | 0.248 (logic) + 1.833 (route) | `forwarding_unit.sv` | Address match logic detecting EX/MEM or MEM/WB dependency |
| **3. Operand Mux** | `redirect_target_mem[7]_i_9/O` | 0.124 (logic) + 1.129 (route) | `rd1_fwd = (forward_a == 2'b01) ? ...` | Operand mux selecting forwarded register data (`rd1_fwd[6]`) |
| **4. Comparator Input** | `redirect_taken_mem_i_70/O` | 0.124 | `branch_jump_unit.sv` (`bju_eq`, `bju_lt`) | Input XOR/LUT logic for branch comparator |
| **5. Comparator Ripple** | `CARRY4` (`i_46`, `i_24`, `i_5`) | 0.726 (logic) | Carry chain in `branch_jump_unit.sv` | 32-bit arithmetic equality/magnitude compare |
| **6. EX Branch Resolution** | `redirect_taken_mem_i_2/O` (`net: u_idex/taken`) | 0.310 (logic) + 0.669 (route) | `redirect_taken_ex = (pc_src_ex != 2'b00)` | Condition evaluation of conditional branch in EX |
| **7. ID JAL Gate & PC Mux** | `u_idex/imm_ext_i_23_comp/O` | 0.124 (logic) + 1.027 (route) | `jal_taken_id` (line 348) & `pc_src_mux` (line 284) | Gating JAL with `!redirect_taken_ex` and driving `pc_next` |
| **8. Capture** | `imm_ext_i_8/ADDRARDADDR[5]` | Setup: -0.566 | `u_imem` (`instr_mem_bram.sv`) | Instruction memory BRAM address pin setup violation |

---

## 5. Direct Dependency on EX Branch-Compare (Part 2d)

**State whether the ID JAL redirect depends combinationally on the EX branch-compare result:**

**YES, IT DOES.**
In `rv32i_core_pipelined_full.sv` line 348:
```systemverilog
assign jal_taken_id = is_jal_id && !hazard_stall && !redirect_taken_mem && !redirect_taken_ex;
```
The term `!redirect_taken_ex` is generated by:
```systemverilog
assign redirect_taken_ex = (pc_src_ex != 2'b00);
```
where `pc_src_ex` is the direct combinational output of `branch_jump_unit u_bju` in the EX stage. As proven by the 9.0 ns timing report, this creates an active combinational timing path traversing the entire EX branch comparator carry chain and wrapping around to the ID stage to calculate `jal_taken_id` and the `imem` address.

---

## 6. Functional Necessity Analysis (Part 2e)

**State whether that dependency is functionally required, given that the registered MEM redirect already has priority on the PC and flushes younger instructions:**

**NO, IT IS NOT FUNCTIONALLY REQUIRED.**
The combinational dependency `!redirect_taken_ex` in `jal_taken_id` is completely redundant from a functional correctness standpoint.

### 6.1 Architectural Proof by Pipeline Stage Invariants

Consider what occurs if `!redirect_taken_ex` is omitted from `jal_taken_id`:
$$\text{Candidate Simplification:}\quad \text{assign } \texttt{jal\_taken\_id} = \texttt{is\_jal\_id} \ \ \&\&\ \ !\texttt{hazard\_stall} \ \ \&\&\ \ !\texttt{redirect\_taken\_mem};$$

Let us analyze all pipeline hazard scenarios:

#### Scenario A: JAL in the Shadow of a Taken Branch (Branch in EX, JAL in ID)
* **Cycle $T$**:
  - Branch instruction evaluates in EX. Its comparator determines `pc_src_ex != 2'b00`.
  - The JAL instruction is in ID. Without `!redirect_taken_ex`, `jal_taken_id` temporarily evaluates to `1'b1`.
  - At the end of Cycle $T$, PC is speculatively updated to `jal_target_id`, and `if_id_flush` pulses.
  - Concurrently, at the end of Cycle $T$, the branch instruction advances into the MEM stage:
    ```systemverilog
    redirect_taken_mem  <= redirect_taken_ex;  // becomes 1'b1
    redirect_target_mem <= pc_target_ex;       // latch true branch target
    ```
* **Cycle $T+1$**:
  - The branch is now in the MEM stage with `redirect_taken_mem == 1'b1`.
  - Examine the priority structure of `pc_src_mux` (Line 284):
    ```systemverilog
    assign pc_src_mux = redirect_taken_mem ? 2'b01 : (jal_taken_id ? 2'b10 : 2'b00);
    ```
    **`redirect_taken_mem` has absolute top priority over `jal_taken_id`!**
  - Examine the pipeline flush controls (Lines 305, 371–372):
    ```systemverilog
    assign if_id_flush   = redirect_taken_mem || jal_taken_id;
    assign id_ex_bubble  = hazard_stall || redirect_taken_mem;
    assign ex_mem_bubble = redirect_taken_mem;
    ```
    When `redirect_taken_mem == 1'b1`, **the pipeline flushes both the IF/ID register and the ID/EX register**:
    1. The speculative instruction fetched in Cycle $T$ by the JAL is killed in IF/ID.
    2. The JAL itself (now in ID/EX) is converted to a bubble (`id_ex_bubble = 1`), preventing it from writing any link register in WB.
    3. The PC is redirected to `redirect_target_mem` (the true branch target).
* **Net Result**: Zero architectural state was modified by the shadow JAL. Correctness is fully preserved by `redirect_taken_mem`.

#### Scenario B: JAL right after a Load-Use Stall (Load in EX, JAL in ID)
* In this scenario, the load in EX asserts `hazard_stall = 1'b1`.
* Line 348 contains `!hazard_stall`, which already prevents `jal_taken_id` from asserting while stalled in ID.
* While stalled, `pc_write` is held (`pc_write = ~hazard_stall`), holding the sequential PC until the load data arrives in WB.
* The presence or absence of `!redirect_taken_ex` plays no role in load-use hazards, because a load in EX never asserts `redirect_taken_ex`.

#### Scenario C: Back-to-Back JALs ($\text{JAL}_1$ in EX, $\text{JAL}_2$ in ID)
* In Fix 3B, JAL instructions do **not** trigger redirects in the EX stage:
  ```systemverilog
  .jump_in(jalr_id)  // jump_in of id_ex_reg only connects jalr_id, NOT JAL!
  ```
  Consequently, when a JAL is in EX, `redirect_taken_ex` is **already `1'b0`**.
* Therefore, `!redirect_taken_ex` has no effect on back-to-back JALs.

---

## 7. Timing Implication of Removing `!redirect_taken_ex`

If `!redirect_taken_ex` is eliminated from `jal_taken_id`:
1. **The cross-stage combinational path from EX to ID is completely broken.**
2. `jal_taken_id` will depend strictly on:
   - `is_jal_id` (IF/ID register)
   - `hazard_stall` (local ID hazard check)
   - `redirect_taken_mem` (registered flop from EX/MEM)
3. The EX branch comparator will terminate cleanly at `redirect_taken_mem_reg/D` (exactly as in Fix 3A).
4. The decode-stage JAL adder and mux will terminate cleanly at the BRAM address register without any EX comparator in its path.
5. Fix 3B would match or approach the **8.5 ns (117.65 MHz)** timing capability of Fix 3A while retaining its **786,480-cycle savings**.
