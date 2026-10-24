# Workload Results, Methodology & Multi-Benchmark Cycle Accounting

**Date:** October 24, 2026  
**Repository:** WSL `/mnt/c/Users/sharu/Desktop/riscv/fpgaimpimentation`, Windows mirror `C:\Users\sharu\Desktop\gptriscv\files`  
**Active Branch:** `fix3b2-no-ex-dependency` (Release Tag: `v-final-fix3b2`)  
**Simulated Variants:** `v0_baseline`, `fix1-registered-branch-redirect`, `fix2-registered-load-forwarding`, `fix3a-branch-comparator`, `fix3b-decode-jal`, `fix3b2-no-ex-dependency`  
**Artifacts Generated:** `analysis/workload_results.csv`, `workload_results.md`

---

## 1. Executive Summary

This report documents the cycle-accurate behavioral evaluation, formal cycle accounting, and performance characterization of all six core pipeline variants across three distinct bare-metal workloads:
1. **Dhrystone 2.1** (deterministic 500-run bare-metal port, 196,382 instructions).
2. **Snake** (canonical game benchmark, 11,555,161 instructions).
3. **CoreMark 1.0** (EEMBC bare-metal port, 92,472,291 instructions).

### Key Takeaways
- **Zero-Discrepancy Cycle Accounting**: Across all 18 simulation runs (3 workloads $\times$ 6 variants), every single clock cycle is mathematically accounted for down to the individual clock edge with **zero gap** ($Gap = 0$):
  $$\text{Total Cycles} = \text{Retired Instructions} + \text{Load-Use Stall Cycles} + \text{Control Penalty Cycles} + 4$$
- **Rigorous Derivation of Pipeline Startup / Termination (+4 Cycles)**: Derived directly from the testbench cycle counter logic (`tb_workload_profile.sv`) and hardware pipeline fill/drain physics.
- **Bit-for-Bit Deterministic Equivalence**: Console CRC32 checksums and exit codes are **100% identical** across all six core variants for all three workloads:
  - **Dhrystone CRC32**: `0x48a37869` (Exit code: `0`, Validation: PASSED)
  - **Snake CRC32**: `0xecacf0d1` (Exit code: `0`, Validation: PASSED)
  - **CoreMark CRC32**: `0x623ee01d` (Exit code: `0`, Validation: PASSED)
- **CoreMark Binary Fit Verified**: CoreMark was successfully ported and built with the existing bare-metal toolchain. At `-O2`, it consumes 12,064 bytes `.text` (< 16 KB IMEM) and 4,036 bytes `.data`+`.bss` (< 16 KB DMEM). At `-Os`, it occupies 9,876 bytes `.text` and 4,036 bytes `.data`+`.bss`.

---

## 2. Experimental Methodology

To ensure strict scientific reproducibility and fidelity to the physical hardware contract, all benchmarks are compiled and executed under identical bare-metal conditions.

### 2.1 Compiler Toolchain & Flags
- **Cross Compiler**: `riscv64-unknown-elf-gcc (14.2.0+19) 14.2.0` (Free Software Foundation, Inc.)
- **Binary Utilities**: GNU assembler, objcopy, objdump, and size from GNU Binutils 2.43.1.
- **Target Architecture**: RV32I base integer ISA (`-march=rv32i -mabi=ilp32`). No hardware multiplication, division, atomic, or compressed extensions are enabled.
- **Compilation Flags**:
  ```text
  -march=rv32i -mabi=ilp32 -O2 -ffreestanding -nostdlib -fno-pic -fno-jump-tables -mno-relax -msmall-data-limit=0 -Wall
  ```
  *(For size evaluation in CoreMark, `-Os` was additionally evaluated with identical machine flags).*
- **Runtime Libraries**: Linked exclusively with `-lgcc` to provide software integer multiplication and division helpers (`__mulsi3`, `__udivsi3`, `__modsi3`). No standard C library (`libc`, `newlib`, or `musl`) is linked.

