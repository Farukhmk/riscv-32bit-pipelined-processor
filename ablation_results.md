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
