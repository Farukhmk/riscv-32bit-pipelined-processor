# ==============================================================================
# run_sweep.tcl: Normalized Frequency Sweep for RV32I Core Variants
# Target Device: xc7a100tcsg324-1
# Flow: synth -> place (ExtraTimingOpt) -> phys_opt -> route (Explore) -> phys_opt
# ==============================================================================

set SCRIPT_DIR [file normalize [file dirname [info script]]]
set REPO_DIR   [file normalize "$SCRIPT_DIR/.."]
set WORK_DIR   [file normalize "$SCRIPT_DIR/sweep_work"]
set CSV_PATH   [file normalize "$SCRIPT_DIR/sweep_results.csv"]

puts "=================================================="
puts "STARTING RV32I NORMALIZED FREQUENCY SWEEP"
puts "Script Dir: $SCRIPT_DIR"
puts "Repo Dir:   $REPO_DIR"
puts "Work Dir:   $WORK_DIR"
puts "CSV Path:   $CSV_PATH"
puts "=================================================="

# Default target periods from high to low (ns)
set periods [list 15.0 14.0 13.0 12.0 11.0 10.0 9.5 9.0 8.5]

# Variants to process
set all_variants [list "v0_baseline" "fix1" "fix2" "fix3a" "fix3b"]
set target_variants $all_variants

# Check if command line options were passed via -tclargs
if {[info exists argv] && [llength $argv] > 0} {
    for {set i 0} {$i < [llength $argv]} {incr i} {
        if {[lindex $argv $i] eq "-variant" && [expr {$i + 1}] < [llength $argv]} {
            set target_variants [list [lindex $argv [expr {$i + 1}]]]
            puts "Targeting single variant: $target_variants"
        }
        if {[lindex $argv $i] eq "-periods"} {
            set periods [list]
            for {set j [expr {$i + 1}]} {$j < [llength $argv]} {incr j} {
                set val [lindex $argv $j]
                if {[string match "-*" $val]} break
                set val [string map {, { }} $val]
                foreach item [split $val " "] {
                    if {[string trim $item] ne ""} {
                        lappend periods [string trim $item]
                    }
                }
            }
            puts "Targeting custom periods: $periods"
        }
    }
}

# Ensure CSV header exists
if {![file exists $CSV_PATH]} {
    set csv_init [open $CSV_PATH "w"]
    puts $csv_init "variant,period,directive,WNS,TNS,failing_endpoints,LUT,FF,total_power"
    close $csv_init
}

# Pin constraints template
proc write_xdc {filename period} {
    set f [open $filename "w"]
    puts $f "create_clock -period $period -name clk \[get_ports clk\]"
    puts $f "set_property -dict {PACKAGE_PIN E3  IOSTANDARD LVCMOS33} \[get_ports clk\]"
    puts $f "set_property -dict {PACKAGE_PIN C12 IOSTANDARD LVCMOS33} \[get_ports rst_n\]"
    puts $f "set_property -dict {PACKAGE_PIN H17 IOSTANDARD LVCMOS33} \[get_ports {led_out\[0\]}\]"
    puts $f "set_property -dict {PACKAGE_PIN K15 IOSTANDARD LVCMOS33} \[get_ports {led_out\[1\]}\]"
    puts $f "set_property -dict {PACKAGE_PIN J13 IOSTANDARD LVCMOS33} \[get_ports {led_out\[2\]}\]"
    puts $f "set_property -dict {PACKAGE_PIN N14 IOSTANDARD LVCMOS33} \[get_ports {led_out\[3\]}\]"
    puts $f "set_property -dict {PACKAGE_PIN R18 IOSTANDARD LVCMOS33} \[get_ports {led_out\[4\]}\]"
    puts $f "set_property -dict {PACKAGE_PIN V17 IOSTANDARD LVCMOS33} \[get_ports {led_out\[5\]}\]"
    puts $f "set_property -dict {PACKAGE_PIN U17 IOSTANDARD LVCMOS33} \[get_ports {led_out\[6\]}\]"
    puts $f "set_property -dict {PACKAGE_PIN U16 IOSTANDARD LVCMOS33} \[get_ports {led_out\[7\]}\]"
    puts $f "set_property -dict {PACKAGE_PIN V16 IOSTANDARD LVCMOS33} \[get_ports {led_out\[8\]}\]"
    puts $f "set_property -dict {PACKAGE_PIN T15 IOSTANDARD LVCMOS33} \[get_ports {led_out\[9\]}\]"
    puts $f "set_property -dict {PACKAGE_PIN U14 IOSTANDARD LVCMOS33} \[get_ports {led_out\[10\]}\]"
    puts $f "set_property -dict {PACKAGE_PIN T16 IOSTANDARD LVCMOS33} \[get_ports {led_out\[11\]}\]"
    puts $f "set_property -dict {PACKAGE_PIN V15 IOSTANDARD LVCMOS33} \[get_ports {led_out\[12\]}\]"
    puts $f "set_property -dict {PACKAGE_PIN V14 IOSTANDARD LVCMOS33} \[get_ports {led_out\[13\]}\]"
    puts $f "set_property -dict {PACKAGE_PIN V12 IOSTANDARD LVCMOS33} \[get_ports {led_out\[14\]}\]"
    puts $f "set_property -dict {PACKAGE_PIN V11 IOSTANDARD LVCMOS33} \[get_ports {led_out\[15\]}\]"
    close $f
}

