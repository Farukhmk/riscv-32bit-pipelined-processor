# ==============================================================================
# run_point.tcl: Run a single (variant, period, directive) point
# Flow: synth -> place ($directive) -> phys_opt -> route (Explore) -> phys_opt
# ==============================================================================

set SCRIPT_DIR [file normalize [file dirname [info script]]]
set REPO_DIR   [file normalize "$SCRIPT_DIR/.."]
set WORK_DIR   [file normalize "$SCRIPT_DIR/sweep_work"]
set CSV_PATH   [file normalize "$SCRIPT_DIR/sweep_results.csv"]

set variant   ""
set period    ""
set directive ""

for {set i 0} {$i < [llength $argv]} {incr i} {
    if {[lindex $argv $i] eq "-variant" && [expr {$i + 1}] < [llength $argv]} {
        set variant [lindex $argv [expr {$i + 1}]]
    }
    if {[lindex $argv $i] eq "-period" && [expr {$i + 1}] < [llength $argv]} {
        set period [lindex $argv [expr {$i + 1}]]
    }
    if {[lindex $argv $i] eq "-directive" && [expr {$i + 1}] < [llength $argv]} {
        set directive [lindex $argv [expr {$i + 1}]]
    }
}

if {$variant eq "" || $period eq "" || $directive eq ""} {
    puts "ERROR: Usage: vivado -mode batch -source run_point.tcl -tclargs -variant <v> -period <p> -directive <d>"
    exit 1
}

puts "=================================================="
puts "RUNNING POINT:"
puts "  Variant:   $variant"
puts "  Period:    $period ns"
puts "  Directive: $directive"
puts "=================================================="

set v_work "$WORK_DIR/$variant"
set out_dir "$v_work/target_${period}ns_${directive}"

if {[file exists "$out_dir/timing_summary.rpt"]} {
    puts ">> Run already exists at $out_dir. Skipping."
    exit 0
}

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
    
    # Write local result
    set local_csv [open "$out_dir/result.csv" "w"]
    puts $local_csv "$variant,$period,$directive,$wns,$tns,$num_failing,$lut_count,$ff_count,$power"
    close $local_csv

    # Append to master CSV
    set csv_file [open $csv_path "a"]
    puts $csv_file "$variant,$period,$directive,$wns,$tns,$num_failing,$lut_count,$ff_count,$power"
    flush $csv_file
    close $csv_file
    
    puts "RESULT: Variant=$variant, Period=${period}ns, Directive=$directive, WNS=$wns, TNS=$tns, Failing=$num_failing, LUTs=$lut_count, FFs=$ff_count, Power=$power W"
}

set post_opt_dcp "$v_work/post_opt_${period}ns.dcp"
if {![file exists $post_opt_dcp]} {
    puts ">> Synthesizing and optimizing $variant at $period ns..."
    set xdc_file "$v_work/core_${period}ns.xdc"
    write_xdc $xdc_file $period
    
    # Change working directory to v_work so hex files in v_work are resolved by readmemh
    cd $v_work
    
    create_project -in_memory -part xc7a100tcsg324-1
    set rtl_files [glob "$v_work/rtl/*.sv"]
    foreach f $rtl_files {
        read_verilog -sv $f
    }
    read_xdc $xdc_file
    
    synth_design -top rv32i_core_pipelined_full -part xc7a100tcsg324-1
    write_checkpoint -force "$v_work/post_synth_${period}ns.dcp"
    
    opt_design
    write_checkpoint -force $post_opt_dcp
    
    close_project
}

cd $v_work
open_checkpoint $post_opt_dcp

puts ">> Placing design with directive: $directive"
place_design -directive $directive

puts ">> Running pre-route phys_opt_design"
phys_opt_design

puts ">> Routing design with directive Explore"
route_design -directive Explore

puts ">> Running post-route phys_opt_design"
phys_opt_design

puts ">> Generating reports into $out_dir"
generate_reports $out_dir $period
write_checkpoint -force "$v_work/post_route_${period}ns_${directive}.dcp"

puts ">> Recording results"
record_result $CSV_PATH $variant $period $directive $out_dir

close_project
puts ">> Completed point: $variant, $period ns, $directive"
