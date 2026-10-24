# Ablation Study: Quantitative Architectural Decomposition

**Date:** October 24, 2026  
**Target Device:** Xilinx Artix-7 `xc7a100tcsg324-1`  
**Toolchain:** Vivado v2025.1 (win64) / Verilator 5.032 / GCC 14.2.0  
**Status:** In Progress (Variant 1: `ablation-no-fix2` Complete)

---

## 1. Executive Overview

This document presents the systematic empirical ablation of the microarchitectural optimizations applied from `v0_baseline` to `fix3b2-no-ex-dependency`:
1. **`ablation-no-fix2`** (LOO Variant): Full Fix 3B' without Fix 2 registered load forwarding (F1 + F3A + F3B'). Restores 1-cycle combinational load-use forwarding from Block RAM.
2. **`ablation-fix3a-alone`** (Bottom-Up Single-Fix Variant): `v0_baseline` with only the Fix 3A dedicated parallel branch comparator.
3. **`ablation-no-fix3a`** (LOO Variant): Full Fix 3B' without Fix 3A dedicated branch comparator (F1 + F2 + F3B'). Reverts branch evaluation to the ALU subtractor.
4. **`fix2-alone`** (Optional Bottom-Up Single-Fix Variant): Registered load forwarding directly on `v0_baseline`.

---

## 2. Timing Sweep & Implementation Results

### 2.1 Complete Directive Sweep Table

| Variant | Period (ns) | Directive | WNS (ns) | TNS (ns) | Failing Endpoints | LUTs | FFs | Power (W) | Status |
|:---|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|
| `ablation-no-fix2` | 15.0 | Default | +2.228 | 0.000 | 0 | 1167 | 520 | 0.137 | **MET** |
| `ablation-no-fix2` | 12.5 | ExtraTimingOpt | +0.374 | 0.000 | 0 | 1169 | 520 | 0.148 | **MET** |
| `ablation-no-fix2` | 12.0 | ExtraTimingOpt | +0.304 | 0.000 | 0 | 1191 | 520 | 0.152 | **MET** |
| `ablation-no-fix2` | 11.5 | ExtraTimingOpt | +0.345 | 0.000 | 0 | 1197 | 520 | 0.152 | **MET** |
| `ablation-no-fix2` | 11.0 | ExtraTimingOpt | +0.271 | 0.000 | 0 | 1213 | 520 | 0.158 | **MET** |
| `ablation-no-fix2` | 10.5 | ExtraTimingOpt | +0.108 | 0.000 | 0 | 1241 | 520 | 0.161 | **MET** |
| `ablation-no-fix2` | **10.0** | **ExtraTimingOpt** | **+0.231** | **0.000** | **0** | **1240** | **520** | **0.162** | **MET (All-3 Pass)** |
| `ablation-no-fix2` | **10.0** | **Explore** | **+0.133** | **0.000** | **0** | **1236** | **520** | **0.162** | **MET (All-3 Pass)** |
| `ablation-no-fix2` | **10.0** | **Default** | **+0.040** | **0.000** | **0** | **1237** | **520** | **0.163** | **MET (All-3 Pass)** |
| `ablation-no-fix2` | **9.5** | **Explore** | **+0.010** | **0.000** | **0** | **1245** | **528** | **0.168** | **MET (Best-of-3)** |
| `ablation-no-fix2` | 9.5 | ExtraTimingOpt | -0.012 | -0.012 | 1 | 1255 | 528 | 0.172 | FAIL |
| `ablation-no-fix2` | 9.5 | Default | -0.121 | -0.818 | 12 | 1251 | 528 | 0.168 | FAIL |
| `ablation-fix3a-alone` | 15.0 | Default | +0.991 | 0.000 | 0 | 1100 | 487 | 0.137 | **MET** |
| `ablation-fix3a-alone` | 14.5 | ExtraTimingOpt | +0.621 | 0.000 | 0 | 1105 | 487 | 0.139 | **MET** |
| `ablation-fix3a-alone` | 14.0 | ExtraTimingOpt | +0.278 | 0.000 | 0 | 1107 | 487 | 0.142 | **MET** |
| `ablation-fix3a-alone` | 13.5 | ExtraTimingOpt | +0.248 | 0.000 | 0 | 1112 | 487 | 0.143 | **MET** |
| `ablation-fix3a-alone` | 13.0 | ExtraTimingOpt | +0.131 | 0.000 | 0 | 1115 | 487 | 0.145 | **MET** |
| `ablation-fix3a-alone` | 12.5 | ExtraTimingOpt | +0.058 | 0.000 | 0 | 1117 | 487 | 0.148 | **MET** |
| `ablation-fix3a-alone` | 12.0 | ExtraTimingOpt | +0.046 | 0.000 | 0 | 1147 | 487 | 0.150 | **MET** |
| `ablation-fix3a-alone` | **11.5** | **ExtraTimingOpt** | **+0.050** | **0.000** | **0** | **1177** | **487** | **0.153** | **MET (All-3 Pass)** |
| `ablation-fix3a-alone` | **11.5** | **Explore** | **+0.029** | **0.000** | **0** | **1166** | **487** | **0.150** | **MET (All-3 Pass)** |
| `ablation-fix3a-alone` | **11.5** | **Default** | **+0.014** | **0.000** | **0** | **1184** | **487** | **0.152** | **MET (All-3 Pass)** |
| `ablation-fix3a-alone` | **11.0** | **ExtraTimingOpt** | **+0.055** | **0.000** | **0** | **1188** | **487** | **0.156** | **MET (Best-of-3)** |
| `ablation-fix3a-alone` | 11.0 | Explore | -0.037 | -0.082 | 3 | 1214 | 487 | 0.155 | FAIL |
| `ablation-fix3a-alone` | 11.0 | Default | -0.121 | -0.527 | 8 | 1207 | 487 | 0.156 | FAIL |
| `ablation-fix3a-alone` | 10.5 | ExtraTimingOpt | -1.059 | -40.873 | 51 | 1217 | 487 | 0.159 | FAIL |
| `ablation-fix3a-alone` | 10.5 | Explore | -0.216 | -1.943 | 21 | 1250 | 487 | 0.160 | FAIL |
| `ablation-fix3a-alone` | 10.5 | Default | -0.271 | -4.213 | 30 | 1205 | 487 | 0.160 | FAIL |
| `ablation-no-fix3a` | 15.0 | Default | +2.349 | 0.000 | 0 | 1066 | 552 | 0.137 | **MET** |
| `ablation-no-fix3a` | 11.0 | ExtraTimingOpt | +0.158 | 0.000 | 0 | 1074 | 552 | 0.153 | **MET** |
| `ablation-no-fix3a` | 10.5 | ExtraTimingOpt | +0.265 | 0.000 | 0 | 1098 | 552 | 0.154 | **MET** |
| `ablation-no-fix3a` | **10.0** | **ExtraTimingOpt** | **+0.125** | **0.000** | **0** | **1116** | **560** | **0.158** | **MET (All-3 Pass)** |
| `ablation-no-fix3a` | **10.0** | **Explore** | **+0.006** | **0.000** | **0** | **1109** | **552** | **0.156** | **MET (All-3 Pass)** |
| `ablation-no-fix3a` | **10.0** | **Default** | **+0.197** | **0.000** | **0** | **1108** | **552** | **0.156** | **MET (All-3 Pass)** |
| `ablation-no-fix3a` | **9.5** | **ExtraTimingOpt** | **+0.040** | **0.000** | **0** | **1124** | **568** | **0.164** | **MET (Best-of-3)** |
| `ablation-no-fix3a` | 9.5 | Explore | +0.005 | 0.000 | 0 | 1128 | 552 | 0.162 | **MET** |
| `ablation-no-fix3a` | 9.5 | Default | -0.258 | -0.258 | 1 | 1124 | 552 | 0.162 | FAIL |
| `ablation-no-fix3a` | 9.0 | ExtraTimingOpt | -0.097 | -0.097 | 1 | 1126 | 568 | 0.167 | FAIL |
| `ablation-no-fix3a` | 9.0 | Explore | -0.231 | -0.231 | 1 | 1123 | 568 | 0.166 | FAIL |
| `ablation-no-fix3a` | 9.0 | Default | -0.282 | -0.282 | 1 | 1118 | 568 | 0.166 | FAIL |

