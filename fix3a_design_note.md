# Fix 3A Design Note: Dedicated Branch Comparator

## 1. Motivation & Problem Statement

In **Fix 2 (`fix2-registered-load-forwarding`)**, the critical path originating from `u_dmem` BRAM was eliminated, reducing the 100 MHz failing endpoints from 36 to just 5.
However, timing closure at 100 MHz (10.0 ns) and 83.3 MHz (12.0 ns) was not met. Post-route timing analysis identified the new worst path:
```text
Source:      u_exmem/rd_f_out_reg[2]/C
Destination: redirect_taken_mem_reg/D
Slack:       -2.620 ns (at 10.0 ns constraint)
Data Delay:  12.492 ns (Logic: 2.410 ns [19.3%], Route: 10.082 ns [80.7%])
Levels:      12 (LUT3=2, LUT4=1, LUT5=3, LUT6=6)
```

### Analysis of the 12-Level Path:
Currently, conditional branch resolution (`pc_src_ex`) is serialized behind the main ALU:
1. EX forwarding unit detects hazard with MEM stage (`rd_mem == rs2_ex`).
2. Forwarding multiplexer selects `rd2_fwd`.
3. Operand multiplexer `u_muxes` selects `alu_b_ex = alu_src ? imm_ext : rd2_fwd`.
4. Main ALU performs subtraction / SLT / SLTU through a 32-bit adder carry chain.
5. Main ALU passes through the 16-to-1 operation result multiplexer (`result[0]`).
6. Main ALU passes through a 32-bit zero-detection NOR tree (`zero = (result == 0)`).
7. `branch_jump_unit` takes `alu_zero` and `alu_result_lt = alu_result_ex[0]`, multiplexes with `funct3_ex` to produce `taken`, and produces `pc_src_ex[0]`.
8. `redirect_taken_ex = (pc_src_ex != 2'b00)` drives `redirect_taken_mem_reg/D`.

All 12 logic levels sit on the combinational path from the forwarding multiplexer to `redirect_taken_mem_reg/D`.

---

## 2. Proposed Architectural Modification (Fix 3A)

Fix 3A removes the main ALU from the branch condition path by placing a **dedicated branch comparator** directly inside `branch_jump_unit.sv`.

### Signals Changed:
1. **`branch_jump_unit.sv` Port Interface**:
   - **Removed inputs**:
     - `input logic alu_zero`
     - `input logic alu_result_lt`
   - **Added input**:
     - `input logic [31:0] rs2_val` (forwarded second operand, `rd2_fwd`)
   - `rs1_val` (`rd1_fwd`) was already connected for JALR target computation and is reused for branch operand A.
2. **`rv32i_core_pipelined_full.sv` Instantiation**:
   - Connects `.rs1_val(rd1_fwd)` and `.rs2_val(rd2_fwd)` directly to `u_bju`.
   - Removes `.alu_zero(alu_zero_ex)` and `.alu_result_lt(alu_result_ex[0])` from `u_bju`.

### Dedicated Comparator Logic:
Inside `branch_jump_unit.sv`, three dedicated comparisons are computed directly in parallel with the main ALU:
```systemverilog
logic eq, lt_s, lt_u;

assign eq   = (rs1_val == rs2_val);
assign lt_s = ($signed(rs1_val) < $signed(rs2_val));
assign lt_u = (rs1_val < rs2_val);

always_comb begin
    unique case (funct3)
        3'b000:  taken = eq;        // BEQ
        3'b001:  taken = ~eq;       // BNE
        3'b100:  taken = lt_s;      // BLT
        3'b101:  taken = ~lt_s;     // BGE
        3'b110:  taken = lt_u;      // BLTU
        3'b111:  taken = ~lt_u;     // BGEU
        default: taken = 1'b0;
    endcase
end
```

### Path Shortening Effect:
- The equality comparator `(rs1_val == rs2_val)` synthesizes into 2 LUT levels (wide XOR6 + AND6).
- The less-than comparators synthesize into a dedicated carry chain directly off `rd1_fwd` and `rd2_fwd`.
- Bypasses `operand_muxes` (`alu_a_src`, `alu_src`).
- Bypasses `alu_ctrl` decoding and ALU function multiplexing.
- Bypasses 32-bit ALU zero detection tree.
- Expected logic level reduction: from 12 levels down to ~5–6 levels.

---

## 3. What Stays Unchanged

- **Pipeline Registers**: IF/ID, ID/EX, EX/MEM, MEM/WB registers remain completely unchanged.
- **Branch Penalty**: Redirect remains registered in MEM stage (`redirect_taken_mem`); taken penalty is unchanged at **3 cycles**.
- **Hazard & Stall Logic**: Load-use hazard detection, distance-1 (2 cycles) and distance-2 (1 cycle) stalls remain completely unchanged.
- **BRAM Configuration**: `instr_mem_bram` and `data_mem_bram` configs and byte-write banks remain untouched.
- **XDC Constraints**: Target periods (10.0, 11.0, 12.0, 14.5 ns) and clock definitions remain untouched.
- **ALU Logic**: `alu.sv` remains unchanged and continues to compute arithmetic/logical results and SLT/SLTU for integer instructions.

---

## 4. Expected Effect on Execution & Performance

- **Architectural Trace**: 100% bit-for-bit identical to baseline and Fix 2.
- **Clock Cycles on `snake.c`**: **Exactly 21,194,198 cycles** (CPI = 1.834176).
- **Retired Instructions**: **11,555,161**.
- **Score on `snake.c`**: Score 56 in 700 moves.
- **Target Frequency Impact**: Significant reduction in setup time to `redirect_taken_mem_reg/D`, moving the core closer to or meeting 100 MHz.
