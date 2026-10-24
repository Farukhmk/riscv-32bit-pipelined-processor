`timescale 1ns/1ps

module tb_profile_snake;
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

    longint cycles = 0, retired = 0, lu_stalls = 0, taken_flushes = 0;
    longint loads = 0, stores = 0;
    logic v_id = 0, v_ex = 0, v_mem = 0, v_wb = 0;

    // Load-use stall breakdown
    longint lu_dist1 = 0, lu_dist2 = 0;
    longint lu_feed_branch_dist1 = 0, lu_feed_branch_dist2 = 0;

    // Branch categories
    typedef enum int {
        BR_BEQ = 0,
        BR_BNE,
        BR_BLT,
        BR_BGE,
        BR_BLTU,
        BR_BGEU,
        BR_JAL,
        BR_JALR,
        BR_NUM_CATS
    } br_cat_e;

    longint cat_count[BR_NUM_CATS];
    longint cat_taken[BR_NUM_CATS];
    longint cat_nottaken[BR_NUM_CATS];
    longint cat_forward[BR_NUM_CATS];
    longint cat_backward[BR_NUM_CATS];

    // JALR split
    longint jalr_return = 0;
    longint jalr_other  = 0;

    // Tight loops: conditional branch taken-backward with |target - pc| <= 32 bytes (<= 8 instructions)
    longint cond_taken_backward_tight = 0;
    longint cond_taken_backward_total = 0;
    longint cond_taken_forward_total  = 0;

    // Static predictor counts for conditional branches
    longint cond_total = 0;
    longint pred_nt_correct = 0;
    longint pred_at_correct = 0;
    longint pred_btfnt_correct = 0;

    // PC execution tracking for top branches
    // Map PC to execution count, taken count, etc.
    logic [31:0] pc_table[0:1023];
    longint      pc_exec[0:1023];
    longint      pc_taken_cnt[0:1023];
    int          pc_dir[0:1023]; // 0=forward, 1=backward
    int          pc_type[0:1023]; // funct3
    int          num_unique_pcs = 0;

    function int get_pc_idx(logic [31:0] pc);
        for (int i = 0; i < num_unique_pcs; i++) begin
            if (pc_table[i] == pc) return i;
        end
        if (num_unique_pcs < 1024) begin
            pc_table[num_unique_pcs] = pc;
            pc_exec[num_unique_pcs] = 0;
            pc_taken_cnt[num_unique_pcs] = 0;
            pc_dir[num_unique_pcs] = 0;
            pc_type[num_unique_pcs] = 0;
            num_unique_pcs++;
            return num_unique_pcs - 1;
        end
        return -1;
    endfunction

    initial begin
        repeat (5) @(posedge clk);
        rst_n = 1;
    end

    always @(posedge clk) if (rst_n) begin
        cycles++;

        // Track load-use stalls
        if (dut.hazard_stall) begin
            lu_stalls++;
            // Check whether stall is distance-1 (load in EX) or distance-2 (load in MEM)
            // A stall can only be caused by load in EX or load in MEM
            if ((dut.result_src_ex == 2'b01) && (dut.rd_ex != 5'd0) &&
                ((dut.rd_ex == dut.rs1_id) || (dut.rd_ex == dut.rs2_id))) begin
                lu_dist1++;
                if (dut.branch_id || (dut.opcode_id == 7'b1100111))
                    lu_feed_branch_dist1++;
            end else if ((dut.result_src_mem == 2'b01) && (dut.rd_mem != 5'd0) &&
                ((dut.rd_mem == dut.rs1_id) || (dut.rd_mem == dut.rs2_id))) begin
                lu_dist2++;
                if (dut.branch_id || (dut.opcode_id == 7'b1100111))
                    lu_feed_branch_dist2++;
            end
        end

        if (dut.if_id_flush) taken_flushes++;
        if (v_mem && dut.mem_we_mem) stores++;
        if (v_mem && dut.result_src_mem == 2'b01) loads++;
        if (v_wb) retired++;

        // Branch and Jump profiling in EX stage when instruction is valid
        if (v_ex) begin
            if (dut.branch_ex) begin
                br_cat_e bcat;
                logic is_taken;
                logic is_back;
                int dist_inst;
                int pidx;

                case (dut.funct3_ex)
                    3'b000: bcat = BR_BEQ;
                    3'b001: bcat = BR_BNE;
                    3'b100: bcat = BR_BLT;
                    3'b101: bcat = BR_BGE;
                    3'b110: bcat = BR_BLTU;
                    3'b111: bcat = BR_BGEU;
                    default: bcat = BR_BEQ;
                endcase

                is_taken = (dut.pc_src_ex == 2'b01);
                is_back  = (signed'(dut.pc_target_ex) < signed'(dut.pc_ex));
                dist_inst = signed'(dut.pc_target_ex - dut.pc_ex) / 4;

                cat_count[bcat]++;
                if (is_taken) cat_taken[bcat]++;
                else          cat_nottaken[bcat]++;

                if (is_back)  cat_backward[bcat]++;
                else          cat_forward[bcat]++;

                cond_total++;
                if (!is_taken) pred_nt_correct++;
                if (is_taken)  pred_at_correct++;
                if ((is_back && is_taken) || (!is_back && !is_taken))
                    pred_btfnt_correct++;

                if (is_taken) begin
                    if (is_back) begin
                        cond_taken_backward_total++;
                        if ((dut.pc_ex >= dut.pc_target_ex) && ((dut.pc_ex - dut.pc_target_ex) <= 32))
                            cond_taken_backward_tight++;
                    end else begin
                        cond_taken_forward_total++;
                    end
                end

                pidx = get_pc_idx(dut.pc_ex);
                if (pidx >= 0) begin
                    pc_exec[pidx]++;
                    if (is_taken) pc_taken_cnt[pidx]++;
                    pc_dir[pidx] = is_back ? 1 : 0;
                    pc_type[pidx] = int'(dut.funct3_ex);
                end
            end else if (dut.jump_ex) begin
                if (dut.jalr_ex) begin
                    cat_count[BR_JALR]++;
                    cat_taken[BR_JALR]++;
                    if (signed'(dut.pc_target_ex) < signed'(dut.pc_ex))
                        cat_backward[BR_JALR]++;
                    else
                        cat_forward[BR_JALR]++;

                    if (dut.rs1_ex == 5'd1 && dut.rd_ex == 5'd0)
                        jalr_return++;
                    else
                        jalr_other++;
                end else begin
                    cat_count[BR_JAL]++;
                    cat_taken[BR_JAL]++;
                    if (signed'(dut.pc_target_ex) < signed'(dut.pc_ex))
                        cat_backward[BR_JAL]++;
                    else
                        cat_forward[BR_JAL]++;
                end
            end
        end

        // Pipeline valid propagation
        v_wb  <= v_mem;
        v_mem <= (dut.if_id_flush) ? 1'b0 : v_ex;
        v_ex  <= (dut.hazard_stall || dut.if_id_flush) ? 1'b0 : v_id;
        v_id  <= dut.hazard_stall ? v_id : (dut.if_id_flush ? 1'b0 : 1'b1);

        if (dut.mem_we_mem && dut.alu_result_mem == CONSOLE)
            $write("%c", dut.store_data_mem[7:0]);

        if (dut.mem_we_mem && dut.alu_result_mem == EXITREG) begin
            $display("\n========================================================");
            $display("         FIX 2 PROFILING DATA COLLECTION COMPLETE        ");
            $display("========================================================");
            $display("EXIT code          : %0d", dut.store_data_mem);
            $display("Retired instrs     : %0d", retired);
            $display("Total clock cycles : %0d", cycles);
            $display("CPI                : %f", real'(cycles) / real'(retired));
            $display("Load-use stalls    : %0d", lu_stalls);
            $display("  - Distance 1     : %0d (feeds branch/jalr: %0d)", lu_dist1, lu_feed_branch_dist1);
            $display("  - Distance 2     : %0d (feeds branch/jalr: %0d)", lu_dist2, lu_feed_branch_dist2);
            $display("Taken br/jumps     : %0d (flushes)", taken_flushes);
            $display("Loads / Stores     : %0d / %0d", loads, stores);

            $display("\n--- BRANCH AND JUMP BREAKDOWN ---");
            $display("Category,Count,Taken,NotTaken,Forward,Backward,Redirects,Penalty,LostCycles");
            $display("BEQ,%0d,%0d,%0d,%0d,%0d,YES,3,%0d", cat_count[BR_BEQ], cat_taken[BR_BEQ], cat_nottaken[BR_BEQ], cat_forward[BR_BEQ], cat_backward[BR_BEQ], cat_taken[BR_BEQ]*3);
            $display("BNE,%0d,%0d,%0d,%0d,%0d,YES,3,%0d", cat_count[BR_BNE], cat_taken[BR_BNE], cat_nottaken[BR_BNE], cat_forward[BR_BNE], cat_backward[BR_BNE], cat_taken[BR_BNE]*3);
            $display("BLT,%0d,%0d,%0d,%0d,%0d,YES,3,%0d", cat_count[BR_BLT], cat_taken[BR_BLT], cat_nottaken[BR_BLT], cat_forward[BR_BLT], cat_backward[BR_BLT], cat_taken[BR_BLT]*3);
            $display("BGE,%0d,%0d,%0d,%0d,%0d,YES,3,%0d", cat_count[BR_BGE], cat_taken[BR_BGE], cat_nottaken[BR_BGE], cat_forward[BR_BGE], cat_backward[BR_BGE], cat_taken[BR_BGE]*3);
            $display("BLTU,%0d,%0d,%0d,%0d,%0d,YES,3,%0d", cat_count[BR_BLTU], cat_taken[BR_BLTU], cat_nottaken[BR_BLTU], cat_forward[BR_BLTU], cat_backward[BR_BLTU], cat_taken[BR_BLTU]*3);
            $display("BGEU,%0d,%0d,%0d,%0d,%0d,YES,3,%0d", cat_count[BR_BGEU], cat_taken[BR_BGEU], cat_nottaken[BR_BGEU], cat_forward[BR_BGEU], cat_backward[BR_BGEU], cat_taken[BR_BGEU]*3);
            $display("JAL,%0d,%0d,0,%0d,%0d,YES,3,%0d", cat_count[BR_JAL], cat_taken[BR_JAL], cat_forward[BR_JAL], cat_backward[BR_JAL], cat_taken[BR_JAL]*3);
            $display("JALR,%0d,%0d,0,%0d,%0d,YES,3,%0d", cat_count[BR_JALR], cat_taken[BR_JALR], cat_forward[BR_JALR], cat_backward[BR_JALR], cat_taken[BR_JALR]*3);

            $display("\n--- JALR SPLIT ---");
            $display("JALR Returns (rs1=ra, rd=x0) : %0d", jalr_return);
            $display("JALR Other (indirect calls)  : %0d", jalr_other);

            $display("\n--- LOOP AND DIRECTION METRICS ---");
            $display("Conditional branches total   : %0d", cond_total);
            $display("Conditional taken total      : %0d", cond_taken_backward_total + cond_taken_forward_total);
            $display("Conditional taken backward   : %0d", cond_taken_backward_total);
            $display("Conditional taken forward    : %0d", cond_taken_forward_total);
            $display("Fraction taken that are back : %f", real'(cond_taken_backward_total) / real'(cond_taken_backward_total + cond_taken_forward_total));
            $display("Tight loop taken back (<=8 instrs): %0d (fraction of taken-back: %f)",
                     cond_taken_backward_tight, real'(cond_taken_backward_tight)/real'(cond_taken_backward_total));

            $display("\n--- STATIC PREDICTOR ACCURACY (CONDITIONAL BRANCHES ONLY) ---");
            $display("Always Not-Taken   : %0d / %0d (%f%%)", pred_nt_correct, cond_total, 100.0 * real'(pred_nt_correct) / real'(cond_total));
            $display("Always Taken       : %0d / %0d (%f%%)", pred_at_correct, cond_total, 100.0 * real'(pred_at_correct) / real'(cond_total));
            $display("BTFNT (Back-T, Fwd-NT) : %0d / %0d (%f%%)", pred_btfnt_correct, cond_total, 100.0 * real'(pred_btfnt_correct) / real'(cond_total));

            $display("\n--- TOP CONDITIONAL BRANCH PCS ---");
            // Bubble sort top PCs
            begin
                longint tmp_c;
                logic [31:0] tmp_pc;
                int tmp_d;
                int tmp_t;
                for (int i = 0; i < num_unique_pcs - 1; i++) begin
                    for (int j = 0; j < num_unique_pcs - 1 - i; j++) begin
                        if (pc_exec[j] < pc_exec[j+1]) begin
                            tmp_c = pc_exec[j]; pc_exec[j] = pc_exec[j+1]; pc_exec[j+1] = tmp_c;
                            tmp_c = pc_taken_cnt[j]; pc_taken_cnt[j] = pc_taken_cnt[j+1]; pc_taken_cnt[j+1] = tmp_c;
                            tmp_pc = pc_table[j]; pc_table[j] = pc_table[j+1]; pc_table[j+1] = tmp_pc;
                            tmp_d = pc_dir[j]; pc_dir[j] = pc_dir[j+1]; pc_dir[j+1] = tmp_d;
                            tmp_t = pc_type[j]; pc_type[j] = pc_type[j+1]; pc_type[j+1] = tmp_t;
                        end
                    end
                end
            end

            for (int k = 0; k < 15 && k < num_unique_pcs; k++) begin
                $display("PC: 0x%08x | Exec: %0d | Taken: %0d (%5.1f%%) | Dir: %s | Funct3: %0d",
                         pc_table[k], pc_exec[k], pc_taken_cnt[k],
                         100.0 * real'(pc_taken_cnt[k]) / real'(pc_exec[k]),
                         pc_dir[k] ? "BACKWARD" : "FORWARD ",
                         pc_type[k]);
            end
            $display("========================================================\n");
            $finish;
        end

        if (cycles >= MAX_CYCLES) begin
            $display("TIMEOUT");
            $finish;
        end
    end
endmodule