### 2.2 Linker Script & Memory Map
The memory subsystem is configured by `sw/linker.ld` matching the physical Block RAMs of `rv32i_core_pipelined_full`:
```text
MEMORY
{
    IMEM (rx) : ORIGIN = 0x00000000, LENGTH = 16K
    DMEM (rw) : ORIGIN = 0x10000000, LENGTH = 16K
}
```
- **Instruction Memory (IMEM)**: Physical single-port BRAM of 4,096 words $\times$ 32 bits (16,384 bytes). Reset PC vector is fixed at `0x00000000`. Houses `.text.init` and `.text`. Read-only by the CPU instruction fetch stage.
- **Data Memory (DMEM)**: Physical byte-writeable BRAM of 4,096 words $\times$ 32 bits organized in four 8-bit banks (16,384 bytes). The core decodes address bits `addr[13:2]`, so the `0x10000000` base aliases to offset `0` of DMEM. Houses `.rodata`, `.data`, and `.bss`.
- **Stack Configuration**: Stack pointer `sp` is initialized to `_stack_top = ORIGIN(DMEM) + LENGTH(DMEM) = 0x10004000` (top of 16 KB data memory, growing downwards).

### 2.3 Workload Specifications & Modifications

#### Workload A: Snake (`sw/snake.c`)
- **Origin**: Reference bare-metal game demo designed for the RV32I FPGA SoC.
- **Behavior**: Deterministic snake movement sequence until the predefined score/game-over condition is reached.
- **I/O Mapping**: Screen buffer updates are written to `FRAMESYNC` at `0xFFFFFFFC`; terminal debug characters are written to `CONSOLE` at `0xFFFFFFF4`.
- **Termination**: Writes exit status to `EXITREG` at `0xFFFFFFF8`.
- **Retired Instructions**: Exactly **11,555,161 instructions**.

#### Workload B: Dhrystone 2.1 (`sw/dhrystone.c`)
- **Origin**: Reinhold P. Weicker's classic Dhrystone Benchmark Version 2.1 (1988), C language version.
- **Modifications for Bare-Metal SoC**:
  1. *Freestanding Library Elimination*: Completely removed `#include <stdio.h>`, `<stdlib.h>`, `<string.h>`, and `<times.h>`.
  2. *Static Memory Management*: Eliminated dynamic heap allocation (`malloc`). All global records (`Rec_Type`) and pointer arrays are statically allocated inside `.bss`.
  3. *Lightweight I/O*: Implemented a freestanding, zero-dependency `dhry_printf` and string formatting routines writing directly to the MMIO console address `0xFFFFFFF4`.
  4. *Deterministic Iteration Count*: Fixed to `NUMBER_OF_RUNS = 500`.
  5. *Self-Checking Assertion Block*: Because bare-metal RV32I lacks an OS wall-clock timer, the timing loop is augmented with an architectural verification block that asserts exact match on all global records, pointers, integers, enums, and string arrays against canonical reference outputs.
  6. *Termination Convention*: Writes `0` to `EXITREG` (`0xFFFFFFF8`) upon successful assertion check, or `1` upon failure.
- **Retired Instructions**: Exactly **196,382 instructions**.

#### Workload C: CoreMark 1.0 (`sw/coremark/`)
- **Origin**: EEMBC CoreMark 1.0 bare-metal benchmark (`core_main.c`, `core_list_join.c`, `core_matrix.c`, `core_state.c`, `core_util.c`).
- **Modifications for Bare-Metal SoC (`sw/coremark_port/`)**:
  1. *Port Configuration*: Configured `core_portme.h` with `HAS_FLOAT=0`, `HAS_STDIO=0`, `HAS_PRINTF=0`, `MEM_METHOD=MEM_STATIC`, `MULTITHREAD=1`.
  2. *Static Memory Pool*: Pre-allocated static 2 KB heap block (`static_memblk[TOTAL_DATA_SIZE]`) in `.bss`.
  3. *Deterministic Iteration*: Set `seed4_volatile = 1` (1 iteration).
  4. *UART Redirection*: Redirected `ee_printf` characters to MMIO `CONSOLE` (`0xFFFFFFF4`).
  5. *Termination*: Simulation stops when the store of `total_errors` to `EXITREG` (`0xFFFFFFF8`) reaches MEM.
- **Retired Instructions**: Exactly **92,472,291 instructions**.

### 2.4 Inclusion of Startup and BSS Initialization
**Startup and BSS initialization are strictly included in all counted cycles and instruction retirements.**
1. When reset is deasserted (`rst_n == 1`), the program counter points to `0x00000000`, which enters `_start` in `sw/startup.S`:
   ```assembly
   _start:
       lui   sp, %hi(_stack_top)
       addi  sp, sp, %lo(_stack_top)
       lui   t0, %hi(_sbss)
       addi  t0, t0, %lo(_sbss)
       lui   t1, %hi(_ebss)
       addi  t1, t1, %lo(_ebss)
   1:  bgeu  t0, t1, 2f
       sw    zero, 0(t0)
       addi  t0, t0, 4
       j     1b
   2:  call  main
   ```
