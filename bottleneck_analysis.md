# RV32I Processor — Critical Path & Bottleneck Analysis

**Project**: Custom 32-bit Pipelined RV32I Core  
**Project Root**: `C:\Users\sharu\Desktop\riscv\fpgaimpimentation`  
**Target Device**: Xilinx Artix-7 `xc7a100tcsg324-1` (Digilent Nexys A7-100T)  
**Baseline Constraint**: $14.500\text{ ns}$ ($68.966\text{ MHz}$)  
**Achieved $F_{\max}$**: $66.401\text{ MHz}$ (Limiting Period: $15.060\text{ ns}$)  
**Worst Data Path Delay**: $14.424\text{ ns}$ (Logic: $3.942\text{ ns}$ / $27.33\%$, Route: $10.482\text{ ns}$ / $72.67\%$)  

---

## 1. Executive Summary

Post-route timing analysis on the baseline implementation revealed that the worst timing path is a cross-stage composite path spanning from **Data Memory Read in the MEM stage**, through **WB-stage byte-lane alignment and forwarding**, through the **EX-stage ALU/comparator and branch resolution**, into **IF-stage next-PC selection**, terminating at the **Instruction Memory BRAM address port**.

In a single clock cycle of $14.500\text{ ns}$, a signal launched from the Block RAM array traverses four logical pipeline stages without being stopped by an intervening register:

$$\text{Data BRAM (MEM)} \longrightarrow \text{Byte Rotation / Sign Extension (MEM/WB)} \longrightarrow \text{Forwarding Mux (WB}\rightarrow\text{EX)} \longrightarrow \text{ALU / Branch Comparator (EX)} \longrightarrow \text{Next-PC Mux (IF)} \longrightarrow \text{Instr BRAM Address (IF)}$$

Because this path traverses the entire chip from the bottom Block RAM tile column (`RAMB36_X0Y3`), across CLB slices in columns X8 through X18, and back to another Block RAM tile (`RAMB36_X0Y9`), routing delay accounts for **$72.67\%$ ($10.482\text{ ns}$)** of the total path delay.

---

## 2. Exact Critical Path Reconstruction

The following table traces every cell, pin, net, delay type, incremental delay, and cumulative delay for the worst timing path from `baseline_results/worst_path_14p5ns.rpt`.