---

## 3. Workload Performance & Cycle Reconciliation

All simulation runs strictly verified against reference baseline dumps with $Gap = 0$:
- `tests.c`: 44/44 individual checks passed, exit 0, commit trace, regfile, mem dump 100% bit-for-bit identical to baseline.
- Directed Hazard Tests: All 22 tests in `hazard_test.S` passed (0 errors).

| Variant | Workload | Retired Inst | Total Cycles | CPI | Load-Use Stalls | Control Lost Cyc | Startup | Reconciled | Gap | CRC32 | Exit |
|:---|:---|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|
| `ablation-no-fix2` | **Dhrystone** | 196,382 | 300,675 | 1.531072 | 11,825 | 92,464 | +4 | 300,675 | **0** | `0x48a37869` | 0 |
| `ablation-no-fix2` | **Snake** | 11,555,161 | 18,794,851 | 1.626533 | 1,281,590 | 5,958,096 | +4 | 18,794,851 | **0** | `0xecacf0d1` | 0 |
| `ablation-no-fix2` | **CoreMark** | 92,472,291 | 149,282,791 | 1.614352 | 2,415,099 | 54,395,397 | +4 | 149,282,791 | **0** | `0x623ee01d` | 0 |
| `ablation-fix3a-alone` | **Dhrystone** | 196,382 | 273,371 | 1.392037 | 11,825 | 65,160 | +4 | 273,371 | **0** | `0x48a37869` | 0 |
| `ablation-fix3a-alone` | **Snake** | 11,555,161 | 17,333,139 | 1.500034 | 1,281,590 | 4,496,384 | +4 | 17,333,139 | **0** | `0xecacf0d1` | 0 |
| `ablation-fix3a-alone` | **CoreMark** | 92,472,291 | 131,612,584 | 1.423265 | 2,415,099 | 36,725,190 | +4 | 131,612,584 | **0** | `0x623ee01d` | 0 |
| `ablation-no-fix3a` | **Dhrystone** | 196,382 | 313,057 | 1.594123 | 24,082 | 92,589 | +4 | 313,057 | **0** | `0x48a37869` | 0 |
| `ablation-no-fix3a` | **Snake** | 11,555,161 | 20,407,718 | 1.766113 | 2,889,970 | 5,962,583 | +4 | 20,407,718 | **0** | `0xecacf0d1` | 0 |
| `ablation-no-fix3a` | **CoreMark** | 92,472,291 | 152,658,629 | 1.650858 | 5,790,668 | 54,395,666 | +4 | 152,658,629 | **0** | `0x623ee01d` | 0 |

