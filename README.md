# From RTL Critical Paths to Pipeline Performance: A Systematic Optimization Study of a Five-Stage RISC-V Processor (ICRFCS-285)

**Authors:** Vidyashree N, Farukh M Kundagol, Hemanth S, Dhruva Jagadeesh  
**Checked-out Base Commit (`results`):** `69f1f4dc696231a5a50197c67c73cf8f1c71c14b` (main is derived from results; see git log)

## Variants, Branches, and Tip Commits

| Variant | Branch / Tag | Tip / Target Commit (`git for-each-ref`) |
|:---|:---|:---|
| `v0_baseline` | `v0-baseline (on GitHub; local name main)` | `021d25b2b4fc6f5ac3effe3291d3652178253726` |
| `fix1` | `fix1-registered-branch-redirect` | `439628fe5940a250b8c7a6eb1a98c524a328fa76` |
| `fix2` | `fix2-registered-load-forwarding` | `83d72ea746d8dfe08abe1d9ee543f34aba062e56` |
| `fix3a` | `fix3a-branch-comparator` | `42027668bcbafe5fea90590692f91aa41c254dfb` |
| `fix3b` | `fix3b-decode-jal` | `d570f8551f4f6d17774cd95ebe4ce73423f2f950` |
| `fix3b2` (final RTL tag `v-final-fix3b2`) | `fix3b2-no-ex-dependency` (tag `v-final-fix3b2`) | branch tip `05237e1c8abeeec444b4bef249bce3ad2e9cceca` / tag target `a3b6b16221081aaf8e652bc49ea04bc45d9533e1` |
| `ablation-fix2-alone` | `ablation-fix2-alone` | `84bb723a6711c16cc02bafe0141859880cf4f9ed` |
| `ablation-fix3a-alone` | `ablation-fix3a-alone` | `ef3f50ec1ab617f72554673a1399aaa78ce3c6cd` |
| `ablation-no-fix2` | `ablation-no-fix2` | `f17cc8d35ece74b9e78a4e32877f0317dd989075` |
| `ablation-no-fix3a` | `ablation-no-fix3a` | `d7d2b10d2b5facf3d4a066bdd9c714749307fbdc` |

## Paper Table to Source File Mapping

| Paper Artifact | Primary Repository Source File(s) |
|:---|:---|
| Table II | `final_results.md` |
| Table III | `final_tables.md` |
| Table IV | `evidence/raw_reports/<variant>/target_<period>ns_<directive>/worst_path.rpt` and `evidence/figures/figures_data.csv` |
| Table V | `final_tables.md` and `ablation_results.md` |
| Figures 1-5 | `evidence/figures/make_figures.py` and `evidence/figures/figures_data.csv` |

## How to Verify the `fix3b2` 7.5 ns Claim

Open these staged Vivado post-route reports under `evidence/raw_reports/fix3b2/`:
- `evidence/raw_reports/fix3b2/target_7.5ns_Default/timing_summary.rpt` (WNS = `-0.489 ns`)
- `evidence/raw_reports/fix3b2/target_7.5ns_Explore/timing_summary.rpt` (WNS = `-0.199 ns`)
- `evidence/raw_reports/fix3b2/target_7.5ns_ExtraTimingOpt/timing_summary.rpt` (WNS = `+0.010 ns`)
- `evidence/raw_reports/fix3b2/target_7.5ns_ExtraTimingOpt/worst_path.rpt` (Data Path Delay = `7.579 ns`, logic `2.695 ns`, route `4.884 ns`, `13` logic levels)

### Actual Vivado Implementation Flow per Directive (`evidence/raw_reports/scripts/run_sweep.tcl`)
- **`ExtraTimingOpt`** (`evidence/raw_reports/scripts/run_sweep.tcl` lines 225-231): `opt_design`, checkpoint `post_opt_${p}ns.dcp`, `place_design -directive ExtraTimingOpt`, `phys_opt_design`, `route_design -directive Explore`, `phys_opt_design`.
- **`Explore` and `Default`** (`evidence/raw_reports/scripts/run_sweep.tcl` lines 271-291): `open_checkpoint post_opt_${tp}ns.dcp`, `place_design -directive Default` or `place_design -directive Explore`, `phys_opt_design`, `route_design -directive Explore`, `phys_opt_design`.

## Known Limitations

- Results come from simulation and Vivado post-route reports for `xc7a100tcsg324-1` only.
- Single implementation run per directive and period (no multi-seed sweep).
- Power numbers are Vivado vectorless estimates (`report_power`).
- A functional demonstration on a Nexys A7-100T was performed; no cycle-count, throughput or power measurements were taken on hardware.

## Licensing & Notes
- Repository code is licensed under MIT (`LICENSE`) and documentation, tables, and reports under CC BY 4.0 (`LICENSE-DATA.md`); `sw/coremark` keeps its own licence file (`sw/coremark/LICENSE.md`).
- CoreMark and ablation evidence are on the listed branches, not only in tag `v-final-fix3b2`.
- scratch_logs.tar.gz (266 MB) is attached to the GitHub Release for tag v-final-fix3b2; SHA-256 2ed8a4d4f4a71d463c853297aa98c7cbf981495a964e8b710bb95564d4e9f635 (also in evidence/MANIFEST.csv).
- CoreMark numbers are not certified EEMBC scores.
- CoreMark sources and their licence (`sw/coremark/LICENSE.md`) are on branch `fix3b2-no-ex-dependency` (commit `05237e1`), not on `main`.
- sw/dhrystone.c and sw/coremark/ are on branch fix3b2-no-ex-dependency, not on main.
- Timing summary rows for ablation-fix3a-alone and ablation-no-fix2 are in analysis/sweep_results.csv on their own branches; raw .rpt reports are preserved for ablation-fix3a-alone only.
- Control-flow event counts and penalties: analysis/workload_results.csv.

## Naming (paper name -> code name)

| Paper name | Code / branch / folder name |
|:---|:---|
| Baseline | `v0_baseline` (branch `v0-baseline` on GitHub) |
| Fix 1 | `fix1` (branch `fix1-registered-branch-redirect`) |
| Fix 2 | `fix2` (branch `fix2-registered-load-forwarding`) |
| Fix 3A | `fix3a` (branch `fix3a-branch-comparator`) |
| Fix 3B | `fix3b` (branch `fix3b-decode-jal`) |
| Fix 3B' | `fix3b2` (branch `fix3b2-no-ex-dependency`, tag `v-final-fix3b2`) |
| Robust all-three-pass frequency | "All-3" columns in tables and CSVs |

Code names are kept unchanged so that file paths and commit hashes cited in the paper stay valid.
