set SCRIPT_DIR [file normalize [file dirname [info script]]]
set RTL_DIR [file normalize "$SCRIPT_DIR/../.."]
set PERF_DIR "$SCRIPT_DIR/perf"

puts "=================================================="
puts "Vivado Fix 3A Performance & Timing Closure Flow"
puts "Target Device: xc7a100tcsg324-1"
puts "Top Module:    rv32i_core_pipelined_full"
puts "RTL Directory: $RTL_DIR"
puts "Perf Directory:$PERF_DIR"
puts "=================================================="

file mkdir $PERF_DIR
cd $PERF_DIR

# Copy hex files to PERF_DIR
set hex_files [glob -nocomplain -directory "$SCRIPT_DIR" "*.hex"]
foreach h $hex_files {
    file copy -force $h "$PERF_DIR/"
}

set rtl_files [list \
    "$RTL_DIR/alu.sv" \
    "$RTL_DIR/branch_jump_unit.sv" \
    "$RTL_DIR/control_unit.sv" \
    "$RTL_DIR/data_mem_bram.sv" \
    "$RTL_DIR/ex_mem_reg.sv" \
    "$RTL_DIR/forwarding_unit.sv" \
    "$RTL_DIR/gpio_leds.sv" \
    "$RTL_DIR/hazard_detection_unit.sv" \
    "$RTL_DIR/id_ex_reg.sv" \
    "$RTL_DIR/if_id_reg.sv" \
    "$RTL_DIR/imm_gen.sv" \
    "$RTL_DIR/instr_decode_fields.sv" \
    "$RTL_DIR/instr_mem_bram.sv" \
    "$RTL_DIR/mem_wb_reg.sv" \
    "$RTL_DIR/operand_muxes.sv" \
    "$RTL_DIR/pc_next_gen.sv" \
    "$RTL_DIR/pc_reg.sv" \
    "$RTL_DIR/reg_file.sv" \
    "$RTL_DIR/rv32i_core_pipelined_full.sv" \
]

proc generate_run_reports {out_dir target_period} {
    puts "Generating reports in $out_dir for period $target_period ns..."
    file mkdir $out_dir
    
    report_timing_summary -delay_type max -max_paths 10 -report_unconstrained -file "$out_dir/timing_summary.rpt"
    report_timing -max_paths 10 -path_type full -file "$out_dir/worst_path.rpt"
    report_timing -max_paths 50 -nworst 1 -unique_pins -delay_type max -file "$out_dir/top50.rpt"
    report_utilization -file "$out_dir/utilization.rpt"
    report_utilization -hierarchical -file "$out_dir/utilization_hier.rpt"
    report_power -file "$out_dir/power.rpt"
    
    set failing_paths [get_timing_paths -max_paths 2000 -slack_less_than 0 -nworst 1 -unique_pins -delay_type max]
    set num_failing [llength $failing_paths]
    puts "TOTAL_FAILING_ENDPOINTS: $num_failing"
    
    set csv_file [open "$out_dir/failing_paths_classified.csv" "w"]
    puts $csv_file "id,slack,datapath_delay,logic_delay,route_delay,logic_levels,start_cell,start_ref,start_pin,end_cell,end_ref,end_pin,start_type,end_type,family"
    
    set idx 0
    foreach path $failing_paths {
        incr idx
        set slack [get_property SLACK $path]
        set dp    [get_property DATAPATH_DELAY $path]
        set logic [get_property DATAPATH_LOGIC_DELAY $path]
        set route [get_property DATAPATH_NET_DELAY $path]
        set levels [get_property LOGIC_LEVELS $path]
        set start_pin [get_property STARTPOINT_PIN $path]
        set end_pin   [get_property ENDPOINT_PIN $path]

        set start_cell_obj [get_cells -of_objects [get_pins $start_pin]]
        set end_cell_obj   [get_cells -of_objects [get_pins $end_pin]]

        set start_cell [get_property NAME $start_cell_obj]
        set start_ref  [get_property REF_NAME $start_cell_obj]
        set end_cell   [get_property NAME $end_cell_obj]
        set end_ref    [get_property REF_NAME $end_cell_obj]

        if {[string match "*u_dmem*" $start_cell] || [string match "*dmem*" $start_cell]} {
            set start_type "dmem"
        } elseif {[string match "*u_rf*" $start_cell] || [string match "*regs_reg*" $start_cell]} {
            set start_type "regfile"
        } elseif {[string match "*u_idex*" $start_cell]} {
            set start_type "idex"
        } elseif {[string match "*u_exmem*" $start_cell]} {
            set start_type "exmem"
        } elseif {[string match "*u_memwb*" $start_cell]} {
            set start_type "memwb"
        } elseif {[string match "*u_ifid*" $start_cell]} {
            set start_type "ifid"
        } elseif {[string match "*u_pc*" $start_cell]} {
            set start_type "pc_reg"
        } else {
            set start_type "$start_ref:$start_cell"
        }

        if {$end_ref eq "RAMB36E1" && [string match "*ADDR*" $end_pin]} {
            if {[string match "*u_dmem*" $end_cell]} {
                set end_type "dmem_addr"
            } else {
                set end_type "imem_addr"
            }
        } elseif {[string match "*u_ifid*" $end_cell]} {
            if {[string match "*/R" $end_pin] || [string match "*/CLR" $end_pin]} {
                set end_type "ifid_flush"
            } else {
                set end_type "ifid_data"
            }
        } elseif {[string match "*u_idex*" $end_cell]} {
            if {[string match "*/R" $end_pin] || [string match "*/CLR" $end_pin]} {
                set end_type "idex_flush"
            } else {
                set end_type "idex_data"
            }
        } elseif {[string match "*u_exmem*" $end_cell]} {
            set end_type "exmem"
        } elseif {[string match "*u_memwb*" $end_cell]} {
            set end_type "memwb"
        } elseif {[string match "*u_rf*" $end_cell]} {
            set end_type "regfile"
        } elseif {[string match "*u_pc*" $end_cell]} {
            set end_type "pc_reg"
        } elseif {[string match "*u_gpio*" $end_cell] || [string match "*led*" $end_cell]} {
            set end_type "gpio_leds"
        } else {
            set end_type "$end_ref:$end_cell"
        }

        set fam "${start_type}->${end_type}"
        puts $csv_file "$idx,$slack,$dp,$logic,$route,$levels,$start_cell,$start_ref,$start_pin,$end_cell,$end_ref,$end_pin,$start_type,$end_type,$fam"
    }
    close $csv_file
}