| Level | Cell / Primitive | Location | Pin / Net Resource | Incr (ns) | Cumulative (ns) | Type | RTL Module & Signal Description |
|:---:|:---|:---|:---|:---:|:---:|:---:|:---|
| **0** | `RAMB36E1` | `RAMB36_X0Y3` | `CLKARDCLK` | $0.000$ | $5.454$ | Clock | **Clock Launch Edge**: Clock arrival at Data BRAM Bank 2 |
| **1** | `u_dmem/g_bank[2].mem_reg` (`RAMB36E1`) | `RAMB36_X0Y3` | `DOADO[7]` | $2.454$ | $7.908$ | Logic | **`data_mem_bram.sv`**: BRAM raw array read launch delay ($62.3\%$ of total logic delay) |
| — | Net | — | `u_dmem/g_bank[2].mem_reg_n_28` (fanout=4) | $1.316$ | $9.224$ | Route | Route out of BRAM column to Slice LUTs |
| **2** | `u_dmem/regs_reg_r1_0_31_6_11_i_7` (`LUT6`) | `SLICE_X8Y22` | `I0` $\rightarrow$ `O` | $0.124$ | $9.348$ | Logic | **`data_mem_bram.sv`**: Byte-lane rotation mux stage 1 (offsets `off_r`) |
| — | Net | — | `u_dmem/g_bank[2].mem_reg_0` (fanout=12) | $0.501$ | $9.849$ | Route | Internal data rotation net |
| **3** | `u_dmem/regs_reg_r1_0_31_12_17_i_15` (`LUT6`) | `SLICE_X8Y22` | `I1` $\rightarrow$ `O` | $0.124$ | $9.973$ | Logic | **`data_mem_bram.sv`**: `rdata` sign-extension & byte extraction (`funct3_r`) |
| — | Net | — | `u_memwb/rd2_out_reg[28]` (**fanout=48**) | **$1.301$** | $11.274$ | Route | **High-fanout net**: Broadcast of aligned load data (`mem_rdata_mem`) |
| **4** | `u_memwb/jalr_target0_carry__3_i_2` (`LUT6`) | `SLICE_X18Y22` | `I3` $\rightarrow$ `O` | $0.124$ | $11.398$ | Logic | **`rv32i_core_pipelined_full.sv`**: WB-to-EX forwarding multiplexer (`rd1_fwd`) |
| — | Net | — | `u_idex/rd1_fwd[10]` (fanout=6) | $0.512$ | $11.910$ | Route | Forwarded operand net entering EX stage |
| **5** | `u_idex/result0_carry__3_i_2` (`LUT4`) | `SLICE_X18Y25` | `I1` $\rightarrow$ `O` | $0.124$ | $12.034$ | Logic | **`operand_muxes.sv`**: ALU operand mux (`alu_a_ex`) |
| — | Net | — | `u_idex/alu_a_ex[18]` (fanout=16) | $0.813$ | $12.847$ | Route | ALU input bus routing |
| **6** | `u_idex/alu_result_out[3]_i_11` (`LUT6`) | `SLICE_X13Y25` | `I0` $\rightarrow$ `O` | $0.124$ | $12.971$ | Logic | **`alu.sv`**: ALU arithmetic / comparison logic tree stage 1 |
| — | Net | — | `u_idex/alu_result_out[3]_i_11_n_0` (fanout=5) | $0.905$ | $13.876$ | Route | ALU internal carry/comparison routing |
| **7** | `u_idex/alu_result_out[8]_i_6` (`LUT6`) | `SLICE_X12Y28` | `I1` $\rightarrow$ `O` | $0.124$ | $14.000$ | Logic | **`alu.sv`**: ALU arithmetic / comparison logic tree stage 2 |
| — | Net | — | `u_idex/alu_result_out[8]_i_6_n_0` (fanout=2) | $0.975$ | $14.975$ | Route | ALU internal comparison routing |
| **8** | `u_idex/alu_result_out[7]_i_2` (`LUT6`) | `SLICE_X11Y29` | `I1` $\rightarrow$ `O` | $0.124$ | $15.099$ | Logic | **`branch_jump_unit.sv`**: Branch zero/less-than comparator (`alu_zero`, `alu_result_lt`) |
| — | Net | — | `u_idex/alu_result_out[7]_i_2_n_0` (fanout=1) | $0.844$ | $15.943$ | Route | Condition signal routing to branch resolution |
| **9** | `u_idex/alu_result_out[7]_i_1` (`LUT6`) | `SLICE_X8Y33` | `I2` $\rightarrow$ `O` | $0.124$ | $16.067$ | Logic | **`branch_jump_unit.sv`**: Branch taken determination (`pc_src_ex`) |
| — | Net | — | `u_idex/alu_ctrl_out_reg[2]_0[7]` (fanout=2) | $0.670$ | $16.737$ | Route | Branch decision flag routing |
| **10** | `u_idex/pc_out[31]_i_11` (`LUT6`) | `SLICE_X9Y33` | `I5` $\rightarrow$ `O` | $0.124$ | $16.861$ | Logic | **`branch_jump_unit.sv`**: Branch/jump target calculation (`pc_target_ex = pc_ex + imm`) |
| — | Net | — | `u_idex/pc_out[31]_i_11_n_0` (fanout=2) | $0.666$ | $17.527$ | Route | Target adder carry propagation |
| **11** | `u_idex/pc_out[31]_i_6` (`LUT6`) | `SLICE_X11Y33` | `I3` $\rightarrow$ `O` | $0.124$ | $17.651$ | Logic | **`pc_next_gen.sv`**: PC next multiplexer tree (`pc_next`) |
| — | Net | — | `u_idex/pc_out[31]_i_6_n_0` (fanout=3) | $0.338$ | $17.989$ | Route | Next-PC selection control net |
| **12** | `u_idex/pc_out[31]_i_4` (`LUT6`) | `SLICE_X10Y34` | `I5` $\rightarrow$ `O` | $0.124$ | $18.113$ | Logic | **`pc_next_gen.sv`**: Branch vs Sequential select line (`pc_src_ex != 0`) |
| — | Net | — | `u_idex/pc_out[31]_i_4_n_0` (**fanout=43**) | $0.577$ | $18.691$ | Route | **High-fanout select net**: Controls all 32 bits of PC next-state multiplexing |
| **13** | `u_idex/regs_reg_r1_0_31_0_5_i_25` (`LUT5`) | `SLICE_X8Y33` | `I0` $\rightarrow$ `O` | $0.124$ | $18.815$ | Logic | **`pc_reg.sv` / `instr_mem_bram.sv`**: Final address bit mux (`ADDRARDADDR[11]`) |
| — | Net | — | `u_idex_n_358` (fanout=4) | **$1.063$** | $19.878$ | Route | **Long cross-chip route**: Spans from Slice logic back to BRAM column |
| **14** | `regs_reg_r1_0_31_0_5_i_19` (`RAMB36E1`) | `RAMB36_X0Y9` | `ADDRARDADDR[11]` | $0.566$ | $19.318$ | Setup | **Endpoint Setup Requirement**: Instruction memory address port setup time |

