set SCRIPT_DIR [file normalize [file dirname [info script]]]
cd $SCRIPT_DIR
set RTL_DIR [file normalize "$SCRIPT_DIR/../.."]
set OUT_DIR $SCRIPT_DIR

puts "=================================================="
puts "Vivado Fix 3A Implementation Flow"
puts "Target Device: xc7a100tcsg324-1"
puts "Top Module:    rv32i_core_pipelined_full"
puts "RTL Directory: $RTL_DIR"
puts "Output Dir:    $OUT_DIR"
puts "=================================================="

# Create in-memory project
create_project -in_memory -part xc7a100tcsg324-1

# Read RTL files explicitly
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

set file_count 0
foreach f $rtl_files {
    if {![file exists $f]} {
        puts "ERROR: RTL file missing: $f"
        exit 1
    }
    puts "Reading SystemVerilog: $f"
    read_verilog -sv $f
    incr file_count
}
puts "Total RTL files read: $file_count"

# Read constraints
read_xdc "$RTL_DIR/baseline_results/core.xdc"

# Synthesis
puts "--------------------------------------------------"
puts "Running synth_design..."
puts "--------------------------------------------------"
synth_design -top rv32i_core_pipelined_full -part xc7a100tcsg324-1

write_checkpoint -force "$OUT_DIR/post_synth.dcp"
report_utilization -file "$OUT_DIR/synth_utilization.rpt"
report_utilization -hierarchical -file "$OUT_DIR/synth_utilization_hier.rpt"

# Implementation
puts "--------------------------------------------------"
puts "Running opt_design..."
puts "--------------------------------------------------"
opt_design

puts "--------------------------------------------------"
puts "Running place_design..."
puts "--------------------------------------------------"
place_design

puts "--------------------------------------------------"
puts "Running phys_opt_design..."
puts "--------------------------------------------------"
phys_opt_design

puts "--------------------------------------------------"
puts "Running route_design..."
puts "--------------------------------------------------"
route_design

write_checkpoint -force "$OUT_DIR/post_route.dcp"

# Post-route reports under 14.5 ns (active constraint in core.xdc)
puts "--------------------------------------------------"
puts "Generating Reports for 14.5 ns..."
puts "--------------------------------------------------"
report_timing_summary -delay_type max -max_paths 10 -report_unconstrained -file "$OUT_DIR/timing_summary_14p5ns.rpt"
report_timing -max_paths 10 -path_type full -file "$OUT_DIR/worst_path_14p5ns.rpt"
report_timing -max_paths 50 -nworst 1 -unique_pins -delay_type max -file "$OUT_DIR/top50_14p5ns.rpt"
report_utilization -file "$OUT_DIR/utilization.rpt"
report_utilization -hierarchical -file "$OUT_DIR/utilization_hier.rpt"
report_power -file "$OUT_DIR/power.rpt"
report_methodology -file "$OUT_DIR/methodology.rpt"
report_drc -file "$OUT_DIR/drc.rpt"
report_clock_utilization -file "$OUT_DIR/clock_utilization.rpt"

# Timing check at 12.0 ns
puts "--------------------------------------------------"
puts "Checking timing at 12.0 ns (83.333 MHz)..."
puts "--------------------------------------------------"
create_clock -period 12.000 -name clk [get_ports clk]
report_timing_summary -delay_type max -max_paths 10 -file "$OUT_DIR/timing_summary_12ns.rpt"
report_timing -max_paths 10 -path_type full -file "$OUT_DIR/worst_path_12ns.rpt"
report_timing -max_paths 50 -nworst 1 -unique_pins -delay_type max -file "$OUT_DIR/top50_12ns.rpt"

# Timing check at 11.0 ns (90.909 MHz)
puts "--------------------------------------------------"
puts "Checking timing at 11.0 ns (90.909 MHz)..."
puts "--------------------------------------------------"
create_clock -period 11.000 -name clk [get_ports clk]
report_timing_summary -delay_type max -max_paths 10 -file "$OUT_DIR/timing_summary_11ns.rpt"
report_timing -max_paths 10 -path_type full -file "$OUT_DIR/worst_path_11ns.rpt"
report_timing -max_paths 50 -nworst 1 -unique_pins -delay_type max -file "$OUT_DIR/top50_11ns.rpt"

# Timing check at 10.0 ns (100.000 MHz)
puts "--------------------------------------------------"
puts "Checking timing at 10.0 ns (100.000 MHz)..."
puts "--------------------------------------------------"
create_clock -period 10.000 -name clk [get_ports clk]
report_timing_summary -delay_type max -max_paths 10 -file "$OUT_DIR/timing_summary_10ns.rpt"
report_timing -max_paths 10 -path_type full -file "$OUT_DIR/worst_path_10ns.rpt"
report_timing -max_paths 50 -nworst 1 -unique_pins -delay_type max -file "$OUT_DIR/top50_10ns.rpt"

# Classify failing paths at 10.0 ns
puts "--------------------------------------------------"
puts "Classifying all failing paths at 10.0 ns..."
puts "--------------------------------------------------"
set failing_paths [get_timing_paths -max_paths 2000 -slack_less_than 0 -nworst 1 -unique_pins -delay_type max]
set num_failing [llength $failing_paths]
puts "TOTAL_FAILING_ENDPOINTS_AT_10NS: $num_failing"

set csv_file [open "$OUT_DIR/failing_paths_10ns_classified.csv" "w"]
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
puts "CSV_DUMP_COMPLETE"

puts "=================================================="
puts "Fix 3A Flow complete successfully!"
puts "=================================================="
