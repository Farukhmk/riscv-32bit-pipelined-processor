# RV32I Processor ?" Comprehensive Failing Path Family Analysis

**Project**: Custom 32-bit Pipelined RV32I Core  
**Target Device**: Xilinx Artix-7 `xc7a100tcsg324-1` (Digilent Nexys A7-100T)  
**EDA Tool**: AMD/Xilinx Vivado v2025.1 (64-bit, Build 6140274)  
**Active Netlist / Checkpoint**: `baseline_results/post_route.dcp`  
**Analysis Date**: 2026-10-23  

---

## 1. Executive Summary & Objective

In the baseline implementation of the RV32I 5-stage core, timing closure failed at both 100.0 MHz ($10.000\text{ ns}$) and 68.966 MHz ($14.500\text{ ns}$). A previous bottleneck investigation identified a cross-stage critical loop:
$$\text{Data Memory BRAM (MEM)} \longrightarrow \text{Byte Align / Sign Ext (MEM/WB)} \longrightarrow \text{WB Forwarding Mux (WB}\rightarrow\text{EX)} \longrightarrow \text{Branch Compare (EX)} \longrightarrow \text{Next-PC Mux (IF)} \longrightarrow \text{Instr BRAM Address (IF)}$$

**Objective**: Perform a comprehensive, read-only timing path classification across **all 182 failing endpoints** at $10.000\text{ ns}$ to determine whether that single loop explains all failing paths before making any RTL modifications.

---

## 2. Baseline Snapshot Verification (Task 1)