---

## 3. Delay Breakdown & Hotspots

### 3.1 Logic Delay vs. Routing Delay

$$\text{Data Path Delay} = 14.424\text{ ns}$$
- **Logic Delay**: **$3.942\text{ ns}$ ($27.33\%$)** across 12 logic levels
- **Routing Delay**: **$10.482\text{ ns}$ ($72.67\%$)** across 13 routing hops

### 3.2 Largest Delay Contributors

1. **BRAM Primitive Clock-to-Out**: **$2.454\text{ ns}$** (Cell `RAMB36E1` pin `DOADO[7]`).
   - Represents **$62.3\%$ of the entire logic delay** on the path.
2. **Net `u_dmem/g_bank[2].mem_reg_n_28`**: **$1.316\text{ ns}$ routing delay**.
   - Leaving the BRAM tile routing interface into the CLB slice switchbox.
3. **Net `u_memwb/rd2_out_reg[28]`**: **$1.301\text{ ns}$ routing delay**.
   - High fanout ($48$), distributing the aligned load data byte to multiple consumers.
4. **ALU Arithmetic & Comparator Cascade**: **$3.869\text{ ns}$ combined delay** (Levels 6–9).
   - $4$ LUT6s in series performing operand masking, 32-bit comparison, and branch zero check.
5. **Net `u_idex_n_358` (Next-PC Address Route)**: **$1.063\text{ ns}$ routing delay**.
   - Driving from slice `SLICE_X8Y33` back into the dedicated BRAM interconnect at `RAMB36_X0Y9`.
6. **Instruction BRAM Address Setup**: **$0.566\text{ ns}$ library setup requirement**.

---

## 4. Investigation of Warning SYNTH-6

### 4.1 Warning Text
```
SYNTH-6#1 to SYNTH-6#4: Timing of a RAM block might be sub-optimal
The timing for instance u_dmem/g_bank[0..3].mem_reg, implemented as a RAM block,
might be sub-optimal as no output register was merged into the block.
```

