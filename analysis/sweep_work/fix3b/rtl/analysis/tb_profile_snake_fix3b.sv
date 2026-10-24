`timescale 1ns/1ps

module tb_profile_snake_fix3b;
    localparam logic [31:0] CONSOLE   = 32'hFFFF_FFF4;
    localparam logic [31:0] EXITREG   = 32'hFFFF_FFF8;
    localparam logic [31:0] FRAMESYNC = 32'hFFFF_FFFC;

    logic clk = 0, rst_n = 0;
    logic [15:0] led_out;

    rv32i_core_pipelined_full dut (
        .clk     (clk),
        .rst_n   (rst_n),
        .led_out (led_out)
    );

    always #5 clk = ~clk;

    longint cycles = 0, retired = 0, lu_stalls = 0;
    longint lu_dist1 = 0, lu_dist2 = 0;
    longint lu_feed_branch_dist1 = 0, lu_feed_branch_dist2 = 0;
    longint hw_mem_redirects = 0, hw_id_jal_redirects = 0;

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

    longint jalr_return = 0;
    longint jalr_other  = 0;

    longint cond_total = 0;
    longint cond_taken_total = 0;
    longint cond_taken_backward = 0;
    longint cond_taken_forward = 0;
    longint cond_taken_backward_tight = 0;

    longint pred_nt_correct = 0;
    longint pred_at_correct = 0;
    longint pred_btfnt_correct = 0;

    // Top conditional branch tracking
    logic [31:0] pc_table[0:1023];
    longint      pc_exec[0:1023];
    longint      pc_taken_cnt[0:1023];
    int          pc_dir[0:1023];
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
            num_unique_pcs++;
            return num_unique_pcs - 1;
        end
        return -1;
    endfunction

    // Pipeline tracking signals
    logic        v_id = 0, v_ex = 0, v_mem = 0, v_wb = 0;
    logic [31:0] pc_ex, pc_mem, pc_wb;
    logic [31:0] instr_ex, instr_mem, instr_wb;
    logic        is_branch_ex, is_branch_mem, is_branch_wb;
    logic        is_jal_ex, is_jal_mem, is_jal_wb;
    logic        is_jalr_ex, is_jalr_mem, is_jalr_wb;
    br_cat_e     bcat_ex, bcat_mem, bcat_wb;
    logic        is_taken_mem, is_taken_wb;
    logic        is_back_mem, is_back_wb;
    int          dist_inst_mem, dist_inst_wb;
    logic [4:0]  rs1_mem, rs1_wb;
    logic [4:0]  rd_mem_s, rd_wb_s;

    // JAL measurement
    longint jal_measure_step = 0;
    longint jal_pc_val = 0;
    longint jal_retire_cycle = 0;
    longint target_retire_cycle = 0;

    initial begin
        repeat (5) @(posedge clk);
        rst_n = 1;
    end

    always @(posedge clk) if (rst_n) begin
        cycles++;

        // Track load-use stalls
        if (dut.hazard_stall) begin
            lu_stalls++;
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

        // Hardware redirect counters
        if (dut.redirect_taken_mem) begin
            hw_mem_redirects++;
        end
        if (dut.jal_taken_id) begin
            hw_id_jal_redirects++;
        end

        // Stage: WB Retirement (profile ONLY retired, non-squashed instructions)
        if (v_wb) begin
            retired++;

            if (is_branch_wb) begin
                cond_total++;
                cat_count[bcat_wb]++;
                if (is_taken_wb) begin
                    cat_taken[bcat_wb]++;
                    cond_taken_total++;
                    if (is_back_wb) begin
                        cond_taken_backward++;
                        if (dist_inst_wb <= 8 && dist_inst_wb >= -8)
                            cond_taken_backward_tight++;
                    end else begin
                        cond_taken_forward++;
                    end
                end else begin
                    cat_nottaken[bcat_wb]++;
                end

                if (is_back_wb) cat_backward[bcat_wb]++;
                else            cat_forward[bcat_wb]++;

                // Predictors
                if (!is_taken_wb) pred_nt_correct++;
                if (is_taken_wb)  pred_at_correct++;
                if ((is_back_wb && is_taken_wb) || (!is_back_wb && !is_taken_wb))
                    pred_btfnt_correct++;

                // Top PC tracking
                begin
                    int pidx = get_pc_idx(pc_wb);
                    if (pidx >= 0) begin
                        pc_exec[pidx]++;
                        if (is_taken_wb) pc_taken_cnt[pidx]++;
                        pc_dir[pidx] = is_back_wb ? 1 : 0;
                    end
                end
            end else if (is_jal_wb) begin
                cat_count[BR_JAL]++;
                cat_taken[BR_JAL]++;
                if (is_back_wb) cat_backward[BR_JAL]++;
                else            cat_forward[BR_JAL]++;

                if (jal_measure_step == 0) begin
                    jal_measure_step = 1;
                    jal_pc_val = pc_wb;
                    jal_retire_cycle = cycles;
                    $display("\n[EMPIRICAL JAL MEASUREMENT]");
                    $display("Cycle %0d: JAL instruction at PC 0x%08x retires in WB", cycles, pc_wb);
                end
            end else if (is_jalr_wb) begin
                cat_count[BR_JALR]++;
                cat_taken[BR_JALR]++;
                if (is_back_wb) cat_backward[BR_JALR]++;
                else            cat_forward[BR_JALR]++;

                if (rs1_wb == 5'd1 && rd_wb_s == 5'd0)
                    jalr_return++;
                else
                    jalr_other++;
            end

            if (jal_measure_step == 1 && !is_jal_wb) begin
                jal_measure_step = 2;
                target_retire_cycle = cycles;
                $display("Cycle %0d: Target instruction at PC 0x%08x retires in WB", cycles, pc_wb);
                $display("  -> Delta = %0d cycles from JAL retire to target retire", (cycles - jal_retire_cycle));
                $display("  -> Pipeline bubbles observed in WB: %0d cycles", (cycles - jal_retire_cycle - 1));
                $display("  -> Total penalty lost cycles = %0d\n", (cycles - jal_retire_cycle - 1));
            end
        end

        // Pipeline propagation
        v_wb          <= v_mem;
        pc_wb         <= pc_mem;
        instr_wb      <= instr_mem;
        is_branch_wb  <= is_branch_mem;
        is_jal_wb     <= is_jal_mem;
        is_jalr_wb    <= is_jalr_mem;
        bcat_wb       <= bcat_mem;
        is_taken_wb   <= is_taken_mem;
        is_back_wb    <= is_back_mem;
        dist_inst_wb  <= dist_inst_mem;
        rs1_wb        <= rs1_mem;
        rd_wb_s       <= rd_mem_s;

        if (dut.redirect_taken_mem) begin
            v_mem         <= 1'b0;
            v_ex          <= 1'b0;
            v_id          <= 1'b0;
            is_branch_mem <= 1'b0;
            is_jal_mem    <= 1'b0;
            is_jalr_mem   <= 1'b0;
        end else if (dut.jal_taken_id) begin
            // JAL in ID redirects! JAL proceeds into EX; wrong-path fetch in IF is squashed
            v_mem         <= v_ex;
            pc_mem        <= pc_ex;
            instr_mem     <= instr_ex;
            is_branch_mem <= is_branch_ex;
            is_jal_mem    <= is_jal_ex;
            is_jalr_mem   <= is_jalr_ex;
            bcat_mem      <= bcat_ex;
            is_taken_mem  <= (dut.pc_src_ex != 2'b00);
            is_back_mem   <= (signed'(dut.pc_target_ex) < signed'(pc_ex));
            dist_inst_mem <= signed'(dut.pc_target_ex - pc_ex) / 4;
            rs1_mem       <= dut.rs1_ex;
            rd_mem_s      <= dut.rd_ex;

            v_ex          <= v_id;
            pc_ex         <= dut.pc_id;
            instr_ex      <= dut.instr_id;
            is_branch_ex  <= 1'b0;
            is_jal_ex     <= 1'b1;
            is_jalr_ex    <= 1'b0;
            bcat_ex       <= BR_JAL;

            v_id          <= 1'b0; // squashed wrong-path in IF
        end else if (dut.hazard_stall) begin
            v_mem         <= v_ex;
            pc_mem        <= pc_ex;
            instr_mem     <= instr_ex;
            is_branch_mem <= is_branch_ex;
            is_jal_mem    <= is_jal_ex;
            is_jalr_mem   <= is_jalr_ex;
            bcat_mem      <= bcat_ex;
            is_taken_mem  <= (dut.pc_src_ex != 2'b00);
            is_back_mem   <= (is_jal_ex) ? (signed'(dut.jal_target_id) < signed'(pc_ex)) : (signed'(dut.pc_target_ex) < signed'(pc_ex));
            dist_inst_mem <= (is_jal_ex) ? signed'(dut.jal_target_id - pc_ex) / 4 : signed'(dut.pc_target_ex - pc_ex) / 4;
            rs1_mem       <= dut.rs1_ex;
            rd_mem_s      <= dut.rd_ex;

            v_ex          <= 1'b0;
            v_id          <= v_id;
        end else begin
            v_mem         <= v_ex;
            pc_mem        <= pc_ex;
            instr_mem     <= instr_ex;
            is_branch_mem <= is_branch_ex;
            is_jal_mem    <= is_jal_ex;
            is_jalr_mem   <= is_jalr_ex;
            bcat_mem      <= bcat_ex;
            is_taken_mem  <= (dut.pc_src_ex != 2'b00);
            is_back_mem   <= (is_jal_ex) ? (signed'(dut.jal_target_id) < signed'(pc_ex)) : (signed'(dut.pc_target_ex) < signed'(pc_ex));
            dist_inst_mem <= (is_jal_ex) ? signed'(dut.jal_target_id - pc_ex) / 4 : signed'(dut.pc_target_ex - pc_ex) / 4;
            rs1_mem       <= dut.rs1_ex;
            rd_mem_s      <= dut.rd_ex;

            v_ex          <= v_id;
            pc_ex         <= dut.pc_id;
            instr_ex      <= dut.instr_id;
            is_branch_ex  <= dut.branch_id;
            is_jal_ex     <= (dut.opcode_id == 7'b1101111);
            is_jalr_ex    <= (dut.opcode_id == 7'b1100111);
            case (dut.funct3_id)
                3'b000: bcat_ex <= BR_BEQ;
                3'b001: bcat_ex <= BR_BNE;
                3'b100: bcat_ex <= BR_BLT;
                3'b101: bcat_ex <= BR_BGE;
                3'b110: bcat_ex <= BR_BLTU;
                3'b111: bcat_ex <= BR_BGEU;
                default: bcat_ex <= BR_BEQ;
            endcase

            v_id          <= 1'b1;
        end

        // Console and exit handling
        if (dut.mem_we_mem && dut.alu_result_mem == CONSOLE)
            $write("%c", dut.store_data_mem[7:0]);

        if (dut.mem_we_mem && dut.alu_result_mem == EXITREG) begin
            longint total_count = 0, total_taken = 0, total_nottaken = 0;
            longint total_forward = 0, total_backward = 0, total_lost_cycles = 0;

            $display("\n==========================================================================");
            $display("                    RECONCILED FIX 3B BRANCH PROFILE                      ");
            $display("==========================================================================");
            $display("%-8s | %10s | %10s | %10s | %10s | %10s | %12s",
                     "Category", "Count", "Taken", "Not Taken", "Forward", "Backward", "Lost Cycles");
            $display("--------------------------------------------------------------------------");

            for (int c = 0; c < BR_NUM_CATS; c++) begin
                string name;
                int penalty;
                penalty = (c == BR_JAL) ? 1 : 3;
                case (c)
                    BR_BEQ:  name = "BEQ";
                    BR_BNE:  name = "BNE";
                    BR_BLT:  name = "BLT";
                    BR_BGE:  name = "BGE";
                    BR_BLTU: name = "BLTU";
                    BR_BGEU: name = "BGEU";
                    BR_JAL:  name = "JAL";
                    BR_JALR: name = "JALR";
                endcase
                $display("%-8s | %10d | %10d | %10d | %10d | %10d | %12d",
                         name, cat_count[c], cat_taken[c], cat_nottaken[c],
                         cat_forward[c], cat_backward[c], cat_taken[c] * penalty);
                total_count       += cat_count[c];
                total_taken       += cat_taken[c];
                total_nottaken    += cat_nottaken[c];
                total_forward     += cat_forward[c];
                total_backward    += cat_backward[c];
                total_lost_cycles += cat_taken[c] * penalty;
            end
            $display("--------------------------------------------------------------------------");
            $display("%-8s | %10d | %10d | %10d | %10d | %10d | %12d",
                     "TOTAL", total_count, total_taken, total_nottaken,
                     total_forward, total_backward, total_lost_cycles);
            $display("==========================================================================");

            $display("\nHARDWARE COUNTER RECONCILIATION:");
            $display("Hardware EX/MEM Redirects : %0d", hw_mem_redirects);
            $display("Hardware ID JAL Redirects : %0d", hw_id_jal_redirects);
            $display("Total Hardware Redirects  : %0d", hw_mem_redirects + hw_id_jal_redirects);
            $display("Profile Taken Sum         : %0d", total_taken);
            $display("Discrepancy (Taken)       : %0d", total_taken - (hw_mem_redirects + hw_id_jal_redirects));
            $display("Hardware Lost Cycles      : %0d (%0d*3 + %0d*1)",
                     hw_mem_redirects * 3 + hw_id_jal_redirects * 1, hw_mem_redirects, hw_id_jal_redirects);
            $display("Profile Lost Cycles       : %0d", total_lost_cycles);
            $display("Discrepancy (Lost Cycles) : %0d", total_lost_cycles - (hw_mem_redirects * 3 + hw_id_jal_redirects * 1));
            $display("Retired Instructions      : %0d", retired);
            $display("Load-Use Stalls           : %0d (dist1=%0d, dist2=%0d)", lu_stalls, lu_dist1, lu_dist2);
            $display("Total Cycles              : %0d", cycles);
            $display("Effective CPI             : %f", real'(cycles) / real'(retired));
            $display("Reconciliation Arithmetic : %0d (ret) + %0d (lost) + %0d (lu) + 4 (drain) = %0d (actual = %0d, gap = %0d)",
                     retired, total_lost_cycles, lu_stalls,
                     retired + total_lost_cycles + lu_stalls + 4,
                     cycles, cycles - (retired + total_lost_cycles + lu_stalls + 4));
            $display("==========================================================================\n");

            $finish;
        end
        if (cycles >= 200_000_000) begin $display("TIMEOUT"); $finish; end
    end
endmodule