2. The cycle counter (`cycles++`) and instruction retirement monitor (`if (v_wb) retired++`) in `analysis/tb_workload_profile.sv` begin incrementing on the first positive clock edge after reset release.
3. Every instruction executed during `sp` setup and the `.bss` zeroing loop is fully tracked in retired instructions, load-use stalls, and branch penalties.
4. Simulation halts immediately when `sw a0, -8(zero)` reaches the MEM stage.

---

## 3. CoreMark Memory Footprint & Real Size Analysis

### Binary Size vs. Physical BRAM Capacity
Compiling CoreMark with the existing bare-metal RV32I toolchain demonstrates that CoreMark fits comfortably inside the 16 KB IMEM and 16 KB DMEM spaces:

| Optimization Level | Text (.text) | Data (.data) | BSS (.bss) | Total Data (.data + .bss) | IMEM Utilization (16 KB) | DMEM Utilization (16 KB) | Link Status |
|:---|:---:|:---:|:---:|:---:|:---:|:---:|:---:|
| **`-O2` (Standard)** | **12,064 B** | 32 B | 4,004 B | **4,036 B** | **73.6%** (12,064 / 16,384 B) | **24.6%** (4,036 / 16,384 B) | **FITS** |
| **`-Os` (Size Opt)** | **9,876 B** | 32 B | 4,004 B | **4,036 B** | **60.3%** (9,876 / 16,384 B) | **24.6%** (4,036 / 16,384 B) | **FITS** |

*Real Output of GNU `size`*:
- At `-O2`:
  ```text
     text    data     bss     dec     hex filename
    12064      32    4004   16100    3ee4 build/coremark_O2.elf
  ```
- At `-Os`:
  ```text
     text    data     bss     dec     hex filename
     9876      32    4004   13912    3658 build/coremark_Os.elf
  ```

Because CoreMark fits within the physical BRAM limits, it was synthesized into hex files and fully executed across all six pipeline variants.

---

## 4. Derivation of the Pipeline Startup / Termination Term (+4 Cycles)

The cycle accounting formula is:
$$\text{Total Cycles} = \text{Retired Instructions} + \text{Control Penalty Cycles} + \text{Load-Use Stall Cycles} + T_{\text{term}}$$

We rigorously derive $T_{\text{term}} = 4$ directly from the testbench logic in `analysis/tb_workload_profile.sv`:
```systemverilog
    // lines 60-75 of tb_workload_profile.sv
    initial begin
        repeat (5) @(posedge clk);
        rst_n = 1;
    end

    always @(posedge clk) if (rst_n) begin
        cycles++;

        if (dut.hazard_stall) lu_stalls++;

        if (v_wb) begin
            retired++;
            ...
        end

    // lines 244-246
        if (dut.mem_we_mem && dut.alu_result_mem == EXITREG) begin
            $finish;
        end
```

### Mathematical Pipeline Fill Analysis
Let cycle 1 be the first positive clock edge where `rst_n == 1`.
- **Cycle 1**: Instruction 0 fetched in IF (`v_id=0, v_ex=0, v_mem=0, v_wb=0`). Counter: `cycles = 1, retired = 0`.
- **Cycle 2**: Instruction 0 in ID (`v_id=1, v_ex=0, v_mem=0, v_wb=0`). Counter: `cycles = 2, retired = 0`.
- **Cycle 3**: Instruction 0 in EX (`v_id=1, v_ex=1, v_mem=0, v_wb=0`). Counter: `cycles = 3, retired = 0`.
- **Cycle 4**: Instruction 0 in MEM (`v_id=1, v_ex=1, v_mem=1, v_wb=0`). Counter: `cycles = 4, retired = 0`.
- **Cycle 5**: Instruction 0 in WB (`v_wb=1`). `retired` increments from 0 to 1. Counter: `cycles = 5, retired = 1`.

Notice that in an ideal stall-free pipeline:
$$\text{cycles} - \text{retired} = 5 - 1 = 4$$
For instruction $k$, retirement occurs at cycle $k + 4$. Exactly **4 cycles of pipeline fill latency** elapse before writeback commences.

