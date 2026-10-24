module branch_jump_unit (
    input  logic [31:0] pc_current, imm_ext, rs1_val, rs2_val,
    input  logic        branch, jump, jalr,
    input  logic [2:0]  funct3,
    output logic [31:0] pc_target,
    output logic [1:0]  pc_src
);
    logic taken;
    logic [31:0] jalr_target, pcrel_target;
    logic eq, lt_s, lt_u;

    assign jalr_target  = (rs1_val + imm_ext) & 32'hFFFF_FFFE;
    assign pcrel_target = pc_current + imm_ext;
    assign pc_target    = jalr ? jalr_target : pcrel_target;

    // Dedicated branch comparators computed in parallel with main ALU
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

    always_comb begin
        if (jump)                  pc_src = 2'b10;
        else if (branch && taken)  pc_src = 2'b01;
        else                       pc_src = 2'b00;
    end
endmodule
