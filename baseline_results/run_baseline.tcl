set SCRIPT_DIR [file normalize [file dirname [info script]]]
set RTL_DIR [file normalize "$SCRIPT_DIR/.."]

puts "=================================================="
puts "Vivado Baseline Implementation Flow"
puts "Target Device: xc7a100tcsg324-1"
puts "Top Module:    rv32i_core_pipelined_full"
puts "RTL Directory: $RTL_DIR"
puts "=================================================="

# Create in-memory project
create_project -in_memory -part xc7a100tcsg324-1

# Read RTL files explicitly from fpgaimpimentation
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
read_xdc "$SCRIPT_DIR/core.xdc"

# Step 2: Synthesis
puts "--------------------------------------------------"
puts "Running synth_design..."
puts "--------------------------------------------------"
synth_design -top rv32i_core_pipelined_full -part xc7a100tcsg324-1

write_checkpoint -force "$SCRIPT_DIR/post_synth.dcp"
report_utilization -file "$SCRIPT_DIR/synth_utilization.rpt"
report_utilization -hierarchical -file "$SCRIPT_DIR/synth_utilization_hier.rpt"

# Step 3: Implementation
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

write_checkpoint -force "$SCRIPT_DIR/post_route.dcp"

# Step 4, 5, 6, 7: Post-route reports under 14.5 ns (active constraint in core.xdc)
puts "--------------------------------------------------"
puts "Generating Reports for 14.5 ns..."
puts "--------------------------------------------------"
report_timing_summary -delay_type max -max_paths 10 -report_unconstrained -file "$SCRIPT_DIR/timing_summary_14p5ns.rpt"
report_timing -max_paths 10 -path_type full -file "$SCRIPT_DIR/worst_path_14p5ns.rpt"
report_utilization -file "$SCRIPT_DIR/utilization.rpt"
report_utilization -hierarchical -file "$SCRIPT_DIR/utilization_hier.rpt"
report_power -file "$SCRIPT_DIR/power.rpt"
report_methodology -file "$SCRIPT_DIR/methodology.rpt"
report_drc -file "$SCRIPT_DIR/drc.rpt"
report_clock_utilization -file "$SCRIPT_DIR/clock_utilization.rpt"

# Timing check at 15.0 ns
puts "--------------------------------------------------"
puts "Checking timing at 15.0 ns (66.667 MHz)..."
puts "--------------------------------------------------"
create_clock -period 15.000 -name clk [get_ports clk]
report_timing_summary -delay_type max -max_paths 10 -file "$SCRIPT_DIR/timing_summary_15ns.rpt"
report_timing -max_paths 1 -path_type full -file "$SCRIPT_DIR/worst_path_15ns.rpt"

# Timing check at 10.0 ns (100.000 MHz)
puts "--------------------------------------------------"
puts "Checking timing at 10.0 ns (100.000 MHz)..."
puts "--------------------------------------------------"
create_clock -period 10.000 -name clk [get_ports clk]
report_timing_summary -delay_type max -max_paths 10 -file "$SCRIPT_DIR/timing_summary_10ns.rpt"
report_timing -max_paths 1 -path_type full -file "$SCRIPT_DIR/worst_path_10ns.rpt"

puts "=================================================="
puts "Flow complete!"
puts "=================================================="