### Termination Analysis
When `sw a0, 0(t0)` enters the MEM stage, the preceding instruction (`li t0, -8`) is in WB and retires on that cycle (`retired++`). The `sw` instruction itself has not yet reached WB and simulation terminates immediately via `$finish`.
Since every pipeline bubble (hazard stall or flush) increments `cycles` without incrementing `retired`, the formula holds with exact mathematical precision:
$$\text{Total Cycles} = \text{Retired} + \text{Load-Use Stalls} + \text{Control Penalty} + 4$$

---

## 5. Workload 1: Dhrystone 2.1 Results (500 Runs)

| Metric | `v0_baseline` | `fix1` | `fix2` | `fix3a` | `fix3b` | `fix3b2` |
|:---|:---:|:---:|:---:|:---:|:---:|:---:|
| **Retired Instructions** | 196,382 | 196,382 | 196,382 | 196,382 | 196,382 | 196,382 |
| **Total Cycles** | **273,371** | **305,951** | **318,333** | **318,333** | **313,057** | **313,057** |
| **Effective CPI** | **1.392037** | **1.557938** | **1.620989** | **1.620989** | **1.594123** | **1.594123** |
| **Load-Use Stall Cycles** | 11,825 | 11,825 | 24,207 | 24,207 | 24,207 | 24,207 |
| **Branch/JALR Taken Events** | 29,942 | 29,942 | 29,942 | 29,942 | 29,942 | 29,942 |
| *Branch/JALR Lost Cycles* | 59,884 (pen=2) | 89,826 (pen=3) | 89,826 (pen=3) | 89,826 (pen=3) | 89,826 (pen=3) | 89,826 (pen=3) |
| **JAL Taken Events** | 2,638 | 2,638 | 2,638 | 2,638 | 2,638 | 2,638 |
| *JAL Lost Cycles* | 5,276 (pen=2) | 7,914 (pen=3) | 7,914 (pen=3) | 7,914 (pen=3) | 2,638 (pen=1) | 2,638 (pen=1) |
| **Total Control Lost Cycles** | 65,160 | 97,740 | 97,740 | 97,740 | 92,464 | 92,464 |
| **Startup Term** | +4 | +4 | +4 | +4 | +4 | +4 |
| **Reconciled Cycles** | 273,371 | 305,951 | 318,333 | 318,333 | 313,057 | 313,057 |
| **Reconciliation Gap** | **0** | **0** | **0** | **0** | **0** | **0** |
| **Console Output Checksum** | `0x48a37869` | `0x48a37869` | `0x48a37869` | `0x48a37869` | `0x48a37869` | `0x48a37869` |
| **Exit Code** | 0 | 0 | 0 | 0 | 0 | 0 |

---

## 6. Workload 2: Snake Results (11,555,161 Instructions)

| Metric | `v0_baseline` | `fix1` | `fix2` | `fix3a` | `fix3b` | `fix3b2` |
|:---|:---:|:---:|:---:|:---:|:---:|:---:|
| **Retired Instructions** | 11,555,161 | 11,555,161 | 11,555,161 | 11,555,161 | 11,555,161 | 11,555,161 |
| **Total Cycles** | **17,333,139** | **19,581,331** | **21,194,198** | **21,194,198** | **20,407,718** | **20,407,718** |
| **Effective CPI** | **1.500034** | **1.694596** | **1.834176** | **1.834176** | **1.766113** | **1.766113** |
| **Load-Use Stall Cycles** | 1,281,590 | 1,281,590 | 2,894,457 | 2,894,457 | 2,894,457 | 2,894,457 |
| **Branch/JALR Taken Events** | 1,854,952 | 1,854,952 | 1,854,952 | 1,854,952 | 1,854,952 | 1,854,952 |
| *Branch/JALR Lost Cycles* | 3,709,904 (pen=2) | 5,564,856 (pen=3) | 5,564,856 (pen=3) | 5,564,856 (pen=3) | 5,564,856 (pen=3) | 5,564,856 (pen=3) |
| **JAL Taken Events** | 393,240 | 393,240 | 393,240 | 393,240 | 393,240 | 393,240 |
| *JAL Lost Cycles* | 786,480 (pen=2) | 1,179,720 (pen=3) | 1,179,720 (pen=3) | 1,179,720 (pen=3) | 393,240 (pen=1) | 393,240 (pen=1) |
| **Total Control Lost Cycles** | 4,496,384 | 6,744,576 | 6,744,576 | 6,744,576 | 5,958,096 | 5,958,096 |
| **Startup Term** | +4 | +4 | +4 | +4 | +4 | +4 |
| **Reconciled Cycles** | 17,333,139 | 19,581,331 | 21,194,198 | 21,194,198 | 20,407,718 | 20,407,718 |
| **Reconciliation Gap** | **0** | **0** | **0** | **0** | **0** | **0** |
| **Console Output Checksum** | `0xecacf0d1` | `0xecacf0d1` | `0xecacf0d1` | `0xecacf0d1` | `0xecacf0d1` | `0xecacf0d1` |
| **Exit Code** | 0 | 0 | 0 | 0 | 0 | 0 |

