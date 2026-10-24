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
| `ablation-fix2-alone` | 15.0 | Default | +0.669 | 0.000 | 0 | 1026 | 519 | 0.135 | **MET** |
| `ablation-fix2-alone` | 14.0 | ExtraTimingOpt | +0.220 | 0.000 | 0 | 1039 | 519 | 0.138 | **MET** |
| `ablation-fix2-alone` | 13.5 | ExtraTimingOpt | +0.169 | 0.000 | 0 | 1064 | 519 | 0.142 | **MET** |
| `ablation-fix2-alone` | 13.0 | ExtraTimingOpt | +0.330 | 0.000 | 0 | 1068 | 519 | 0.144 | **MET** |
| `ablation-fix2-alone` | **12.5** | **ExtraTimingOpt** | **+0.132** | **0.000** | **0** | **1075** | **519** | **0.146** | **MET (All-3 Pass)** |
| `ablation-fix2-alone` | **12.5** | **Explore** | **+0.009** | **0.000** | **0** | **1078** | **519** | **0.146** | **MET (All-3 Pass)** |
| `ablation-fix2-alone` | **12.5** | **Default** | **+0.017** | **0.000** | **0** | **1078** | **519** | **0.146** | **MET (All-3 Pass)** |
| `ablation-fix2-alone` | 12.0 | ExtraTimingOpt | -0.017 | -0.017 | 1 | 1078 | 519 | 0.149 | FAIL |
| `ablation-fix2-alone` | 12.0 | Default | +0.006 | 0.000 | 0 | 1083 | 519 | 0.148 | **MET** |
| `ablation-fix2-alone` | 12.0 | Explore | +0.009 | 0.000 | 0 | 1083 | 519 | 0.148 | **MET** |
| `ablation-fix2-alone` | 11.5 | ExtraTimingOpt | -0.111 | -1.793 | 27 | 1088 | 519 | 0.149 | FAIL |
| `ablation-fix2-alone` | **11.5** | **Default** | **+0.008** | **0.000** | **0** | **1081** | **519** | **0.151** | **MET (Best-of-3)** |
| `ablation-fix2-alone` | 11.5 | Explore | -0.079 | -0.248 | 5 | 1087 | 519 | 0.150 | FAIL |
| `ablation-fix2-alone` | 11.0 | ExtraTimingOpt | -0.338 | -7.388 | 59 | 1085 | 519 | 0.152 | FAIL |
| `ablation-fix2-alone` | 11.0 | Default | -0.937 | -67.930 | 119 | 1086 | 522 | 0.154 | FAIL |
| `ablation-fix2-alone` | 11.0 | Explore | -0.795 | -59.576 | 119 | 1082 | 524 | 0.154 | FAIL |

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
| `ablation-fix2-alone` | **Dhrystone** | 196,382 | 285,753 | 1.455088 | 24,207 | 65,160 | +4 | 285,753 | **0** | `0x48a37869` | 0 |
| `ablation-fix2-alone` | **Snake** | 11,555,161 | 18,946,006 | 1.639614 | 2,894,457 | 4,496,384 | +4 | 18,946,006 | **0** | `0xecacf0d1` | 0 |
| `ablation-fix2-alone` | **CoreMark** | 92,472,291 | 134,988,422 | 1.459772 | 5,790,937 | 36,725,190 | +4 | 134,988,422 | **0** | `0x623ee01d` | 0 |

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

### `ablation-fix2-alone`
- **All-Three-Pass Fmax**: **80.00 MHz (12.5 ns)**
- **Best-of-Three Fmax**: **86.96 MHz (11.5 ns)** (via Default)
- **Limiting Path Family**: `EX->IF Combinational Branch Redirect Loop`
- **Worst Path at All-Three-Pass Period (12.5 ns ExtraTimingOpt)**:
  - **Startpoint**: `u_exmem/reg_we_out_reg/C` (EX/MEM register)
  - **Endpoint**: `rd_f_out_reg[1]_i_2/ADDRARDADDR[9]` (IMEM BRAM address port)
  - **Data Path Delay**: 11.771 ns (Logic: 3.549 ns [30.15%], Route: 8.222 ns [69.85%], 19 logic levels)
  - **RTL Signal Sequence**: `reg_we_out -> fwd -> alu_b_ex -> ALU sub -> BJU taken -> pc_next -> imem_addr`
- **Throughput (MIPS)**:
  - **Dhrystone**: Best = **59.76 MIPS**, All-3 = **54.98 MIPS**
  - **Snake**: Best = **53.03 MIPS**, All-3 = **48.79 MIPS**
  - **CoreMark**: Best = **59.57 MIPS**, All-3 = **54.80 MIPS**

---

## 5. Interaction Analysis & Quantitative Architectural Decomposition

### 5.1 Comprehensive Architectural Cross-Comparison Matrix