proc generate_reports {out_dir target_period} {
    file mkdir $out_dir
    report_timing_summary -delay_type max -max_paths 10 -report_unconstrained -file "$out_dir/timing_summary.rpt"
    report_timing -max_paths 10 -path_type full -file "$out_dir/worst_path.rpt"
    report_timing -max_paths 50 -nworst 1 -unique_pins -delay_type max -file "$out_dir/top50.rpt"
    report_utilization -file "$out_dir/utilization.rpt"
    report_utilization -hierarchical -file "$out_dir/utilization_hier.rpt"
    report_power -file "$out_dir/power.rpt"
}

proc record_result {csv_path variant period directive out_dir} {
    set timing_paths [get_timing_paths -max_paths 1 -nworst 1 -delay_type max]
    if {[llength $timing_paths] > 0} {
        set wns [get_property SLACK [lindex $timing_paths 0]]
    } else {
        set wns "N/A"
    }
    
    set failing_paths [get_timing_paths -max_paths 5000 -slack_less_than 0 -nworst 1 -unique_pins -delay_type max]
    set num_failing [llength $failing_paths]
    set tns 0.0
    foreach p $failing_paths {
        set s [get_property SLACK $p]
        set tns [expr {$tns + $s}]
    }
    
    set power "N/A"
    if {[file exists "$out_dir/power.rpt"]} {
        set pfd [open "$out_dir/power.rpt" r]
        while {[gets $pfd line] >= 0} {
            if {[regexp {Total On-Chip Power \(W\)\s+\|\s+([0-9\.]+)} $line match pval]} {
                set power $pval
                break
            }
        }
        close $pfd
    }
    
    set lut_count "N/A"
    set ff_count  "N/A"
    if {[file exists "$out_dir/utilization.rpt"]} {
        set ufd [open "$out_dir/utilization.rpt" r]
        while {[gets $ufd line] >= 0} {
            if {[regexp {Slice LUTs\s+\|\s+([0-9]+)} $line match lval]} {
                set lut_count $lval
            }
            if {[regexp {Slice Registers\s+\|\s+([0-9]+)} $line match fval]} {
                set ff_count $fval
            }
        }
        close $ufd
    }
    
    set csv_file [open $csv_path "a"]
    puts $csv_file "$variant,$period,$directive,$wns,$tns,$num_failing,$lut_count,$ff_count,$power"
    flush $csv_file
    close $csv_file
    
    puts "RESULT: Variant=$variant, Period=${period}ns, Directive=$directive, WNS=$wns, TNS=$tns, Failing=$num_failing, LUTs=$lut_count, FFs=$ff_count, Power=$power W"
    return [list $wns $tns $num_failing $lut_count $ff_count $power]
}

