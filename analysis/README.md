# Analysis & Profiling Infrastructure

This directory contains standalone, non-intrusive analysis and profiling scripts used to inspect and characterize the RV32I pipelined core across variants (`v0_baseline`, `fix1-registered-branch-redirect`, `fix2-registered-load-forwarding`).

Per strict project rules, **no existing RTL or testbenches were modified**. All instrumentation is contained within separate testbenches and wrapper harnesses located in `analysis/`.

---

## Files & Scripts

### 1. `run_section_a.sh`
* **Purpose**: Compiles and executes `tb_forwarding_rs1` and `tb_forwarding_all` across all three core variants (`baseline`, `fix1`, `fix2`) using identical hex files.
* **Outputs**: Formatted console output showing exit codes, register printouts (`x1`..`x8`), and pass/fail determinations.
* **How to Rerun Manually**:
  ```bash
  cd analysis
  ./run_section_a.sh
  ```

### 2. `tb_profile_snake.sv`
* **Purpose**: Non-intrusive SystemVerilog testbench harness for `rv32i_core_pipelined_full`. It runs `snake.c` to completion (700 moves) and tracks:
  - Branch and jump instruction breakdown (BEQ, BNE, BLT, BGE, BLTU, BGEU, JAL, JALR).
  - Direction (forward vs. backward) and target distance (tight inner loops $\le 8$ instructions).
  - Execution frequency, taken counts, and taken rates for all branch PCs.
  - JALR classification (function returns `rs1=ra, rd=x0` vs. other indirect calls).
  - Load-use stall breakdown (distance-1 vs. distance-2, and whether the stalled instruction feeds a branch condition or JALR target).
  - Static branch predictor simulation (Always-Not-Taken, Always-Taken, BTFNT).
  - Cycle accounting and pipeline overhead verification.

### 3. `run_profile_snake.sh`
* **Purpose**: Compiles `tb_profile_snake.sv` with Verilator against the current RTL and executes the full simulation on `sw/build/` binaries.
* **Outputs**: Complete tabular profiling report dumped to `analysis/scratch/run_profile_snake/profile_output.log` and previewed on stdout.
* **How to Rerun Manually**:
  ```bash
  cd analysis
  ./run_profile_snake.sh
  ```

---

## Directory Structure
```text
analysis/
├── README.md               # This documentation file
├── run_section_a.sh        # Automated Section A runner for 3x2 matrix
├── run_profile_snake.sh    # Simulation runner for snake.c profiling
├── tb_profile_snake.sv     # Non-intrusive profiling testbench
└── scratch/                # Working directory for build artifacts and isolates
    ├── baseline/           # Extracted baseline RTL snapshot
    ├── fix1/               # Extracted Fix 1 RTL snapshot
    ├── fix2/               # Current Fix 2 RTL snapshot
    └── run_profile_snake/  # Verilator obj_dir and profile logs
```
