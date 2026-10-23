# Fix 3A Performance & Timing Closure Results (`fix3a_perf_results.md`)

## 1. Flow Analysis of `run_fix3a.tcl` (Part 1a)

### 1.1 Question
> State, from `run_fix3a.tcl`, whether place/route runs once and the clock is then re-timed at each period, or the full flow runs per constraint. Quote the relevant lines.

### 1.2 Answer & Evidence
In `run_fix3a.tcl`, **place and route ran exactly ONCE** under the baseline clock constraint (14.500 ns / 68.966 MHz) loaded from `core.xdc`. 

The implementation was subsequently frozen by writing `post_route.dcp`. The clock was then **re-timed post-route** at each shorter period (12.0 ns, 11.0 ns, 10.0 ns) using Vivado's in-memory `create_clock` command. **Neither synthesis, placement, physical optimization, nor routing was re-run for the 12.0 ns, 11.0 ns, or 10.0 ns targets.**

### 1.3 Quoted RTL/Tcl Evidence from `run_fix3a.tcl`

1. **Place and Route Executed Once (Lines 65–86)**:
```tcl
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
```

2. **Re-timing at Shorter Periods without Re-Place or Re-Route (Lines 102–128)**:
```tcl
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
```

### 1.4 Architectural Consequence
When placed and routed under the relaxed 14.5 ns constraint, Vivado's placer and router distributed logic across the die with substantial timing margin ($+4.160\text{ ns}$ slack). Consequently, when evaluated against 10.0 ns post-route, two paths missed timing by $-0.340\text{ ns}$ simply because the placer and router had no reason to cluster those specific cells or use faster routing tracks during their single 14.5 ns run.

---

## 2. Dedicated Performance Implementation Flow (`run_fix3a_perf.tcl`) (Part 1b)

To evaluate the true hardware capability of Fix 3A, `run_fix3a_perf.tcl` was created. This script performs native synthesis and full physical implementation targeting each target clock constraint:
* **Target 10.0 ns (100.000 MHz)**: `core_10ns.xdc`
* **Target 9.5 ns (105.263 MHz)**: `core_9p5ns.xdc`
* **Directives Applied**:
  * `place_design -directive ExtraTimingOpt`
  * `phys_opt_design` (post-place)
  * `route_design -directive Explore`
  * `phys_opt_design` (post-route)

### 2.1 Native Timing Closure Results Table

| Target Clock Period | Target Frequency | Placement Directive | WNS (ns) | TNS (ns) | Failing Endpoints | $F_{\max}$ (MHz) | Timing Status | Slice LUTs | Slice FFs | Total On-Chip Power (W) |
|---|---|---|---|---|---|---|---|---|---|---|
| **10.000 ns** | 100.000 MHz | `ExtraTimingOpt` | **+0.681** | **0.000** | **0** | **107.31** | **MET (WNS $\ge 0$)** | 1051 | 552 | 0.157 W |
| **9.500 ns** | 105.263 MHz | `ExtraTimingOpt` | **+0.202** | **0.000** | **0** | **107.55** | **MET (WNS $\ge 0$)** | 1054 | 552 | 0.159 W |

> **TIMING VERDICT**:
> * **100.000 MHz (10.000 ns)**: **FULLY MET WITH +0.681 ns POSITIVE SLACK (0 FAILING ENDPOINTS)**.
> * **105.263 MHz (9.500 ns)**: **FULLY MET WITH +0.202 ns POSITIVE SLACK (0 FAILING ENDPOINTS)**.
> * The design operates reliably beyond 105 MHz on this Artix-7 speed grade -1 device when properly constrained.

---

## 3. Worst Path Analysis per Target

### 3.1 Target 10.000 ns (`ExtraTimingOpt`, Slack: +0.681 ns)
* **Report File**: `baseline_results/fix3a/perf/target_10ns_extratimingopt/worst_path.rpt`
* **Slack**: **+0.681 ns** (Required: 15.359 ns, Arrival: 14.678 ns) — **MET**
* **Startpoint**: `u_exmem/reg_we_out_reg/C` (rising edge FDRE, clocked by `clk`)
* **Endpoint**: `u_exmem/alu_result_out_reg[17]/D` (rising edge FDRE, clocked by `clk`)
* **Data Path Delay**: **9.280 ns**
  * **Logic Delay**: 2.074 ns (22.35%)
  * **Routing Delay**: 7.206 ns (77.65%)
  * **Logic Levels**: 8 (`LUT3`=2, `LUT5`=2, `LUT6`=4)
* **Clock Path Skew**: -0.032 ns (DCD: 5.098 ns, SCD: 5.398 ns, CPR: 0.267 ns)
* **Clock Uncertainty**: 0.035 ns
* **Path Details**:
  1. `u_exmem/reg_we_out_reg/Q` (`u_exmem/reg_we_mem`)
  2. `u_exmem/store_data_out[31]_i_7/O` (`u_exmem/p_9_in`)
  3. `u_exmem/store_data_out[31]_i_2/O`
  4. `u_exmem/store_data_out[1]_i_1/O` (`u_muxes/rd2_fwd[1]`)
  5. `u_muxes/alu_result_out[1]_i_6/O` (`u_idex/alu_b_ex[1]`)
  6. `u_idex/alu_result_out[21]_i_10/O`
  7. `u_idex/alu_result_out[21]_i_8/O`
  8. `u_idex/alu_result_out[17]_i_4/O`
  9. `u_idex/alu_result_out[17]_i_1/O` $\longrightarrow$ `u_exmem/alu_result_out_reg[17]/D`