A complete snapshot of the baseline design and results has been archived in [`baseline_results/v0_baseline/`](file:///C:/Users/sharu/Desktop/gptriscv/files/baseline_results/v0_baseline/):
- **Source RTL**: All 19 unmodified SystemVerilog files preserved in [`v0_baseline/rtl/`](file:///C:/Users/sharu/Desktop/gptriscv/files/baseline_results/v0_baseline/rtl/).
- **Synthesis & Implementation Reports**: DRC, power, methodology, clocking, utilization, and full timing reports.
- **Execution Script**: [`v0_baseline/run_baseline.tcl`](file:///C:/Users/sharu/Desktop/gptriscv/files/baseline_results/v0_baseline/run_baseline.tcl) for in-memory re-execution.
- **Documentation**: [`v0_baseline/README.md`](file:///C:/Users/sharu/Desktop/gptriscv/files/baseline_results/v0_baseline/README.md) recording Vivado v2025.1 and part `xc7a100tcsg324-1`.

---

## 3. Top 50 Failing Setup Paths: 10.0 ns vs. 14.5 ns (Task 2)

Timing was reported on the routed checkpoint [`post_route.dcp`](file:///C:/Users/sharu/Desktop/gptriscv/files/baseline_results/post_route.dcp) with unique endpoint pins (`report_timing -max_paths 50 -unique_pins`):
- **10.000 ns constraint**: [`baseline_results/top50_10ns.rpt`](file:///C:/Users/sharu/Desktop/gptriscv/files/baseline_results/top50_10ns.rpt)
- **14.500 ns constraint**: [`baseline_results/top50_14p5ns.rpt`](file:///C:/Users/sharu/Desktop/gptriscv/files/baseline_results/top50_14p5ns.rpt)

### Summary Comparison Table (Top 10 of 50 Unique Endpoints)

| Rank | Startpoint Cell & Pin | Endpoint Cell & Pin | Logic Levels | Data Path Delay (ns) | Slack @ 10.0 ns (ns) | Slack @ 14.5 ns (ns) | Path Description |
|:---:|:---|:---|:---:|:---:|:---:|:---:|:---|
| **1** | `u_dmem/g_bank[2].mem_reg/CLKARDCLK` | `regs_reg_r1_0_31_0_5_i_19/ADDRARDADDR[11]` | 12 | 14.424 | **-5.060** | **-0.560** | Load -> Fwd -> Branch -> Next-PC -> IMEM Addr |
| **2** | `u_dmem/g_bank[2].mem_reg/CLKARDCLK` | `regs_reg_r1_0_31_0_5_i_20/ADDRARDADDR[3]` | 12 | 14.394 | **-5.037** | **-0.537** | Load -> Fwd -> Branch -> Next-PC -> IMEM Addr |
| **3** | `u_dmem/g_bank[2].mem_reg/CLKARDCLK` | `regs_reg_r1_0_31_0_5_i_19/ADDRARDADDR[14]` | 12 | 14.395 | **-5.031** | **-0.531** | Load -> Fwd -> Branch -> Next-PC -> IMEM Addr |
| **4** | `u_dmem/g_bank[2].mem_reg/CLKARDCLK` | `regs_reg_r1_0_31_0_5_i_19/ADDRARDADDR[10]` | 12 | 14.386 | **-5.023** | **-0.523** | Load -> Fwd -> Branch -> Next-PC -> IMEM Addr |
| **5** | `u_dmem/g_bank[2].mem_reg/CLKARDCLK` | `regs_reg_r1_0_31_0_5_i_20/ADDRARDADDR[10]` | 12 | 14.375 | **-5.018** | **-0.518** | Load -> Fwd -> Branch -> Next-PC -> IMEM Addr |
| **6** | `u_dmem/g_bank[2].mem_reg/CLKARDCLK` | `regs_reg_r1_0_31_0_5_i_19/ADDRARDADDR[5]` | 12 | 14.373 | **-5.009** | **-0.509** | Load -> Fwd -> Branch -> Next-PC -> IMEM Addr |
| **7** | `u_dmem/g_bank[2].mem_reg/CLKARDCLK` | `regs_reg_r1_0_31_0_5_i_19/ADDRARDADDR[9]` | 12 | 14.370 | **-5.007** | **-0.507** | Load -> Fwd -> Branch -> Next-PC -> IMEM Addr |
| **8** | `u_dmem/g_bank[2].mem_reg/CLKARDCLK` | `regs_reg_r1_0_31_0_5_i_20/ADDRARDADDR[5]` | 12 | 14.361 | **-5.004** | **-0.504** | Load -> Fwd -> Branch -> Next-PC -> IMEM Addr |
| **9** | `u_dmem/g_bank[2].mem_reg/CLKARDCLK` | `imm_ext_out_reg[31]_i_2/ADDRARDADDR[9]` | 12 | 14.366 | **-5.003** | **-0.503** | Load -> Fwd -> Branch -> Next-PC -> IMEM Addr |
| **10** | `u_dmem/g_bank[2].mem_reg/CLKARDCLK` | `regs_reg_r1_0_31_0_5_i_19/ADDRARDADDR[13]` | 12 | 14.357 | **-4.994** | **-0.494** | Load -> Fwd -> Branch -> Next-PC -> IMEM Addr |

*Evidence*:
- [`top50_10ns.rpt`](file:///C:/Users/sharu/Desktop/gptriscv/files/baseline_results/top50_10ns.rpt#L16-L50): Path 1 slack = -5.060 ns.
- [`top50_14p5ns.rpt`](file:///C:/Users/sharu/Desktop/gptriscv/files/baseline_results/top50_14p5ns.rpt#L16-L50): Path 1 slack = -0.560 ns.
- **Key Observation**: In both reports, all top 50 unique-pin paths originate from `u_dmem/g_bank[2].mem_reg/CLKARDCLK`. The slack difference is exactly $\Delta = 14.500 - 10.000 = 4.500\text{ ns}$ for every single path, confirming the exact same physical routing and placement topologies.

---

## 4. Comprehensive Failing Path Family Classification at 10.0 ns (Task 3)

Across the entire design at $10.000\text{ ns}$, Vivado reported **182 failing endpoints** with a Total Negative Slack (**TNS**) of **$-721.513\text{ ns}$** (documented in [`timing_summary_10ns.rpt`](file:///C:/Users/sharu/Desktop/gptriscv/files/baseline_results/timing_summary_10ns.rpt#L125-L135)).

Every single one of the 182 failing endpoints was extracted and classified into path families by `(startpoint cell -> endpoint cell)`.

### Path Family Classification Table

| Family ID | Path Family (`start -> end`) | Failing Endpoints | Worst Slack (ns) | Best Slack (ns) | Total TNS Contribution (ns) | % of Total TNS | Worst Datapath (ns) |
|:---:|:---|:---:|:---:|:---:|:---:|:---:|:---:|
| **Fam-1** | `dmem -> imem_addr` | 48 | **-5.060** | -4.575 | -231.957 | 32.15% | 14.424 |
| **Fam-2** | `dmem -> ifid_flush` | 64 | **-4.945** | -4.600 | -301.891 | 41.84% | 14.397 |
| **Fam-3** | `dmem -> idex_flush` | 7 | **-4.800** | -4.800 | -33.600 | 4.66% | 14.254 |
| **Fam-4** | `dmem -> pc_reg` | 32 | **-3.852** | -3.415 | -115.808 | 16.05% | 13.772 |
| **Fam-5** | `dmem -> exmem` | 31 | **-2.895** | -0.355 | -38.255 | 5.30% | 12.689 |
| **TOTAL** | *All 5 Families* | **182** | **-5.060** | **-0.355** | **-721.511** | **100.00%** | **14.424** |

*Evidence*:
- Complete dump recorded in [`baseline_results/failing_paths_10ns_classified.csv`](file:///C:/Users/sharu/Desktop/gptriscv/files/baseline_results/failing_paths_10ns_classified.csv).
- Sum of endpoints: $48 + 64 + 7 + 32 + 31 = 182$.
- Sum of TNS: $-721.511\text{ ns}$ (matches Vivado's $-721.513\text{ ns}$ within $0.002\text{ ns}$ floating-point rounding).

---

## 5. Detailed Characteristics & RTL Attribution per Family (Task 4)

| Family | Logic Levels | Worst Logic Delay | Worst Route Delay | Logic % | Route % | Destination Primitive | Responsible RTL Modules & Signals |
|:---|:---:|:---:|:---:|:---:|:---:|:---:|:---|
| **`dmem -> imem_addr`** | 12 | 3.942 ns | 10.482 ns | 27.33% | 72.67% | `RAMB36E1` (`ADDRARDADDR[*]`) | [`data_mem_bram.sv`](file:///C:/Users/sharu/Desktop/riscv/fpgaimpimentation/data_mem_bram.sv#L268) (`mem_rdata_mem`), [`rv32i_core_pipelined_full.sv`](file:///C:/Users/sharu/Desktop/riscv/fpgaimpimentation/rv32i_core_pipelined_full.sv#L210) (`rd1_fwd`), [`alu.sv`](file:///C:/Users/sharu/Desktop/riscv/fpgaimpimentation/alu.sv#L25) / [`branch_jump_unit.sv`](file:///C:/Users/sharu/Desktop/riscv/fpgaimpimentation/branch_jump_unit.sv#L20) (`pc_src_ex`), [`pc_next_gen.sv`](file:///C:/Users/sharu/Desktop/riscv/fpgaimpimentation/pc_next_gen.sv#L15) (`pc_next`), [`instr_mem_bram.sv`](file:///C:/Users/sharu/Desktop/riscv/fpgaimpimentation/instr_mem_bram.sv#L45) (`addr`) |
| **`dmem -> ifid_flush`** | 12 | 3.942 ns | 10.455 ns | 27.38% | 72.62% | `FDRE` (`/R`) | Branch taken flag (`pc_src_ex != 0`) asserted from ALU comparison; drives synchronous reset `if_flush` on IF/ID pipeline registers in [`if_id_reg.sv`](file:///C:/Users/sharu/Desktop/riscv/fpgaimpimentation/if_id_reg.sv#L30) (`pc_plus4_out_reg`, `pc_out_reg`, `instr_out_reg`) |
| **`dmem -> idex_flush`** | 12 | 3.942 ns | 10.312 ns | 27.66% | 72.34% | `FDRE` (`/R`) | Branch taken flag (`pc_src_ex != 0`) drives synchronous reset `id_flush` on ID/EX control registers in [`id_ex_reg.sv`](file:///C:/Users/sharu/Desktop/riscv/fpgaimpimentation/id_ex_reg.sv#L35) (`alu_src_out_reg`, `branch_out_reg`, `jalr_out_reg`, `jump_out_reg`, `mem_we_out_reg`, `reg_we_out_reg`, `mem_to_reg_out_reg`) |
| **`dmem -> pc_reg`** | 12 | 3.942 ns | 9.830 ns | 28.62% | 71.38% | `FDRE` (`/D`) | Branch resolution drives next-PC multiplexer tree `pc_next` into D-inputs of the Program Counter register in [`pc_reg.sv`](file:///C:/Users/sharu/Desktop/riscv/fpgaimpimentation/pc_reg.sv#L15) (`pc_out_reg[*]`) |
| **`dmem -> exmem`** | 13 | 4.853 ns | 7.836 ns | 38.25% | 61.75% | `FDRE` (`/D`) | **Load-to-ALU path**: [`data_mem_bram.sv`](file:///C:/Users/sharu/Desktop/riscv/fpgaimpimentation/data_mem_bram.sv#L268) (`raw_rdata`) -> Byte alignment -> WB forward mux -> 32-bit ALU operation in [`alu.sv`](file:///C:/Users/sharu/Desktop/riscv/fpgaimpimentation/alu.sv#L20) (`alu_result_ex`) -> D-inputs of EX/MEM register [`ex_mem_reg.sv`](file:///C:/Users/sharu/Desktop/riscv/fpgaimpimentation/ex_mem_reg.sv#L25) (`alu_result_out_reg[*]`) |

### Structural Relationship Between Families
Notice that Families 1 through 4 (151 total endpoints) are all branches of the **same physical load-to-branch event**:
- A load instruction in WB forwards data into an EX-stage branch comparison.
- When the branch comparison resolves:
  1. The target address is computed and driven to the **Instruction Memory BRAM address port** (Fam-1: 48 endpoints).
  2. The branch decision flag flushes the **IF/ID pipeline registers** (Fam-2: 64 endpoints).
  3. The branch decision flag flushes the **ID/EX pipeline registers** (Fam-3: 7 endpoints).
  4. The target address is routed to the **PC register** D-inputs (Fam-4: 32 endpoints).

Fam-5 (**`dmem -> exmem`**, 31 endpoints) is fundamentally different: it is the **load-to-ALU** hazard path (e.g., `lw x1, 0(s0)` immediately followed by `addi x2, x1, 5`). It never touches the branch unit, next-PC mux, or instruction memory.

---

## 6. What Happens if the Load-to-Branch Loop is Removed? (Task 5)

### 6.1 If Only the Load-to-Branch Loop is Removed (Fam-1 through Fam-4)
If the RTL is modified to stall or remove the load-to-branch forwarding loop (`dmem -> forward -> branch -> imem_addr / ifid_flush / idex_flush / pc_reg`), the next worst failing family is:

> **Next Worst Family**: **`dmem -> exmem` (Load-to-ALU Forwarding)**  
> - **Number of Failing Endpoints**: **31**  
> - **Actual Worst Slack at 10.0 ns**: **`-2.895 ns`**  
> - **Best Slack in Family at 10.0 ns**: **`-0.355 ns`**  
> - **Data Path Delay**: **`12.689 ns`** (Logic: `4.853 ns` / 38.25%, Route: `7.836 ns` / 61.75%)  
> - **Logic Levels**: **13**  
> - **Worst Startpoint**: `u_dmem/g_bank[2].mem_reg/CLKARDCLK`  
> - **Worst Endpoint**: `u_exmem/alu_result_out_reg[29]/D`  
> - **TNS Contribution**: **`-38.255 ns`**  

*Direct Conclusion*: Stalling load-to-branch alone leaves 31 failing paths at 100 MHz, with a massive setup violation of nearly $2.9\text{ ns}$.

### 6.2 What if ALL Load-Use Paths (`u_dmem`) are Removed? (Hardware Load-Use Stall)
To evaluate whether a generic 1-cycle stall on all load-use dependencies would achieve 100 MHz, a timing query was executed in Vivado setting all paths from `u_dmem` as false paths. 

The resulting timing summary revealed:
- **Design WNS**: **`-4.637 ns`** (Data path delay: $14.052\text{ ns}$)
- **Design TNS**: **`-633.311 ns`**
- **Failing Endpoints**: **175**

> **Underlying Non-DMEM Worst Path**: **`idex -> imem_addr` (Normal Branch Resolution)**  
> - **Source**: `u_idex/rs1_f_out_reg[4]/C` (ID/EX register holding source operand address / value)  
> - **Destination**: `regs_reg_r1_0_31_0_5_i_19/ADDRARDADDR[11]` (IMEM BRAM address)  
> - **Worst Slack at 10.0 ns**: **`-4.637 ns`**  
> - **Data Path Delay**: **`14.052 ns`** (Logic: `3.237 ns` / 23.04%, Route: `10.815 ns` / 76.96%)  
> - **Logic Levels**: **16** (`CARRY4=2 LUT2=1 LUT4=3 LUT5=1 LUT6=9`)  
> - **Path Anatomy**: `ID/EX rs1 index` -> Forwarding condition logic -> EX operand mux -> ALU / Branch comparator -> `pc_target` adder -> `pc_next` mux -> IMEM BRAM address port setup.

*Critical Insight*: Even when the branch operands are already in registers (no load involved), evaluating a branch in EX and driving next-PC combinationally into IMEM BRAM takes **$14.052\text{ ns}$**. In the baseline reports, this path was masked from the top 50 by the slightly longer DMEM path ($14.424\text{ ns}$ vs $14.052\text{ ns}$).

---

## 7. Stage Segment Delay Breakdown (Task 6)

From the exact path report of the critical path ([`worst_path_10ns.rpt`](file:///C:/Users/sharu/Desktop/gptriscv/files/baseline_results/worst_path_10ns.rpt#L30-L75)), the table below breaks down the delay consumed by each logical segment across the composite loop:

$$\text{Data BRAM} \rightarrow \text{Byte Align} \rightarrow \text{Forward Mux} \rightarrow \text{ALU / Branch Compare} \rightarrow \text{Next-PC Mux} \rightarrow \text{Routing to IMEM}$$

### Segment Delay & Cycle Fraction Table

| Pipeline Stage Segment | Cell / Net Resource | Incr Delay (ns) | Logic Delay (ns) | Route Delay (ns) | % of Total Datapath ($14.424\text{ ns}$) | % of $10.0\text{ ns}$ Clock Period | % of $14.5\text{ ns}$ Clock Period |
|:---|:---|:---:|:---:|:---:|:---:|:---:|:---:|
| **1. BRAM Clock-to-Out** | `u_dmem/g_bank[2].mem_reg` (`RAMB36E1` pin `DOADO[7]`) | 2.454 | 2.454 | 0.000 | 17.01% | **24.54%** | 16.92% |
| **2. BRAM Exit Routing** | Net `u_dmem/g_bank[2].mem_reg_n_28` (fanout=4) | 1.316 | 0.000 | 1.316 | 9.12% | **13.16%** | 9.08% |
| **3. Byte Align & Sign Ext** | 2x `LUT6` + nets `mem_reg_0`, `rd2_out_reg[28]` (fo=48) | 2.050 | 0.248 | 1.802 | 14.21% | **20.50%** | 14.14% |
| **4. Forwarding & Operand Mux** | `LUT6` (`rd1_fwd`) + `LUT4` (`alu_a_ex`) + interconnect | 1.573 | 0.248 | 1.325 | 10.91% | **15.73%** | 10.85% |
| **5. ALU & Branch Compare** | 4x `LUT6` (`alu_result_out[*]`) comparator tree + route | 3.890 | 0.496 | 3.394 | 26.97% | **38.90%** | 26.83% |
| **6. Next-PC Generation & Mux** | 3x `LUT6` + 1x `LUT5` (`pc_next` mux tree & adder) | 2.077 | 0.496 | 1.581 | 14.40% | **20.77%** | 14.32% |
| **7. Routing to IMEM Address** | Net `u_idex_n_358` (fanout=4, across chip to BRAM tile) | 1.063 | 0.000 | 1.063 | 7.37% | **10.63%** | 7.33% |
| **TOTAL DATAPATH DELAY** | **12 Logic Levels, 13 Routing Nets** | **14.424** | **3.942** | **10.482** | **100.00%** | **144.24%** | **99.48%** |
| *Library Setup Requirement* | `regs_reg_r1_0_31_0_5_i_19` (`RAMB36E1` pin `ADDRARDADDR[11]`) | 0.566 | 0.566 | 0.000 | ?" | **5.66%** | 3.90% |

### Key Observations
1. **ALU & Branch Compare** is the single largest segment delay (**$3.890\text{ ns}$**, $38.90\%$ of a $10\text{ ns}$ cycle), consisting of 4 chained LUT6s and high inter-slice routing delay.
2. **BRAM Clock-to-Out + Net Exit** consumes **$3.770\text{ ns}$** ($37.70\%$ of the cycle).
3. **Routing Overhead Dominates**: Routing accounts for **$72.67\%$ ($10.482\text{ ns}$)** of the total datapath delay because the signal must traverse from the bottom Block RAM tile column (`RAMB36_X0Y3`), through the central slice switchboxes, and back to another Block RAM tile (`RAMB36_X0Y9`).

---

## 8. Final Verdict

> **Is the load-to-branch stall alone enough for 100 MHz?**  
> **No.** Although stalling the load-to-branch condition eliminates the single worst critical path (slack $-5.060\text{ ns}$), it is completely insufficient for 100 MHz because two independent, highly violating path families remain:  
> 1. **Load-to-ALU Forwarding (`dmem -> exmem`)**: When an arithmetic or logical instruction immediately follows a load, forwarding aligned load data through the ALU into the EX/MEM pipeline register requires $12.689\text{ ns}$, leaving 31 failing endpoints with a worst slack of **$-2.895\text{ ns}$** (achieving at best $\sim 78.8\text{ MHz}$).  
> 2. **Non-Load Branch Resolution (`idex -> imem_addr`)**: Even if all load-use hazards are stalled for a full cycle, evaluating branch comparisons in the EX stage and driving `pc_next` combinationally across the chip into the Instruction Memory Block RAM address port takes $14.052\text{ ns}$ across 16 logic levels, creating 175 failing endpoints with a worst slack of **$-4.637\text{ ns}$** (limiting frequency to $\sim 71.2\text{ MHz}$).  
> Therefore, achieving 100 MHz ($10.0\text{ ns}$) requires both a general 1-cycle load-use hazard stall in the Hazard Detection Unit AND a architectural decoupling of the branch target from the Instruction Memory synchronous read address (e.g., predicting next-PC / registering branch target or moving branch resolution to ID).

---

## 9. Verification Matrix

| Claim / Metric | Status | Evidence / Artifact Source | Notes |
|:---|:---:|:---|:---|
| Baseline snapshot archived | **VERIFIED** | [`baseline_results/v0_baseline/`](file:///C:/Users/sharu/Desktop/gptriscv/files/baseline_results/v0_baseline/) | Contains 19 SV RTL files, 15 .rpt files, run script, README |
| Top 50 failing paths at 10.0 ns & 14.5 ns | **VERIFIED** | [`top50_10ns.rpt`](file:///C:/Users/sharu/Desktop/gptriscv/files/baseline_results/top50_10ns.rpt), [`top50_14p5ns.rpt`](file:///C:/Users/sharu/Desktop/gptriscv/files/baseline_results/top50_14p5ns.rpt) | Generated with `report_timing -max_paths 50 -unique_pins` |
| Total failing endpoints = 182 | **VERIFIED** | [`timing_summary_10ns.rpt`](file:///C:/Users/sharu/Desktop/gptriscv/files/baseline_results/timing_summary_10ns.rpt#L125) & [`failing_paths_10ns_classified.csv`](file:///C:/Users/sharu/Desktop/gptriscv/files/baseline_results/failing_paths_10ns_classified.csv) | Exact match: 182 endpoints, TNS $-721.513\text{ ns}$ |
| All 182 endpoints start at `u_dmem` | **VERIFIED** | [`failing_paths_10ns_classified.csv`](file:///C:/Users/sharu/Desktop/gptriscv/files/baseline_results/failing_paths_10ns_classified.csv) | In unique-pin reporting, DMEM launch delay dominates all 182 endpoints |
| 5 Path families categorized | **VERIFIED** | Section 4 table above | Fam-1 (48), Fam-2 (64), Fam-3 (7), Fam-4 (32), Fam-5 (31) = 182 |
| `dmem -> exmem` worst slack = -2.895 ns | **VERIFIED** | Vivado `report_timing -from [get_cells u_dmem/*] -to [get_cells u_exmem/*]` | Endpoint: `u_exmem/alu_result_out_reg[29]/D`, delay $12.689\text{ ns}$ |
| Non-load branch worst slack = -4.637 ns | **VERIFIED** | Vivado `report_timing` with DMEM false path | Source: `u_idex/rs1_f_out_reg[4]/C`, delay $14.052\text{ ns}$, 16 levels |
| Cycle time segment breakdown | **VERIFIED** | [`worst_path_10ns.rpt`](file:///C:/Users/sharu/Desktop/gptriscv/files/baseline_results/worst_path_10ns.rpt#L30-L75) | Picosecond-level reconstruction matching total $14.424\text{ ns}$ |
| Read-only constraint preserved | **VERIFIED** | Git & file system check | Zero RTL, XDC, or testbench files modified |
