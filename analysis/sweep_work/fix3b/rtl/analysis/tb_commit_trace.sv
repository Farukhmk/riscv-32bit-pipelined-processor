`timescale 1ns/1ps

module tb_commit_trace;
    parameter string TRACE_FILE = "commit_trace.log";
    parameter string REG_FILE   = "regfile.dump";
    parameter string MEM_FILE   = "dmem.dump";
    localparam logic [31:0] CONSOLE   = 32'hFFFF_FFF4;
    localparam logic [31:0] EXITREG   = 32'hFFFF_FFF8;
    localparam logic [31:0] FRAMESYNC = 32'hFFFF_FFFC;
    localparam longint MAX_CYCLES     = 200_000_000;

    logic clk = 0, rst_n = 0;
    logic [15:0] led_out;

    rv32i_core_pipelined_full dut (
        .clk     (clk),
        .rst_n   (rst_n),
        .led_out (led_out)
    );

    always #5 clk = ~clk;

    int trace_fd;
    longint cycles = 0, retired = 0;

    // Shadow pipeline registers
    logic v_id = 0, v_ex = 0, v_mem = 0, v_wb = 0;
    logic [31:0] pc_ex = 0, pc_mem = 0, pc_wb = 0;
    logic [31:0] instr_ex = 0, instr_mem = 0, instr_wb = 0;
    logic [4:0]  rd_mem_s = 0, rd_wb_s = 0;
    logic        is_store_mem = 0, is_store_wb = 0;
    logic [31:0] store_addr_mem = 0, store_addr_wb = 0;
    logic [31:0] store_data_wb = 0;

    initial begin
        trace_fd = $fopen(TRACE_FILE, "w");
        if (!trace_fd) begin
            $display("ERROR: could not open %s for writing", TRACE_FILE);
            $finish;
        end
        repeat (5) @(posedge clk);
        rst_n = 1;
    end

    always @(posedge clk) if (rst_n) begin
        cycles++;

        // Commit logging at WB retirement
        if (v_wb) begin
            retired++;
            if (is_store_wb) begin
                $fdisplay(trace_fd, "PC: %08x | Instr: %08x | rd: %02d = %08x (we=%0d) | store: %08x = %08x",
                          pc_wb, instr_wb,
                          dut.rd_wb, dut.reg_wd_wb, (dut.reg_we_wb && dut.rd_wb != 5'd0),
                          store_addr_wb, store_data_wb);
            end else begin
                $fdisplay(trace_fd, "PC: %08x | Instr: %08x | rd: %02d = %08x (we=%0d) | store: none",
                          pc_wb, instr_wb,
                          dut.rd_wb, dut.reg_wd_wb, (dut.reg_we_wb && dut.rd_wb != 5'd0));
            end
        end

        // Pipeline propagation
        v_wb          <= v_mem;
        pc_wb         <= pc_mem;
        instr_wb      <= instr_mem;
        rd_wb_s       <= rd_mem_s;
        is_store_wb   <= is_store_mem;
        store_addr_wb <= store_addr_mem;
        store_data_wb <= dut.store_data_mem;

`ifdef FIX3B
        // Fix 3B: JAL redirect is in ID stage (dut.jal_taken_id), branch/JALR in MEM stage (dut.redirect_taken_mem)
        if (dut.redirect_taken_mem) begin
            v_mem <= 1'b0; // squashed by ex_mem_bubble
            v_ex  <= 1'b0; // squashed by id_ex_bubble
            v_id  <= 1'b0; // squashed by if_id_flush
        end else if (dut.jal_taken_id) begin
            v_mem          <= v_ex;
            pc_mem         <= pc_ex;
            instr_mem      <= instr_ex;
            rd_mem_s       <= dut.rd_ex;
            is_store_mem   <= dut.mem_we_mem;
            store_addr_mem <= dut.alu_result_mem;

            v_ex           <= v_id; // JAL advances into EX!
            pc_ex          <= dut.pc_id;
            instr_ex       <= dut.instr_id;

            v_id           <= 1'b0; // one wrong-path instruction in IF squashed in ID
        end else if (dut.hazard_stall) begin
            v_mem          <= v_ex;
            pc_mem         <= pc_ex;
            instr_mem      <= instr_ex;
            rd_mem_s       <= dut.rd_ex;
            is_store_mem   <= dut.mem_we_mem;
            store_addr_mem <= dut.alu_result_mem;

            v_ex           <= 1'b0; // bubble inserted into EX
            v_id           <= v_id; // stalled in ID
        end else begin
            v_mem          <= v_ex;
            pc_mem         <= pc_ex;
            instr_mem      <= instr_ex;
            rd_mem_s       <= dut.rd_ex;
            is_store_mem   <= dut.mem_we_mem;
            store_addr_mem <= dut.alu_result_mem;

            v_ex           <= v_id;
            pc_ex          <= dut.pc_id;
            instr_ex       <= dut.instr_id;

            v_id           <= 1'b1;
        end
