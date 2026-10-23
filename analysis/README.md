# Analysis & Profiling Infrastructure

This directory contains standalone, non-intrusive analysis, verification, and profiling scripts used to inspect and characterize the RV32I pipelined core across variants (`v0_baseline`, `fix1-registered-branch-redirect`, `fix2-registered-load-forwarding`, `fix3a-branch-comparator`, `fix3b-decode-jal`).

Per strict project rules, **no existing testbench checks were modified**. All instrumentation is contained within separate testbenches and wrapper harnesses located in `analysis/`.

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

### 2. `run_commit_traces.sh` & `tb_commit_trace.sv`
* **Purpose**: Generates and diffs cycle-by-cycle architectural commit traces (PC, instruction, rd, write data, store addr, store data) for every retired instruction in `tests.c` and `snake.c` between `v0_baseline`, `fix2`, and `fix3b`.
* **Outputs**: Diff logs in `analysis/scratch/` confirming 100% bit-for-bit equivalence across all 11,555,161 retired instructions.
* **How to Rerun Manually**:
  ```bash
  cd analysis
  ./run_commit_traces.sh
  ```

### 3. `run_hazard_test.sh`, `hazard_test.S`, & `tb_hazard_test.sv`
* **Purpose**: Directed self-checking hazard verification suite exercising 18 distinct hazard scenarios:
  - Load -> ALU consumer at distance 1, 2, 3
  - Load -> Store-data (SW rs2) at distance 1, 2
  - Load -> Branch operand (BEQ/BNE/BLT) at distance 1, 2, 3
  - Load -> JALR rs1 at distance 1, 2
  - Back-to-back dependent ALU operations
  - Branch immediately after branch
  - Load in the shadow of a taken branch
  - **(Fix 3B Extension)** JAL right after a taken branch (must be squashed)
  - **(Fix 3B Extension)** JAL right after a load-use stall (stalled JAL redirects once)
  - **(Fix 3B Extension)** Back-to-back JALs (JAL target is another JAL)
  - **(Fix 3B Extension)** JAL link address: `rd=x0` vs `rd!=x0` (`PC+4`)
  - **(Fix 3B Extension)** JAL with zero offset / jump to next instruction
* **Outputs**: Pass/Fail breakdown for all 18 hazard cases on both baseline and fix3b.
* **How to Rerun Manually**:
  ```bash
  cd analysis
  ./run_hazard_test.sh
  ```

### 4. `run_profile_snake_v2.sh` & `tb_profile_snake_v2.sv`
* **Purpose**: Reconciled branch profiling testbench attached strictly to WB retirement (`v_wb == 1`), eliminating wrong-path EX phantom samples on Fix 2 / Fix 3A.
* **Outputs**: Reconciled branch and jump tables matching hardware redirect flushes (2,248,192 events, 6,744,576 penalty cycles) with zero discrepancy.
* **How to Rerun Manually**:
  ```bash
  cd analysis
  ./run_profile_snake_v2.sh
  ```

### 5. `run_profile_snake_fix3b.sh` & `tb_profile_snake_fix3b.sv`
* **Purpose**: Profiling testbench for Fix 3B measuring decode-stage JAL redirect latencies, load-use stalls, branch flushes, and total runtime on `snake.c`.
* **Outputs**: Confirms exact cycle count of 20,407,718 (saving exactly 2 cycles per JAL x 393,240 = 786,480 cycles vs Fix 2/3A), effective CPI of 1.766113, and zero discrepancy against prediction.
* **How to Rerun Manually**:
  ```bash
  cd analysis
  ./run_profile_snake_fix3b.sh
  ```

---

## Directory Structure
```text
analysis/
├── README.md                      # This documentation file
├── run_section_a.sh               # Automated Section A runner for 3x2 matrix
├── tb_commit_trace.sv             # Architectural commit trace monitor
├── run_commit_traces.sh           # Runner and diff generator for commit traces
├── hazard_test.S                  # Directed hazard assembly test (18 test cases)
├── tb_hazard_test.sv              # Self-checking testbench harness for hazard test
├── run_hazard_test.sh             # Runner for directed hazard tests
├── tb_profile_snake_v2.sv         # Reconciled WB retirement profiling testbench (Fix 2/3A)
├── run_profile_snake_v2.sh        # Simulation runner for reconciled profiling
├── tb_profile_snake_fix3b.sv      # Fix 3B profile monitor (JAL decode in ID)
├── run_profile_snake_fix3b.sh     # Simulation runner for Fix 3B profiling
└── scratch/                       # Working directory for build isolates and traces
```
