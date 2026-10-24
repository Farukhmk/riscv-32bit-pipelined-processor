`timescale 1ns/1ps

module tb_hazard_test;
    localparam logic [31:0] CONSOLE   = 32'hFFFF_FFF4;
    localparam logic [31:0] EXITREG   = 32'hFFFF_FFF8;
    localparam longint MAX_CYCLES     = 100_000;

    logic clk = 0, rst_n = 0;
    logic [15:0] led_out;

    rv32i_core_pipelined_full dut (
        .clk     (clk),
        .rst_n   (rst_n),
        .led_out (led_out)
    );

    always #5 clk = ~clk;

    longint cycles = 0;

    initial begin
        repeat (5) @(posedge clk);
        rst_n = 1;
    end

    always @(posedge clk) if (rst_n) begin
        cycles++;

        if (dut.mem_we_mem && dut.alu_result_mem == EXITREG) begin
            int errors = dut.store_data_mem;
            int passed_mask = dut.u_rf.regs[26]; // s10 (x26) holds passed bitmask
            $display("\n========================================================");
            $display("              DIRECTED HAZARD TEST RESULTS              ");
            $display("========================================================");
            $display("Test 1  (load -> ALU dist 1)      : %s", (passed_mask & (1 << 0))  ? "PASS" : "FAIL");
            $display("Test 2  (load -> ALU dist 2)      : %s", (passed_mask & (1 << 1))  ? "PASS" : "FAIL");
            $display("Test 3  (load -> ALU dist 3)      : %s", (passed_mask & (1 << 2))  ? "PASS" : "FAIL");
            $display("Test 4  (load -> SW rs2 dist 1)   : %s", (passed_mask & (1 << 3))  ? "PASS" : "FAIL");
            $display("Test 5  (load -> SW rs2 dist 2)   : %s", (passed_mask & (1 << 4))  ? "PASS" : "FAIL");
            $display("Test 6  (load -> Branch dist 1)   : %s", (passed_mask & (1 << 5))  ? "PASS" : "FAIL");
            $display("Test 7  (load -> Branch dist 2)   : %s", (passed_mask & (1 << 6))  ? "PASS" : "FAIL");
            $display("Test 8  (load -> Branch dist 3)   : %s", (passed_mask & (1 << 7))  ? "PASS" : "FAIL");
            $display("Test 9  (load -> JALR rs1 dist 1) : %s", (passed_mask & (1 << 8))  ? "PASS" : "FAIL");
            $display("Test 10 (load -> JALR rs1 dist 2) : %s", (passed_mask & (1 << 9))  ? "PASS" : "FAIL");
            $display("Test 11 (Back-to-back ALU ops)    : %s", (passed_mask & (1 << 10)) ? "PASS" : "FAIL");
            $display("Test 12 (Branch after branch)     : %s", (passed_mask & (1 << 11)) ? "PASS" : "FAIL");
            $display("Test 13 (Shadow load squashed)    : %s", (passed_mask & (1 << 12)) ? "PASS" : "FAIL");
            $display("Test 14 (Shadow JAL squashed)     : %s", (passed_mask & (1 << 13)) ? "PASS" : "FAIL");
            $display("Test 15 (JAL after load-use stall): %s", (passed_mask & (1 << 14)) ? "PASS" : "FAIL");
            $display("Test 16 (Back-to-back JALs)       : %s", (passed_mask & (1 << 15)) ? "PASS" : "FAIL");
            $display("Test 17 (JAL rd=x0 and rd!=x0)    : %s", (passed_mask & (1 << 16)) ? "PASS" : "FAIL");
            $display("Test 18 (JAL to next instruction) : %s", (passed_mask & (1 << 17)) ? "PASS" : "FAIL");
            $display("Test 19 (BEQ taken -> JAL shadow) : %s", (passed_mask & (1 << 18)) ? "PASS" : "FAIL");
            $display("Test 20 (JALR taken -> JAL shadow): %s", (passed_mask & (1 << 19)) ? "PASS" : "FAIL");
            $display("Test 21 (BEQ untaken -> JAL)      : %s", (passed_mask & (1 << 20)) ? "PASS" : "FAIL");
            $display("Test 22 (BEQ taken -> dist2 JAL)  : %s", (passed_mask & (1 << 21)) ? "PASS" : "FAIL");
            $display("--------------------------------------------------------");
            $display("Total Errors : %0d", errors);
            $display("Overall Status: %s", (errors == 0 && passed_mask == 22'h3FFFFF) ? "ALL CHECKS PASSED" : "FAILED");
            $display("Cycles Elapsed: %0d", cycles);
            $display("========================================================\n");
            $finish;
        end

        if (cycles >= MAX_CYCLES) begin
            $display("TIMEOUT in tb_hazard_test");
            $finish;
        end
    end
endmodule
