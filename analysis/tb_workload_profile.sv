`timescale 1ns/1ps

module tb_workload_profile;
    parameter string WORKLOAD_NAME = "workload";
    parameter string VARIANT_NAME  = "variant";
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

    longint cycles = 0;
    longint retired = 0;
    longint lu_stalls = 0;

    longint br_taken = 0;
    longint br_nottaken = 0;
    longint jal_taken = 0;
    longint jalr_taken = 0;

    longint hw_redirects_ex = 0;
    longint hw_redirects_mem = 0;
    longint hw_redirects_id_jal = 0;

    // Output capture & checksum
    int output_chars = 0;
    logic [31:0] crc32 = 32'hFFFF_FFFF;

    function automatic logic [31:0] update_crc(logic [31:0] crc, logic [7:0] b);
        logic [31:0] c;
        c = crc ^ {24'b0, b};
        for (int i = 0; i < 8; i++) begin
            if (c[0])
                c = (c >> 1) ^ 32'hEDB88320;
            else
                c = c >> 1;
        end
        return c;
    endfunction

    // Pipeline tracking signals
    logic        v_id = 0, v_ex = 0, v_mem = 0, v_wb = 0;
    logic [31:0] pc_ex = 0, pc_mem = 0, pc_wb = 0;
    logic [31:0] instr_ex = 0, instr_mem = 0, instr_wb = 0;
    logic        is_branch_ex = 0, is_branch_mem = 0, is_branch_wb = 0;
    logic        is_jal_ex = 0, is_jal_mem = 0, is_jal_wb = 0;
    logic        is_jalr_ex = 0, is_jalr_mem = 0, is_jalr_wb = 0;
    logic        is_taken_mem = 0, is_taken_wb = 0;

    initial begin
        repeat (5) @(posedge clk);
        rst_n = 1;
    end

    always @(posedge clk) if (rst_n) begin
        cycles++;

        // Track load-use stalls
        if (dut.hazard_stall) begin
            lu_stalls++;
        end

        // WB Retirement
        if (v_wb) begin
            retired++;
            if (is_branch_wb) begin
                if (is_taken_wb) br_taken++;
                else             br_nottaken++;
            end else if (is_jal_wb) begin
                jal_taken++;
            end else if (is_jalr_wb) begin
                jalr_taken++;
            end
        end

        // Pipeline propagation
        v_wb         <= v_mem;
        pc_wb        <= pc_mem;
        instr_wb     <= instr_mem;
        is_branch_wb <= is_branch_mem;
        is_jal_wb    <= is_jal_mem;
        is_jalr_wb   <= is_jalr_mem;
        is_taken_wb  <= is_taken_mem;

`ifdef FIX3B
        // Fix 3B / Fix 3B': JAL redirect in ID, Branch/JALR redirect in MEM
        if (dut.redirect_taken_mem) begin
            hw_redirects_mem++;
            v_mem         <= 1'b0;
            v_ex          <= 1'b0;
            v_id          <= 1'b0;
            is_branch_mem <= 1'b0;
            is_jal_mem    <= 1'b0;
            is_jalr_mem   <= 1'b0;
        end else if (dut.jal_taken_id) begin
            hw_redirects_id_jal++;
            v_mem         <= v_ex;
            pc_mem        <= pc_ex;
            instr_mem     <= instr_ex;
            is_branch_mem <= is_branch_ex;
            is_jal_mem    <= is_jal_ex;
            is_jalr_mem   <= is_jalr_ex;
            is_taken_mem  <= (dut.pc_src_ex != 2'b00);

            v_ex          <= v_id;
            pc_ex         <= dut.pc_id;
            instr_ex      <= dut.instr_id;
            is_branch_ex  <= 1'b0;
            is_jal_ex     <= 1'b1;
            is_jalr_ex    <= 1'b0;

            v_id          <= 1'b0;
        end else if (dut.hazard_stall) begin
            v_mem         <= v_ex;
            pc_mem        <= pc_ex;
            instr_mem     <= instr_ex;
            is_branch_mem <= is_branch_ex;
            is_jal_mem    <= is_jal_ex;
            is_jalr_mem   <= is_jalr_ex;
            is_taken_mem  <= (dut.pc_src_ex != 2'b00);

            v_ex          <= 1'b0;
            v_id          <= v_id;
        end else begin
            v_mem         <= v_ex;
            pc_mem        <= pc_ex;
            instr_mem     <= instr_ex;
            is_branch_mem <= is_branch_ex;
            is_jal_mem    <= is_jal_ex;
            is_jalr_mem   <= is_jalr_ex;
            is_taken_mem  <= (dut.pc_src_ex != 2'b00);

            v_ex          <= v_id;
            pc_ex         <= dut.pc_id;
            instr_ex      <= dut.instr_id;
            is_branch_ex  <= dut.branch_id;
            is_jal_ex     <= dut.jump_id && !dut.jalr_id;
            is_jalr_ex    <= dut.jalr_id;

            v_id          <= 1'b1;
        end
`elsif FIX2
        // Fix 1, Fix 2, Fix 3A: all redirects in MEM stage
        if (dut.redirect_taken_mem) begin
            hw_redirects_mem++;
            v_mem         <= 1'b0;
            v_ex          <= 1'b0;
            v_id          <= 1'b0;
            is_branch_mem <= 1'b0;
            is_jal_mem    <= 1'b0;
            is_jalr_mem   <= 1'b0;
        end else if (dut.hazard_stall) begin
            v_mem         <= v_ex;
            pc_mem        <= pc_ex;
            instr_mem     <= instr_ex;
            is_branch_mem <= is_branch_ex;
            is_jal_mem    <= is_jal_ex;
            is_jalr_mem   <= is_jalr_ex;
            is_taken_mem  <= (dut.pc_src_ex != 2'b00);

            v_ex          <= 1'b0;
            v_id          <= v_id;
        end else begin
            v_mem         <= v_ex;
            pc_mem        <= pc_ex;
            instr_mem     <= instr_ex;
            is_branch_mem <= is_branch_ex;
            is_jal_mem    <= is_jal_ex;
            is_jalr_mem   <= is_jalr_ex;
            is_taken_mem  <= (dut.pc_src_ex != 2'b00);

            v_ex          <= v_id;
            pc_ex         <= dut.pc_id;
            instr_ex      <= dut.instr_id;
            is_branch_ex  <= dut.branch_id;
            is_jal_ex     <= dut.jump_id && !dut.jalr_id;
            is_jalr_ex    <= dut.jalr_id;

            v_id          <= 1'b1;
        end
`else
        // Baseline: all redirects in EX stage
        if (dut.if_id_flush) begin
            hw_redirects_ex++;
            v_mem         <= v_ex;
            pc_mem        <= pc_ex;
            instr_mem     <= instr_ex;
            is_branch_mem <= is_branch_ex;
            is_jal_mem    <= is_jal_ex;
            is_jalr_mem   <= is_jalr_ex;
            is_taken_mem  <= (dut.pc_src_ex != 2'b00);

            v_ex          <= 1'b0;
            v_id          <= 1'b0;
        end else if (dut.hazard_stall) begin
            v_mem         <= v_ex;
            pc_mem        <= pc_ex;
            instr_mem     <= instr_ex;
            is_branch_mem <= is_branch_ex;
            is_jal_mem    <= is_jal_ex;
            is_jalr_mem   <= is_jalr_ex;
            is_taken_mem  <= (dut.pc_src_ex != 2'b00);

            v_ex          <= 1'b0;
            v_id          <= v_id;
        end else begin
            v_mem         <= v_ex;
            pc_mem        <= pc_ex;
            instr_mem     <= instr_ex;
            is_branch_mem <= is_branch_ex;
            is_jal_mem    <= is_jal_ex;
            is_jalr_mem   <= is_jalr_ex;
            is_taken_mem  <= (dut.pc_src_ex != 2'b00);

            v_ex          <= v_id;
            pc_ex         <= dut.pc_id;
            instr_ex      <= dut.instr_id;
            is_branch_ex  <= dut.branch_id;
            is_jal_ex     <= dut.jump_id && !dut.jalr_id;
            is_jalr_ex    <= dut.jalr_id;

            v_id          <= 1'b1;
        end
`endif

        // Console output capture
        if (dut.mem_we_mem && dut.alu_result_mem == CONSOLE) begin
            logic [7:0] ch = dut.store_data_mem[7:0];
            $write("%c", ch);
            output_chars++;
            crc32 = update_crc(crc32, ch);
        end

        // Termination at EXIT store
        if (dut.mem_we_mem && dut.alu_result_mem == EXITREG) begin
            longint br_jalr_penalty_per_event;
            longint jal_penalty_per_event;
            longint br_jalr_lost;
            longint jal_lost;
            longint total_lost;
            longint startup_term;
            longint reconciled_cycles;
            longint gap;
            real    cpi;

`ifdef FIX3B
            br_jalr_penalty_per_event = 3;
            jal_penalty_per_event     = 1;
`elsif FIX2
            br_jalr_penalty_per_event = 3;
            jal_penalty_per_event     = 3;
`else
            br_jalr_penalty_per_event = 2;
            jal_penalty_per_event     = 2;
`endif

            br_jalr_lost = (br_taken + jalr_taken) * br_jalr_penalty_per_event;
            jal_lost     = jal_taken * jal_penalty_per_event;
            total_lost   = br_jalr_lost + jal_lost;
            startup_term = 4; // Derived 4-cycle pipeline fill
            reconciled_cycles = retired + total_lost + lu_stalls + startup_term;
            gap = cycles - reconciled_cycles;
            cpi = real'(cycles) / real'(retired);

            $display("\n========================================================");
            $display("WORKLOAD PROFILING REPORT: %s | %s", WORKLOAD_NAME, VARIANT_NAME);
            $display("========================================================");
            $display("Exit Code                : %0d", dut.store_data_mem);
            $display("Console Output Characters: %0d", output_chars);
            $display("Output Checksum (CRC32)  : 0x%08x", ~crc32);
            $display("Retired Instructions     : %0d", retired);
            $display("Total Cycles             : %0d", cycles);
            $display("Effective CPI            : %0.6f", cpi);
            $display("Load-Use Stall Cycles    : %0d", lu_stalls);
            $display("Branch/JALR Taken Events : %0d (lost %0d cycles, penalty=%0d)",
                     br_taken + jalr_taken, br_jalr_lost, br_jalr_penalty_per_event);
            $display("  -> Conditional Taken   : %0d (Untaken: %0d)", br_taken, br_nottaken);
            $display("  -> JALR Taken          : %0d", jalr_taken);
            $display("JAL Taken Events         : %0d (lost %0d cycles, penalty=%0d)",
                     jal_taken, jal_lost, jal_penalty_per_event);
            $display("Total Control Lost Cycles: %0d", total_lost);
            $display("Derived Startup Term     : %0d cycles", startup_term);
            $display("Reconciled Cycles        : %0d", reconciled_cycles);
            $display("Reconciliation Gap       : %0d", gap);
            $display("========================================================");
            $display("CSV_ROW:%s,%s,%0d,%0d,%0.6f,%0d,%0d,%0d,%0d,%0d,%0d,%0d,0x%08x",
                     WORKLOAD_NAME, VARIANT_NAME,
                     retired, cycles, cpi, lu_stalls,
                     br_taken + jalr_taken, br_jalr_lost,
                     jal_taken, jal_lost,
                     startup_term, gap, ~crc32);
            $display("========================================================\n");
            $finish;
        end

        if (cycles >= MAX_CYCLES) begin
            $display("TIMEOUT in tb_workload_profile");
            $finish;
        end
    end
endmodule