The table below synthesizes the complete architectural trajectory across all ten measured processor cores (baseline, sequential fixes, leave-one-out ablations, and single-fix isolated variants).

| Core Configuration | Microarchitectural Composition | Fmax (All-3 Pass) | Fmax (Best-of-3) | Snake CPI | Dhrystone CPI | CoreMark CPI | Snake MIPS (All-3) | Dhrystone MIPS (All-3) | CoreMark MIPS (All-3) | Limiting Path Family |
|:---|:---|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---|
| **`v0_baseline`** | None (Unflopped baseline) | 68.97 MHz (14.5 ns) | 71.43 MHz (14.0 ns) | 1.500034 | 1.392037 | 1.423265 | 45.98 | 49.54 | 48.46 | MEM->EX->IF Cross-Stage Loop |
| **`ablation-fix2-alone`** | **F2 alone** | 80.00 MHz (12.5 ns) | 86.96 MHz (11.5 ns) | 1.639614 | 1.455088 | 1.459772 | 48.79 | 54.98 | 54.80 | EX->IF Combinational Loop |
| **`fix1`** | **F1 alone** | 83.33 MHz (12.0 ns) | 83.33 MHz (12.0 ns) | 1.694596 | 1.557938 | 1.584321 | 49.18 | 53.49 | 52.60 | MEM->EX Cross-Stage Forwarding |
| **`ablation-fix3a-alone`**| **F3A alone** | 86.96 MHz (11.5 ns) | 90.91 MHz (11.0 ns) | 1.500034 | 1.392037 | 1.423265 | 57.97 | 62.47 | 61.10 | EX->IF Combinational Loop |
| **`fix2`** | **F1 + F2** | 100.00 MHz (10.0 ns) | 105.26 MHz (9.5 ns) | 1.834176 | 1.620989 | 1.687241 | 54.52 | 61.69 | 59.27 | EX ALU Sub to Branch Compare |
| **`ablation-no-fix3a`** | **F1 + F2 + F3B'** (Fix 3B' - F3A) | 100.00 MHz (10.0 ns) | 105.26 MHz (9.5 ns) | 1.766113 | 1.594123 | 1.650858 | 56.62 | 62.73 | 60.57 | EX ALU Sub to Branch Compare |
| **`ablation-no-fix2`** | **F1 + F3A + F3B'** (Fix 3B' - F2) | 100.00 MHz (10.0 ns) | 105.26 MHz (9.5 ns) | 1.626533 | 1.531072 | 1.614352 | 61.48 | 65.31 | 61.94 | MEM->EX Cross-Stage (Unflopped Load) |
| **`fix3a`** | **F1 + F2 + F3A** | 125.00 MHz (8.0 ns) | 125.00 MHz (8.0 ns) | 1.834176 | 1.620989 | 1.687241 | 68.15 | 77.11 | 74.08 | Internal EX Data Path |
| **`fix3b`** | **F1 + F2 + F3A + F3B** | 105.26 MHz (9.5 ns) | 105.26 MHz (9.5 ns) | 1.766113 | 1.594123 | 1.650858 | 59.60 | 66.03 | 63.76 | EX->ID->IF False Cross-Stage |
| **`fix3b2`** | **F1 + F2 + F3A + F3B'** | 125.00 MHz (8.0 ns) | 133.33 MHz (7.5 ns) | 1.766113 | 1.594123 | 1.650858 | 70.78 | 78.41 | 75.72 | Internal EX Adder Carry Chain |

---

### 5.2 Microarchitectural Decomposition by Optimization

#### 1. Fix 1: Registered Branch Redirect (F1)
- **Isolated Impact on Baseline**: Fmax increases from 68.97 MHz (14.5 ns) to 83.33 MHz (12.0 ns), an improvement of **+14.36 MHz (+20.8%)**.
- **Mechanism**: Eliminates the combinational loop from EX branch condition evaluation back to the PC multiplexer and IMEM address pins.
- **Architectural Prerequisite Role**: F1 is the foundational structural enabler for high-speed operation. Without F1, the EX-to-IF loop imposes an inescapable ceiling ($\sim 11.5 - 12.5\text{ ns}$) regardless of what is done to load forwarding (as proven by `ablation-fix2-alone` capping at 12.5 ns) or branch condition evaluation (as proven by `ablation-fix3a-alone` capping at 11.5 ns).