`elsif FIX2
        // Fix 2: branch redirect is in MEM stage (dut.redirect_taken_mem)
        if (dut.redirect_taken_mem) begin
            v_mem <= 1'b0; // squashed by ex_mem_bubble
            v_ex  <= 1'b0; // squashed by id_ex_bubble
            v_id  <= 1'b0; // squashed by if_id_flush
        end else if (dut.hazard_stall) begin
            v_mem          <= v_ex;
            pc_mem         <= pc_ex;
            instr_mem      <= instr_ex;
            rd_mem_s       <= dut.rd_ex;
            is_store_mem   <= dut.mem_we_mem;
            store_addr_mem <= dut.alu_result_mem;

            v_ex           <= 1'b0; // bubble inserted into EX
            v_id           <= v_id; // stalled in ID
        end else begin
            v_mem          <= v_ex;
            pc_mem         <= pc_ex;
            instr_mem      <= instr_ex;
            rd_mem_s       <= dut.rd_ex;
            is_store_mem   <= dut.mem_we_mem;
            store_addr_mem <= dut.alu_result_mem;

            v_ex           <= v_id;
            pc_ex          <= dut.pc_id;
            instr_ex       <= dut.instr_id;

            v_id           <= 1'b1;
        end
`else
        // Baseline: branch redirect is in EX stage (dut.if_id_flush)
        if (dut.if_id_flush) begin
            v_mem          <= v_ex;
            pc_mem         <= pc_ex;
            instr_mem      <= instr_ex;
            rd_mem_s       <= dut.rd_ex;
            is_store_mem   <= dut.mem_we_mem;
            store_addr_mem <= dut.alu_result_mem;

            v_ex           <= 1'b0; // squashed by id_ex_bubble
            v_id           <= 1'b0; // squashed by if_id_flush
        end else if (dut.hazard_stall) begin
            v_mem          <= v_ex;
            pc_mem         <= pc_ex;
            instr_mem      <= instr_ex;
            rd_mem_s       <= dut.rd_ex;
            is_store_mem   <= dut.mem_we_mem;
            store_addr_mem <= dut.alu_result_mem;

            v_ex           <= 1'b0; // bubble inserted into EX
            v_id           <= v_id; // stalled in ID
        end else begin
            v_mem          <= v_ex;
            pc_mem         <= pc_ex;
            instr_mem      <= instr_ex;
            rd_mem_s       <= dut.rd_ex;
            is_store_mem   <= dut.mem_we_mem;
            store_addr_mem <= dut.alu_result_mem;

            v_ex           <= v_id;
            pc_ex          <= dut.pc_id;
            instr_ex       <= dut.instr_id;

            v_id           <= 1'b1;
        end
`endif

        if (dut.mem_we_mem && dut.alu_result_mem == CONSOLE)
            $write("%c", dut.store_data_mem[7:0]);

        if (dut.mem_we_mem && dut.alu_result_mem == EXITREG) begin
            int rfd, mfd;
            $fclose(trace_fd);

            rfd = $fopen(REG_FILE, "w");
            if (rfd) begin
                for (int r = 0; r < 32; r++) begin
                    $fdisplay(rfd, "x%02d: %08x", r, dut.u_rf.regs[r]);
                end
                $fclose(rfd);
            end

            mfd = $fopen(MEM_FILE, "w");
            if (mfd) begin
                for (int w = 0; w < 1024; w++) begin
                    logic [31:0] wdata;
                    wdata = {dut.u_dmem.g_bank[3].mem[w],
                             dut.u_dmem.g_bank[2].mem[w],
                             dut.u_dmem.g_bank[1].mem[w],
                             dut.u_dmem.g_bank[0].mem[w]};
                    $fdisplay(mfd, "word[%04d] @ %08x: %08x", w, w*4, wdata);
                end
                $fclose(mfd);
            end

            $display("\n===============================");
            $display("COMMIT TRACE FINISHED");
            $display("EXIT code    : %0d", dut.store_data_mem);
            $display("Instructions : %0d", retired);
            $display("Cycles       : %0d", cycles);
            $display("Trace file   : %s", TRACE_FILE);
            $display("Regfile dump : %s", REG_FILE);
            $display("Memory dump  : %s", MEM_FILE);
            $display("===============================");
            $finish;
        end

        if (cycles >= MAX_CYCLES) begin
            $fclose(trace_fd);
            $display("TIMEOUT");
            $finish;
        end
    end
endmodule
