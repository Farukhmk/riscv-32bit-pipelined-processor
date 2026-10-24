# Analysis & Profiling Infrastructure

This directory contains standalone, non-intrusive analysis, verification, profiling, and physical synthesis scripts used to inspect, verify, and characterize the RV32I pipelined core across all six variants:
1. `v0_baseline`
2. `fix1-registered-branch-redirect`
3. `fix2-registered-load-forwarding`
4. `fix3a-branch-comparator`
5. `fix3b-decode-jal`
6. `fix3b2-no-ex-dependency` (Fix 3B')

Per strict project guidelines, **no existing testbench checks were modified**. All verification and profiling instrumentation is contained within standalone testbenches and automated wrapper harnesses located in `analysis/`.

---

## Master Result Files & Locations

| File | Path | Description |
|:---|:---|:---|
| **`final_results.md`** | `final_results.md` (root) | Comprehensive final synthesis & implementation report containing the unified master table, limiting path analysis, power comparison at 66.67 MHz, and throughput synthesis across all six variants. |
| **`final_results.csv`** | `analysis/final_results.csv` | Machine-readable master summary table across all six variants (Fmax best/all-3-pass, CPI, MIPS, LUT, FF, power at 66.67 MHz, limiting path, worst path start/end/RTL). |
| **`workload_results.md`** | `workload_results.md` (root) | In-depth workload profiling report covering Dhrystone 2.1 (500 runs) and Snake across all six variants, including the formal derivation of the +4 startup/termination term and CoreMark BRAM fit assessment. |
| **`workload_results.csv`** | `analysis/workload_results.csv` | Raw cycle accounting and profiling metrics for Dhrystone and Snake across all six variants (12 runs total, all Gap = 0). |
| **`sweep_results.csv`** | `analysis/sweep_results.csv` | Exhaustive database of all 73 Vivado synthesis, place, and route runs across all periods and directives. |
| **`fix3b2_results.md`** | `fix3b2_results.md` (root) | Detailed evaluation note and frequency sweep results for Fix 3B'. |
| **`fix3b2_design_note.md`**| `fix3b2_design_note.md` (root) | Architectural and cycle-by-cycle justification for eliminating `!redirect_taken_ex`. |
| **`fix3b_diagnosis.md`** | `fix3b_diagnosis.md` (root) | Root-cause timing and dependency diagnosis of the Fix 3B frequency regression. |

---

## Scripts & Reproduction Guide

### 1. Workload Profiling Suite (`run_workload_sweep.sh` & `tb_workload_profile.sv`)
* **Purpose**: Compiles bare-metal Dhrystone 2.1 (`sw/dhrystone.c`) and Snake (`sw/snake.c`), runs both benchmarks across all six core variants in Verilator, monitors retired instructions, load-use stalls, taken branches/jumps, computes console output CRC32 hashes, and validates exact cycle accounting reconciliation ($N_{\text{inst}} + N_{\text{stalls}} + N_{\text{penalty}} + 4 = N_{\text{cycles}}$, $Gap = 0$).
* **Outputs**: `analysis/workload_results.csv` and detailed logs in `analysis/scratch/workloads/`.
* **How to Rerun Manually (WSL)**:
  ```bash
  cd analysis
  ./run_workload_sweep.sh
  ```

### 2. Directed Hazard Verification Suite (`run_fix3b2_validation.sh` & `tb_hazard_test.sv`)
* **Purpose**: Executes the 22-test self-checking directed hazard verification suite (exercising load-use at distances 1/2/3, store-data hazards, branch/JALR dependencies, back-to-back branches/jumps, shadow JAL squashing, and bypass logic) across variants. Also runs bit-for-bit commit-trace equivalence checks for `tests.c` (43/43 pass) and `snake.c`.
* **Outputs**: Formatted console pass/fail summary and execution logs in `analysis/scratch/`.
* **How to Rerun Manually (WSL)**:
  ```bash
  cd analysis
  ./run_fix3b2_validation.sh
  ```

### 3. Vivado Single-Point Runner (`run_point.tcl`)
* **Purpose**: Fully automated Vivado Tcl script that runs a single `(variant, period, directive)` point using the reference implementation flow (`synth_design`, `opt_design`, `place_design -directive <d>`, `phys_opt_design`, `route_design -directive Explore`, post-route `phys_opt_design`). Synthesizes from RTL on first run or reuses `post_opt_${period}ns.dcp` across directives.
* **Outputs**: Detailed timing, utilization, and power reports under `analysis/sweep_work/<variant>/target_${period}ns_${directive}/` and appends row to `analysis/sweep_results.csv`.
* **How to Run Manually (PowerShell)**:
  ```powershell
  # Example: Run fix3b2 at 8.0 ns with ExtraTimingOpt
  vivado -mode batch -source analysis/run_point.tcl -tclargs -variant fix3b2 -period 8.0 -directive ExtraTimingOpt
  ```

### 4. Vivado Parallel Batch Runner (`run_part2_batches.ps1`)
* **Purpose**: Launches up to 3 Vivado implementation runs in parallel for missing table points, monitoring process exit codes and orchestrating multi-directive evaluation.
* **Outputs**: Console logs and report directories in `analysis/sweep_work/`.
* **How to Run Manually (PowerShell)**:
  ```powershell
  cd analysis
  powershell -ExecutionPolicy Bypass -File run_part2_batches.ps1
  ```

### 5. Automated Frequency Sweep Suite (`run_sweep.tcl`, `run_sweep.ps1`, `run_sweep.sh`)
* **Purpose**: Automated downward frequency sweep driver across standard periods (`15.0, 14.0, 13.0, 12.0, 11.0, 10.0, 9.5, 9.0, 8.5 ns`). Halts at the first failing period per variant and evaluates placement directive spreads (`ExtraTimingOpt`, `Explore`, `Default`) for best passing and first failing points.
* **How to Run Manually**:
  * In PowerShell:
    ```powershell
    cd analysis
    .\run_sweep.ps1 -Variant fix3b2
    ```
  * In WSL:
    ```bash
    cd analysis
    ./run_sweep.sh fix3b2
    ```

### 6. Architectural Commit Trace Generator (`run_commit_traces.sh` & `tb_commit_trace.sv`)
* **Purpose**: Generates and diffs cycle-by-cycle architectural commit traces (PC, instruction, rd, write data, store addr, store data) for every retired instruction in `tests.c` and `snake.c`.
* **How to Run Manually (WSL)**:
  ```bash
  cd analysis
  ./run_commit_traces.sh
  ```

### 7. Core Variant RTL Extractor (`extract_variants.sh`)
* **Purpose**: Safely extracts isolated RTL source directories into `analysis/sweep_work/<variant>/rtl/` using git worktrees/archives without switching branches in the main working tree.
* **How to Run Manually (WSL)**:
  ```bash
  cd analysis
  ./extract_variants.sh
  ```

---

## Directory Organization

```text
analysis/
├── README.md                      # This master documentation file
├── final_results.csv              # Machine-readable master table (all 6 variants)
├── sweep_results.csv              # Full database of all 73 Vivado implementation runs
├── workload_results.csv           # Reconciled cycle accounting data for Dhrystone & Snake
├── run_workload_sweep.sh          # Driver script for multi-benchmark profiling
├── tb_workload_profile.sv         # Cycle-accurate profiling testbench with CRC32
├── run_point.tcl                  # Single-point Vivado implementation script
├── run_part2_batches.ps1          # Parallel Vivado batch orchestrator
├── run_sweep.tcl                  # Full Vivado frequency sweep driver
├── run_sweep.ps1                  # PowerShell wrapper for run_sweep.tcl
├── run_sweep.sh                   # Bash wrapper for run_sweep.tcl
├── run_fix3b2_validation.sh       # 22-case hazard & commit trace validation runner
├── hazard_test_fix3b2.S           # Assembly test with 22 hazard test cases
├── tb_hazard_test.sv              # Testbench harness for directed hazard verification
├── run_commit_traces.sh           # Commit trace comparator harness
├── tb_commit_trace.sv             # Architectural commit trace monitor
├── extract_variants.sh            # Safe RTL extractor script (no branch checkouts)
├── sweep_work/                    # Working directory holding RTL, reports, and DCPs
│   ├── v0_baseline/               # Baseline reports and checkpoints
│   ├── fix1/                      # Fix 1 reports and checkpoints
│   ├── fix2/                      # Fix 2 reports and checkpoints
│   ├── fix3a/                     # Fix 3A reports and checkpoints
│   ├── fix3b/                     # Fix 3B reports and checkpoints
│   └── fix3b2/                    # Fix 3B' reports and checkpoints
└── scratch/                       # Working directory for simulation isolates and traces
```