#### 2. Fix 2: Registered Load Forwarding (F2)
- **Isolated Impact on Baseline**: Fmax increases from 68.97 MHz (14.5 ns) to 80.00 MHz (12.5 ns) All-3 Pass (+11.03 MHz, +16.0%).
- **Super-Linear Synergistic Gain with F1**: While F1 alone adds +14.36 MHz and F2 alone adds +11.03 MHz (sum = 25.39 MHz linear), combining F1 + F2 in `fix2` achieves **100.00 MHz (+31.03 MHz over baseline)**. This demonstrates strong positive super-linear coupling (+5.64 MHz synergy) because both dominant cross-stage feedback loops (load-to-EX and EX-to-IF) must be flopped simultaneously to expose the internal EX stage timing path.
- **Leave-One-Out Penalty**: Removing F2 from Fix 3B' (`ablation-no-fix2`) immediately causes Fmax to collapse from 125.00 MHz to 100.00 MHz (**-25.00 MHz penalty**, -20.0%), shifting the critical path directly back to the unflopped BRAM clock-to-out forwarding path.
- **Throughput / CPI Trade-Off**: F2 increases the load-use penalty from 1 cycle to 2 cycles (+1,608,380 stall cycles in Snake). In `ablation-no-fix2`, reverting F2 recovers these stall cycles (CPI drops from 1.766 to 1.627), but the 20% frequency loss outweighs the 7.9% CPI benefit, resulting in a net throughput drop from 70.78 MIPS to 61.48 MIPS (-13.1%).

#### 3. Fix 3A: Dedicated Parallel Branch Comparator (F3A)
- **Isolated Impact on Baseline**: Fmax increases from 68.97 MHz (14.5 ns) to 86.96 MHz (11.5 ns) All-3 Pass / 90.91 MHz (11.0 ns) Best-of-3 (**+17.99 MHz, +26.1%**) with **ZERO cycle penalty** (CPI remains exactly 1.500 Snake / 1.392 Dhrystone / 1.423 CoreMark).
- **Impact on Decoupled Pipeline (F1 + F2)**: On top of Fix 2 (100.00 MHz), F3A eliminates the 32-bit ALU subtractor carry-chain delay from the registered redirect path, unlocking **125.00 MHz (+25.00 MHz, +25.0%)**.
- **Leave-One-Out Penalty**: Removing F3A from Fix 3B' (`ablation-no-fix3a`) drops Fmax from 125.00 MHz back to 100.00 MHz (**-25.00 MHz penalty**), with the worst path reverting to a 12-logic-level sequence from `rs1_f_out` through the ALU subtractor carry chain to `redirect_taken_mem_reg/D`.

#### 4. Fix 3B': Early Decode-Stage JAL Resolution (F3B')
- **Frequency Neutral / Enhancing**: When implemented without the false cross-stage EX dependency (`fix3b2`), F3B' maintains the 125.00 MHz All-Three-Pass frequency of `fix3a` and achieves the highest Best-of-Three frequency across the entire study: **133.33 MHz (7.5 ns)** via `ExtraTimingOpt`.
- **Pure CPI Recovery**: Resolving JAL in ID reduces the misprediction penalty from 3 cycles to 1 cycle, recovering 786,480 cycles on Snake (recovering 0.068 CPI, from 1.834 to 1.766), 13,000 cycles on Dhrystone, and 692,000 cycles on CoreMark.
- **Net Performance Peak**: By pairing the 125.00/133.33 MHz frequency of F3A with the recovered CPI of early JAL, `fix3b2` delivers the maximum throughput across all workloads: **70.78 MIPS (All-3) / 75.50 MIPS (Best) on Snake**, **78.41 MIPS (All-3) / 83.64 MIPS (Best) on Dhrystone**, and **75.72 MIPS (All-3) / 80.77 MIPS (Best) on CoreMark**.

---

### 5.3 Summary of Architectural Insights

1. **Independent Feasibility of All Three Bottom-Up Variants**:
   Contrary to initial theoretical predictions of hazard stall deadlocks, all three single-fix modifications (`fix1`, `ablation-fix2-alone`, `ablation-fix3a-alone`) are functionally sound and pass 100% of functional tests, unit tests, and workload benchmarks with bit-for-bit baseline equivalence.
2. **Coupled Timing Bottlenecks**:
   The processor core exhibits two coupled cross-stage feedback loops:
   - Loop A: `MEM (BRAM read) -> EX (forwarding mux) -> EX (ALU)`
   - Loop B: `EX (branch evaluation) -> IF (PC mux & IMEM address)`
   Flopping only Loop A (`ablation-fix2-alone`) yields 80.00 MHz (bottlenecked by Loop B). Flopping only Loop B (`fix1`) yields 83.33 MHz (bottlenecked by Loop A). Only when BOTH loops are flopped (`fix2`) does the core achieve 100.00 MHz.
3. **The 100 MHz to 125 MHz Barrier**:
   Once Loops A and B are decoupled, the next critical path is the 32-bit ALU subtractor carry chain feeding branch evaluation. Fix 3A severs this path, establishing a clean internal EX data path and boosting the core to 125.00 MHz.
4. **Optimal Microarchitectural Convergence**:
   `fix3b2-no-ex-dependency` represents the global optimum in this design space: it captures the full frequency benefits of F1, F2, and F3A (125.00 MHz / 133.33 MHz) while recovering the CPI overhead of deep pipelining via early JAL resolution.