---

## 4. Architectural Characterization & Critical Path

### `ablation-no-fix2`
- **All-Three-Pass Fmax**: **100.00 MHz (10.0 ns)**
- **Best-of-Three Fmax**: **105.26 MHz (9.5 ns)** (via Explore)
- **Limiting Path Family**: `MEM->EX Cross-Stage Forwarding (Unflopped Load)`
- **Worst Path at All-Three-Pass Period (10.0 ns ExtraTimingOpt)**:
  - **Startpoint**: `u_dmem/g_bank[2].mem_reg/CLKARDCLK` (BRAM clock-to-out)
  - **Endpoint**: `u_exmem/alu_result_out_reg[7]/D` (EX/MEM register)
  - **Data Path Delay**: 9.691 ns (Logic: 3.446 ns [35.56%], Route: 6.245 ns [64.44%], 8 logic levels)
  - **RTL Signal Sequence**: `dmem_rdata -> memwb/fwd -> alu_a_ex/alu_b_ex -> ALU/BJU -> alu_result_out`
- **Throughput (MIPS)**:
  - **Dhrystone**: Best = **68.75 MIPS**, All-3 = **65.31 MIPS**
  - **Snake**: Best = **64.72 MIPS**, All-3 = **61.48 MIPS**
  - **CoreMark**: Best = **65.20 MIPS**, All-3 = **61.94 MIPS**

### `ablation-fix3a-alone`
- **All-Three-Pass Fmax**: **86.96 MHz (11.5 ns)**
- **Best-of-Three Fmax**: **90.91 MHz (11.0 ns)** (via ExtraTimingOpt)
- **Limiting Path Family**: `EX->IF Combinational Branch Redirect Loop`
- **Worst Path at All-Three-Pass Period (11.5 ns ExtraTimingOpt)**:
  - **Startpoint**: `u_memwb/rd_f_out_reg[1]/C` (MEM/WB register)
  - **Endpoint**: `regs_reg_r1_0_31_0_5_i_20/ADDRARDADDR[3]` (IMEM address port)
  - **Data Path Delay**: 10.868 ns (Logic: 2.069 ns [19.04%], Route: 8.799 ns [80.96%], 10 logic levels)
  - **RTL Signal Sequence**: `rd_f_out -> fwd -> comparator -> taken -> pc_next -> imem_addr`
- **Throughput (MIPS)**:
  - **Dhrystone**: Best = **65.31 MIPS**, All-3 = **62.47 MIPS**
  - **Snake**: Best = **60.60 MIPS**, All-3 = **57.97 MIPS**
  - **CoreMark**: Best = **63.87 MIPS**, All-3 = **61.10 MIPS**

### `ablation-no-fix3a`
- **All-Three-Pass Fmax**: **100.00 MHz (10.0 ns)**
- **Best-of-Three Fmax**: **105.26 MHz (9.5 ns)** (via ExtraTimingOpt)
- **Limiting Path Family**: `EX ALU Subtraction to Branch Compare`
- **Worst Path at All-Three-Pass Period (10.0 ns ExtraTimingOpt)**:
  - **Startpoint**: `u_idex/rs1_f_out_reg[0]/C` (ID/EX register)
  - **Endpoint**: `redirect_taken_mem_reg/D` (registered MEM redirect flip-flop)
  - **Data Path Delay**: 9.828 ns (Logic: 1.944 ns [19.78%], Route: 7.884 ns [80.22%], 12 logic levels)
  - **RTL Signal Sequence**: `rs1_f_out -> fwd -> alu_a_ex -> ALU sub -> BJU taken -> redirect_taken_mem`
- **Throughput (MIPS)**:
  - **Dhrystone**: Best = **66.03 MIPS**, All-3 = **62.73 MIPS**
  - **Snake**: Best = **59.60 MIPS**, All-3 = **56.62 MIPS**
  - **CoreMark**: Best = **63.76 MIPS**, All-3 = **60.57 MIPS**