* **RTL Responsible**: Forwarding resolution and ALU arithmetic computation feeding the EX/MEM pipeline register.

### 3.2 Target 9.500 ns (`ExtraTimingOpt`, Slack: +0.202 ns)
* **Report File**: `baseline_results/fix3a/perf/target_9p5ns_extratimingopt/worst_path.rpt`
* **Slack**: **+0.202 ns** (Required: 14.857 ns, Arrival: 14.655 ns) — **MET**
* **Startpoint**: `u_memwb/rd_f_out_reg[4]/C` (rising edge FDRE, clocked by `clk`)
* **Endpoint**: `u_exmem/alu_result_out_reg[5]/D` (rising edge FDRE, clocked by `clk`)
* **Data Path Delay**: **9.258 ns**
  * **Logic Delay**: 1.510 ns (16.31%)
  * **Routing Delay**: 7.748 ns (83.69%)
  * **Logic Levels**: 8 (`LUT3`=1, `LUT5`=1, `LUT6`=6)
* **Clock Path Skew**: -0.036 ns (DCD: 5.094 ns, SCD: 5.398 ns, CPR: 0.267 ns)
* **Clock Uncertainty**: 0.035 ns
* **Path Details**:
  1. `u_memwb/rd_f_out_reg[4]/Q`
  2. `u_idex/store_data_out[31]_i_11/O`
  3. `u_memwb/store_data_out[31]_i_4/O`
  4. `u_exmem/store_data_out[0]_i_1/O` (`u_muxes/rd2_fwd[0]`)
  5. `u_muxes/alu_result_out[0]_i_10/O` (`u_idex/alu_b_ex[0]`)
  6. `u_idex/alu_result_out[21]_i_12/O`
  7. `u_idex/alu_result_out[5]_i_10/O`
  8. `u_idex/alu_result_out[5]_i_4/O`
  9. `u_idex/alu_result_out[5]_i_1/O` $\longrightarrow$ `u_exmem/alu_result_out_reg[5]/D`
* **RTL Responsible**: Writeback destination register index decoding for forwarding multiplexer selection into ALU operand B and ALU bit 5 result calculation.

---

## 4. Placement Directive Spread at 10.0 ns

To quantify placement sensitivity, three distinct Vivado placement directives were run from the identical synthesized/optimized netlist (`post_opt_10ns.dcp`) under the 10.000 ns clock constraint:

1. `place_design -directive ExtraTimingOpt`
2. `place_design -directive Explore`
3. `place_design -directive Default`

### 4.1 Directive Comparison Table at 10.0 ns

| Directive | Post-Place Est. WNS (ns) | Post-Route WNS (ns) | Post-Route TNS (ns) | Failing Endpoints | $F_{\max}$ (MHz) | Post-Route Checksum | Slice LUTs | Slice FFs | Total Power (W) | Timing Status |
|---|---|---|---|---|---|---|---|---|---|---|
| **`ExtraTimingOpt`** | +0.574 | **+0.681** | 0.000 | 0 | **107.31** | `f66316b8` | 1051 | 552 | 0.157 W | **MET** |
| **`Explore`** | +0.624 | **+0.804** | 0.000 | 0 | **108.74** | `17cfe2349` | 1050 | 552 | 0.154 W | **MET** |
| **`Default`** | +0.624 | **+0.804** | 0.000 | 0 | **108.74** | `17cfe2349` | 1050 | 552 | 0.154 W | **MET** |

### 4.2 Directive Spread Analysis
* **WNS Spread**: Range from **+0.681 ns** (`ExtraTimingOpt`) to **+0.804 ns** (`Explore` and `Default`), representing a spread of **0.123 ns**.
* **$F_{\max}$ Spread**: Range from **107.31 MHz** to **108.74 MHz**, representing a spread of **1.43 MHz**.
* **Placement Heuristic Behavior**:
  * During initial placement, both `Explore` and `Default` achieved an estimated WNS of $+0.624\text{ ns}$ with identical placement checksum `1221d0ad2`. Because the 10.0 ns timing target had ample positive slack, `Explore` did not invoke fallback iterative placement perturbation, converging to the identical solution as `Default`.
  * `ExtraTimingOpt` placed greater weight on high-fanout control net wire lengths, resulting in slightly different cell placement (checksum `17f061a90`), achieving $+0.681\text{ ns}$ post-route slack.
* **Timing Closure**: **100% of tested placement directives achieved full timing closure at 100.00 MHz (0 failing endpoints, WNS $\ge 0$).**

---

## 5. Summary & Verification Verdict

1. **Re-timing vs Full Flow**: The previous Fix 3A run (`run_fix3a.tcl`) ran place and route once at 14.5 ns and retimed at 10.0 ns without re-implementing, which left the design 0.340 ns short of 100 MHz closure.
2. **True Hardware Fmax**: When natively placed and routed targeting 10.0 ns and 9.5 ns using performance directives, Fix 3A achieves:
   * **100.00 MHz target**: **MET** ($\text{WNS} = +0.681\text{ ns}$, $\text{TNS} = 0.000\text{ ns}$, 0 failing endpoints).
   * **105.26 MHz target**: **MET** ($\text{WNS} = +0.202\text{ ns}$, $\text{TNS} = 0.000\text{ ns}$, 0 failing endpoints).
   * **Maximum achievable operating frequency ($F_{\max}$)**: **107.31 MHz to 108.74 MHz**.
3. **Power & Area**:
   * LUT count remains compact at 1050–1054 LUTs (<1.7% of xc7a100t).
   * Total on-chip power is 0.154 W – 0.159 W (dynamic power only 0.057 W – 0.061 W).