# ==============================================================================
# MAIN VARIANT SWEEP LOOP
# ==============================================================================
foreach v $target_variants {
    puts "\n################################################################"
    puts "# SWEEPING VARIANT: $v"
    puts "################################################################"
    
    set v_work "$WORK_DIR/$v"
    set v_rtl  "$v_work/rtl"
    file mkdir $v_work
    cd $v_work
    
    # Copy preload hex files from baseline
    set hex_files [glob -nocomplain -directory "$REPO_DIR/baseline_results" "*.hex"]
    foreach h $hex_files {
        file copy -force $h "$v_work/"
    }
    
    set rtl_files [list \
        "$v_rtl/alu.sv" \
        "$v_rtl/branch_jump_unit.sv" \
        "$v_rtl/control_unit.sv" \
        "$v_rtl/data_mem_bram.sv" \
        "$v_rtl/ex_mem_reg.sv" \
        "$v_rtl/forwarding_unit.sv" \
        "$v_rtl/gpio_leds.sv" \
        "$v_rtl/hazard_detection_unit.sv" \
        "$v_rtl/id_ex_reg.sv" \
        "$v_rtl/if_id_reg.sv" \
        "$v_rtl/imm_gen.sv" \
        "$v_rtl/instr_decode_fields.sv" \
        "$v_rtl/instr_mem_bram.sv" \
        "$v_rtl/mem_wb_reg.sv" \
        "$v_rtl/operand_muxes.sv" \
        "$v_rtl/pc_next_gen.sv" \
        "$v_rtl/pc_reg.sv" \
        "$v_rtl/reg_file.sv" \
        "$v_rtl/rv32i_core_pipelined_full.sv" \
    ]
    
    set best_met_period "NONE"
    set first_fail_period "NONE"
    
    # Pre-check if 8.5ns passed for fix3a
    if {[file exists "$v_work/target_8.5ns_ExtraTimingOpt/timing_summary.rpt"]} {
        set best_met_period 8.5
    }
    
    foreach p $periods {
        puts "\n--------------------------------------------------"
        puts "Variant: $v | Target Period: $p ns | Flow: ExtraTimingOpt"
        puts "--------------------------------------------------"
        
        set out_dir "$v_work/target_${p}ns_ExtraTimingOpt"
        
        if {[file exists "$out_dir/timing_summary.rpt"]} {
            puts ">> Run already exists at $out_dir. Skipping ExtraTimingOpt run."
            set wns "N/A"
            set tfd [open "$out_dir/timing_summary.rpt" r]
            while {[gets $tfd line] >= 0} {
                if {[regexp {^\s+([0-9\.\-]+)\s+([0-9\.\-]+)\s+([0-9]+)\s+([0-9]+)} $line match s_wns s_tns s_fail s_total]} {
                    set wns $s_wns
                    break
                }
            }
            close $tfd
        } else {
            set xdc_file "$v_work/core_${p}ns.xdc"
            write_xdc $xdc_file $p
            
            create_project -in_memory -part xc7a100tcsg324-1
            foreach f $rtl_files {
                read_verilog -sv $f
            }
            read_xdc $xdc_file
            
            synth_design -top rv32i_core_pipelined_full -part xc7a100tcsg324-1
            write_checkpoint -force "$v_work/post_synth_${p}ns.dcp"
            
            opt_design
            write_checkpoint -force "$v_work/post_opt_${p}ns.dcp"
            
            place_design -directive ExtraTimingOpt
            phys_opt_design
            route_design -directive Explore
            phys_opt_design
            
            generate_reports $out_dir $p
            write_checkpoint -force "$v_work/post_route_${p}ns_extratimingopt.dcp"
            
            set res [record_result $CSV_PATH $v $p "ExtraTimingOpt" $out_dir]
            set wns [lindex $res 0]
            
            close_project
        }
        
        if {$wns ne "N/A" && $wns >= 0.0} {
            set best_met_period $p
            puts ">> SUCCESS: Target $p ns MET timing (WNS = $wns >= 0). Continuing downward."
        } else {
            set first_fail_period $p
            puts ">> STOP: Target $p ns FAILED timing (WNS = $wns < 0). Halting downward sweep."
            break
        }
    }
    
    puts "\n=================================================="
    puts "Variant $v Sweep Complete:"
    puts "  Best Met Period:   $best_met_period ns"
    puts "  First Fail Period: $first_fail_period ns"
    puts "=================================================="
    
    # --------------------------------------------------------------------------
    # Placement Directives Spread for Best Passing & First Failing Periods
    # Directives to test: Explore, Default (ExtraTimingOpt already run)
    # --------------------------------------------------------------------------
    set test_periods [list]
    if {$best_met_period ne "NONE"} {
        lappend test_periods $best_met_period
    }
    if {$first_fail_period ne "NONE"} {
        lappend test_periods $first_fail_period
    }
    
    foreach tp $test_periods {
        foreach directive [list "Explore" "Default"] {
            set out_dir "$v_work/target_${tp}ns_${directive}"
            if {[file exists "$out_dir/timing_summary.rpt"]} {
                puts ">> Skipping existing directive run: $out_dir"
                continue
            }
            
            puts "\n--------------------------------------------------"
            puts "Variant: $v | Period: $tp ns | Directive: $directive"
            puts "--------------------------------------------------"
            
            open_checkpoint "$v_work/post_opt_${tp}ns.dcp"
            
            if {$directive eq "Default"} {
                place_design -directive Default
            } else {
                place_design -directive Explore
            }
            phys_opt_design
            route_design -directive Explore
            phys_opt_design
            
            generate_reports $out_dir $tp
            write_checkpoint -force "$v_work/post_route_${tp}ns_${directive}.dcp"
            
            record_result $CSV_PATH $v $tp $directive $out_dir
            
            close_project
        }
    }
}

puts "\n=================================================="
puts "ALL SWEEPS COMPLETE!"
puts "Results saved to: $CSV_PATH"
puts "=================================================="