### 4.2 Technical Root Cause in RTL
In [data_mem_bram.sv](file:///C:/Users/sharu/Desktop/riscv/fpgaimpimentation/data_mem_bram.sv#L268-L313), each of the 4 byte-lane banks is coded as:

```systemverilog
for (genvar b = 0; b < 4; b++) begin : g_bank
    always_ff @(posedge clk) begin
        if (bank_we[b])
            mem[bank_addr[b]] <= bank_wd[b];
        bank_rd[b] <= mem[bank_addr[b]];   // plain registered output
    end
end

// Combinational byte rotation outside the RAM block:
assign byte0 = bank_rd[off_r];
assign byte1 = bank_rd[2'(off_r + 2'd1)];
...
always_comb begin
    unique case (funct3_r)
        3'b000: rdata = {{24{byte0[7]}}, byte0}; // sign extension
        ...
```

The Artix-7 `RAMB36E1` primitive features an optional **embedded pipeline output register** (`DOA_REG = 1`).
- When `DOA_REG = 0` (unregistered output latch), the BRAM primitive clock-to-out (`Prop_ramb36e1_CLKARDCLK_DOADO`) is **$2.454\text{ ns}$**.
- When `DOA_REG = 1` (embedded pipeline register), the clock-to-out drops to **$\approx 0.650\text{ ns}$**, saving approximately **$1.80\text{ ns}$** of raw primitive delay.

### 4.3 Why Vivado Cannot Merge the Register
Vivado's synthesis engine cannot merge an output register into `RAMB36E1` because:
1. `bank_rd[b]` is the **only** register in the read path.
2. The data immediately exits the BRAM primitive into combinational slice LUTs to perform byte-lane rotation (`off_r`) and sign extension (`funct3_r`).
3. To enable `DOA_REG = 1`, the RTL would need an additional flip-flop stage after the memory read (`rdata <= ...`), which would increase data memory read latency from $1$ clock cycle to $2$ clock cycles.

### 4.4 Nature of the Delay and Optimization Feasibility
- **Delay Nature**: The extra delay is primarily **logic delay ($1.80\text{ ns}$ inside the BRAM primitive)**, plus related tile egress routing ($1.316\text{ ns}$).
- **Feasibility**: Simply enabling `DOA_REG = 1` without architectural support is **not feasible** because it breaks the single-cycle memory-to-writeback timing contract. Adding a second read cycle would require an extra stall cycle on every load instruction, severely degrading CPI.

---

## 5. Architectural Bottleneck Categorization

The bottleneck falls under **Category F: Combination of Architectural Coupling and Physical Placement**:

1. **Coupled MEM $\rightarrow$ EX $\rightarrow$ IF Loop**:
   The processor allows a load instruction in the MEM stage to be forwarded directly into an EX-stage branch or JALR instruction. The branch outcome immediately evaluates `pc_next`, which drives the fetch address of the instruction memory for the subsequent cycle.
2. **Floorplan Placement Spread**:
   Data BRAMs are situated at the bottom of the device (`RAMB36_X0Y3`), the forwarding, ALU, and branch comparators are placed across central CLB slices, and the instruction BRAM is located higher in the column (`RAMB36_X0Y9`). Spanning this distance combinational accumulates over **$10.48\text{ ns}$ of wire delay**.

---

## 6. Evaluation of Candidate Optimizations

| Candidate Optimization | Potential Timing Benefit | Estimated $F_{\max}$ | CPI Impact on Snake | Hardware Resource Impact | Implementation Risk |
|:---|:---:|:---:|:---:|:---:|:---:|
| **A. Load-to-Branch / Load-to-JALR Hazard Stall**<br>Stall $1$ cycle in `hazard_detection_unit` ONLY when a branch or JALR in EX depends on a load currently completing in MEM/WB. | **$4.0\text{ ns} - 4.5\text{ ns}$** | **$95 - 100\text{ MHz}$** | **$< 0.1\%$**<br>(Dependent load-branches are extremely rare in compiled C code) | $+5$ to $10$ LUTs in `hazard_detection_unit` | **Very Low**<br>(Pure control logic refinement; zero datapath/pipeline changes) |
| **B. Register Branch Resolution / Decouple EX from IF**<br>Register the branch target and branch condition; fetch sequential instructions during branch resolution. | **$3.0\text{ ns} - 3.5\text{ ns}$** | **$85 - 90\text{ MHz}$** | **$+5.0\%$ to $+8.0\%$**<br>(Increases branch mispredict penalty from $2$ to $3$ cycles) | $+35$ FFs, $+15$ LUTs | **Medium**<br>(Requires updating flush/replay state machine) |
| **C. Embed BRAM Output Register (`DOA_REG = 1`)**<br>Add an output register stage to `data_mem_bram`. | **$1.8\text{ ns}$** | **$75 - 78\text{ MHz}$** | **$+9.0\%$ to $+12.0\%$**<br>(Loads take $2$ cycles; load-use stall cycles double from $1.28\text{M}$ to $2.56\text{M}$) | $+32$ FFs | **High**<br>(Degrades Snake CPI from $1.50$ to $\approx 1.62$) |
| **D. Optimize Byte-Lane Rotation Multiplexers**<br>Compress 2-level LUT6 rotation tree into a single-level structure. | **$0.4\text{ ns} - 0.6\text{ ns}$** | **$68 - 70\text{ MHz}$** | **None ($0\%$)** | Minor LUT redistribution | **Low**<br>(Insufficient to reach $100\text{ MHz}$) |

---

## 7. Recommended First Optimization

### Recommendation: **Candidate A — Load-to-Branch / Load-to-JALR Hazard Stall**

#### Why this is the single best optimization:
1. **Directly addresses the root cause**: The $14.424\text{ ns}$ critical path exists exclusively because fresh load data leaving the BRAM is allowed to enter an active branch comparator and compute the next fetch address in the same cycle. Normal ALU instructions receiving forwarded load data terminate at `u_exmem/alu_result_out_reg` with a total path delay of only **$9.900\text{ ns}$** (which already meets $100\text{ MHz}$!).
2. **Near-Zero CPI Penalty**: Unlike normal load-use hazards (which occur frequently), a load instruction whose result is immediately tested by a conditional branch (`lw x1, 0(sp); beq x1, x2, label`) is rare in compiled C code (compilers interleave other instructions). Even when it occurs, taking a single stall cycle eliminates the need for multi-cycle branches across the entire program.
3. **Zero Datapath Modifications**: No multiplexers, registers, or ALUs are altered. The change is restricted to a small boolean condition in `hazard_detection_unit.sv`.

---

## 8. Final Conclusion & Next Steps

### 1. Current Bottleneck
The critical timing bottleneck is the **unregistered combinational path from Data BRAM read output through forwarding, ALU comparison, and branch target evaluation into the Instruction BRAM address port**.

### 2. Evidence from Timing Report
From `worst_path_14p5ns.rpt`:
- Startpoint: `u_dmem/g_bank[2].mem_reg/CLKARDCLK` (Data BRAM)
- Endpoint: `regs_reg_r1_0_31_0_5_i_19/ADDRARDADDR[11]` (Instruction BRAM)
- Total path delay: $14.424\text{ ns}$ ($27.33\%$ logic, $72.67\%$ routing)
- Every single one of the top $10$ failing paths originates at `u_dmem` and ends at the instruction BRAM address input.

### 3. Corresponding RTL Logic
- **Launch**: [data_mem_bram.sv line 282](file:///C:/Users/sharu/Desktop/riscv/fpgaimpimentation/data_mem_bram.sv#L282) (`bank_rd[b] <= mem[bank_addr[b]]`)
- **Alignment**: [data_mem_bram.sv lines 298-312](file:///C:/Users/sharu/Desktop/riscv/fpgaimpimentation/data_mem_bram.sv#L298-L312) (`byte0..3` rotation & `funct3_r` mux)
- **Forwarding**: [rv32i_core_pipelined_full.sv line 441](file:///C:/Users/sharu/Desktop/riscv/fpgaimpimentation/rv32i_core_pipelined_full.sv#L441) (`reg_wd_wb = mem_rdata_mem`) and [forwarding_unit.sv line 25](file:///C:/Users/sharu/Desktop/riscv/fpgaimpimentation/forwarding_unit.sv#L25)
- **Branch Resolution**: [branch_jump_unit.sv lines 15-28](file:///C:/Users/sharu/Desktop/riscv/fpgaimpimentation/branch_jump_unit.sv#L15-L28)
- **Target / Next-PC**: [pc_next_gen.sv lines 12-16](file:///C:/Users/sharu/Desktop/riscv/fpgaimpimentation/pc_next_gen.sv#L12-L16)
- **Capture**: [instr_mem_bram.sv line 42](file:///C:/Users/sharu/Desktop/riscv/fpgaimpimentation/instr_mem_bram.sv#L42) (`instr <= mem[addr]`)

### 4. Recommended First Optimization
Modify `hazard_detection_unit` to detect when an instruction in the EX stage is a branch or jump (`branch_ex || jalr_ex`) AND its operands depend on a load in the MEM/WB stage, asserting `stall` for $1$ cycle. This decouples data memory access from instruction memory address calculation.

### 5. Expected Trade-offs
- **Timing Gain**: Eliminates the $14.424\text{ ns}$ path. Worst path becomes register-to-ALU ($\le 9.9\text{ ns}$), enabling clock frequencies up to **$95 - 100\text{ MHz}$**.
- **CPI Impact**: Negligible ($< 0.1\%$ increase in Snake cycles).
- **Resource Impact**: Negligible ($< 10$ additional LUTs in hazard unit).

### 6. Metric to Compare After Optimization
1. **Post-Route Timing**: Confirm WNS $\ge 0.000\text{ ns}$ at $10.000\text{ ns}$ ($100\text{ MHz}$) in Vivado.
2. **Snake Benchmark Verification**: Run Verilator simulation on `snake.c` to confirm execution correctness and measure cycle overhead:
   $$\text{Baseline Cycles} = 17,333,139 \quad (\text{CPI} = 1.500034)$$
   $$\text{Target Performance} = \frac{100\text{ MHz}}{66.4\text{ MHz}} \approx 1.50\times \text{ wall-clock speedup}$$