---

## 7. Workload 3: CoreMark 1.0 Results (92,472,291 Instructions)

| Metric | `v0_baseline` | `fix1` | `fix2` | `fix3a` | `fix3b` | `fix3b2` |
|:---|:---:|:---:|:---:|:---:|:---:|:---:|
| **Retired Instructions** | 92,472,291 | 92,472,291 | 92,472,291 | 92,472,291 | 92,472,291 | 92,472,291 |
| **Total Cycles** | **131,612,584** | **149,975,179** | **153,351,017** | **153,351,017** | **152,658,629** | **152,658,629** |
| **Effective CPI** | **1.423265** | **1.621839** | **1.658346** | **1.658346** | **1.650858** | **1.650858** |
| **Load-Use Stall Cycles** | 2,415,099 | 2,415,099 | 5,790,937 | 5,790,937 | 5,790,937 | 5,790,937 |
| **Branch/JALR Taken Events** | 18,016,401 | 18,016,401 | 18,016,401 | 18,016,401 | 18,016,401 | 18,016,401 |
| *Branch/JALR Lost Cycles* | 36,032,802 (pen=2) | 54,049,203 (pen=3) | 54,049,203 (pen=3) | 54,049,203 (pen=3) | 54,049,203 (pen=3) | 54,049,203 (pen=3) |
| **JAL Taken Events** | 346,194 | 346,194 | 346,194 | 346,194 | 346,194 | 346,194 |
| *JAL Lost Cycles* | 692,388 (pen=2) | 1,038,582 (pen=3) | 1,038,582 (pen=3) | 1,038,582 (pen=3) | 346,194 (pen=1) | 346,194 (pen=1) |
| **Total Control Lost Cycles** | 36,725,190 | 55,087,785 | 55,087,785 | 55,087,785 | 54,395,397 | 54,395,397 |
| **Startup Term** | +4 | +4 | +4 | +4 | +4 | +4 |
| **Reconciled Cycles** | 131,612,584 | 149,975,179 | 153,351,017 | 153,351,017 | 152,658,629 | 152,658,629 |
| **Reconciliation Gap** | **0** | **0** | **0** | **0** | **0** | **0** |
| **Console Output Checksum** | `0x623ee01d` | `0x623ee01d` | `0x623ee01d` | `0x623ee01d` | `0x623ee01d` | `0x623ee01d` |
| **Exit Code** | 0 | 0 | 0 | 0 | 0 | 0 |

---

## 8. Cross-Workload Architectural Insights

Comparing structural instruction execution profiles across all three benchmarks illuminates the interplay between workload characteristics and microarchitectural bottlenecks:

| Metric | Dhrystone 2.1 | Snake | CoreMark 1.0 | Architectural Insight |
|:---|:---:|:---:|:---:|:---|
| **Branch / JALR Taken Density** | 15.25% | 16.05% | 19.48% | CoreMark is the most branch-intensive workload due to extensive list processing and CRC bit loops. |
| **JAL Jump Density** | 1.34% | 3.40% | 0.37% | Snake relies heavily on modular function calls; CoreMark loops internally with tight branch jumps. |
| **Baseline Load-Use Stall Density** | 6.02% | 11.09% | 2.61% | Snake's pointer dereferences in collision detection create twice the load hazards of Dhrystone and 4x of CoreMark. |
| **Fix 2+ Load-Use Stall Density** | 12.33% | 25.05% | 6.26% | Pipelining load data forwarding penalizes Snake the most (+0.14 CPI), while CoreMark only absorbs +0.036 CPI penalty. |
| **Fix 3B' Cycle Recovery** | -5,276 cyc (-0.027 CPI) | -786,480 cyc (-0.068 CPI) | -692,388 cyc (-0.007 CPI) | Snake benefits the most from ID-stage JAL decoding (+3.86% throughput gain) due to high call frequency. |