# ==============================================================================
# PHASE 1: Synthesis targeting 10.0 ns
# ==============================================================================
puts "\n################################################################"
puts "# SYNTHESIS TARGETING 10.0 ns"
puts "################################################################"
create_project -in_memory -part xc7a100tcsg324-1

foreach f $rtl_files {
    read_verilog -sv $f
}
read_xdc "$PERF_DIR/core_10ns.xdc"

synth_design -top rv32i_core_pipelined_full -part xc7a100tcsg324-1
write_checkpoint -force "$PERF_DIR/post_synth_10ns.dcp"

# Run 1A: 10.0 ns with ExtraTimingOpt
puts "\n################################################################"
puts "# RUN 1A: Target 10.0 ns | place_design -directive ExtraTimingOpt"
puts "################################################################"
opt_design
write_checkpoint -force "$PERF_DIR/post_opt_10ns.dcp"

place_design -directive ExtraTimingOpt
phys_opt_design
route_design -directive Explore
phys_opt_design

write_checkpoint -force "$PERF_DIR/post_route_10ns_extratimingopt.dcp"
generate_run_reports "$PERF_DIR/target_10ns_extratimingopt" 10.000

# Run 1B: 10.0 ns with Explore
puts "\n################################################################"
puts "# RUN 1B: Target 10.0 ns | place_design -directive Explore"
puts "################################################################"
open_checkpoint "$PERF_DIR/post_opt_10ns.dcp"
place_design -directive Explore
phys_opt_design
route_design -directive Explore
phys_opt_design

write_checkpoint -force "$PERF_DIR/post_route_10ns_explore.dcp"
generate_run_reports "$PERF_DIR/target_10ns_explore" 10.000

# Run 1C: 10.0 ns with Default
puts "\n################################################################"
puts "# RUN 1C: Target 10.0 ns | place_design -directive Default"
puts "################################################################"
open_checkpoint "$PERF_DIR/post_opt_10ns.dcp"
place_design -directive Default
phys_opt_design
route_design -directive Explore
phys_opt_design

write_checkpoint -force "$PERF_DIR/post_route_10ns_default.dcp"
generate_run_reports "$PERF_DIR/target_10ns_default" 10.000

close_project

# ==============================================================================
# PHASE 2: Synthesis & Implementation targeting 9.5 ns
# ==============================================================================
puts "\n################################################################"
puts "# RUN 2: Target 9.5 ns | synth + place (ExtraTimingOpt) + route (Explore)"
puts "################################################################"
create_project -in_memory -part xc7a100tcsg324-1

foreach f $rtl_files {
    read_verilog -sv $f
}
read_xdc "$PERF_DIR/core_9p5ns.xdc"

synth_design -top rv32i_core_pipelined_full -part xc7a100tcsg324-1
write_checkpoint -force "$PERF_DIR/post_synth_9p5ns.dcp"

opt_design
place_design -directive ExtraTimingOpt
phys_opt_design
route_design -directive Explore
phys_opt_design

write_checkpoint -force "$PERF_DIR/post_route_9p5ns_extratimingopt.dcp"
generate_run_reports "$PERF_DIR/target_9p5ns_extratimingopt" 9.500

close_project

puts "\n=================================================="
puts "ALL FIX 3A PERF RUNS COMPLETE SUCCESSFULLY!"
puts "=================================================="
