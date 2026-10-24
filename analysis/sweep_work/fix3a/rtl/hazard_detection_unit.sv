module hazard_detection_unit (
    input  logic [4:0] rs1_id, rs2_id,
    input  logic [4:0] rd_ex, rd_mem,
    input  logic [1:0] result_src_ex, result_src_mem,
    output logic       stall
);
    // Stall when a load is in EX (1st stall cycle for distance-1 consumers)
    // or when a load is in MEM (2nd stall cycle for distance-1, 1st stall cycle for distance-2)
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
