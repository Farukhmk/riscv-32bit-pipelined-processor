# Paper Corrections & Review Register (No Paper Edits Made)

## (a) Section III.D `ExtraTimingOpt` Wording vs `run_sweep.tcl`
- Draft `14_FULL_DRAFT.md` (line 95) states `ExtraTimingOpt` executes `phys_opt_design -directive AggressiveExplore`.
- Across all `.tcl` files scanned (`_discovery\directive_tcl.csv`), `AggressiveExplore` appears **0 times**. In `evidence/raw_reports/scripts/run_sweep.tcl`, `ExtraTimingOpt` (lines 225-231) executes `opt_design`, `place_design -directive ExtraTimingOpt`, `phys_opt_design`, `route_design -directive Explore`, `phys_opt_design`; `Explore` and `Default` (lines 271-291) reopen `post_opt_${tp}ns.dcp` and run `place_design -directive Explore`/`Default`, `phys_opt_design`, `route_design -directive Explore`, `phys_opt_design`.

## (b) Section IX Backup Path & Tag Coverage Scope
- Paper-cited path `C:\riscv_evidence_backup` does not exist on disk (`NOT_FOUND`; actual folder is `C:\fpga\riscv_evidence_backup`).
- Release tag `v-final-fix3b2` (`a3b6b16221081aaf8e652bc49ea04bc45d9533e1`) alone does **not** cover CoreMark or ablations: CoreMark (`sw/coremark`, `analysis/run_coremark_sweep.sh`, `analysis/workload_results.csv`) was added in child commit `05237e1`, while ablation/result markdowns reside on `results` (`69f1f4d`) and the four ablation branches.

## (c) Section VIII.A and Abstract Board Validation Wording (Author Review Required)
- Flagged for author review across manuscript versions: `RV32I_FPGA_Board_Demo` logs/reports (`docs/RUNBOOK.md` line 165, `FINAL_BITSTREAMS/MANIFEST.csv`, `pong_v1/docs/REPORT.md`, `pong_v2/docs/REPORT.md`) state `UNVERIFIED ON PHYSICAL HARDWARE` / `Hardware-Tested = NO`, whereas the paper's Abstract/Section VIII.A wording requires author confirmation of scope (simulation + Vivado post-route timing/vectorless power reports + Nexys A7-100T functional demo with no hardware cycle/throughput/power measurements).

## (d) Check CSV Mismatches (`tableIV_check.csv`, `robust_peak_check.csv`, `power_check.csv`)
- **`robust_peak_check.csv`:** `0` mismatches out of `6` variants (all robust and peak periods match).
- **`power_check.csv`:** `4` rows with mismatches out of `6` rows (`total_W` matches `6/6`):
  - `fix1` (folder: `target_15.0ns_ExtraTimingOpt`): `total_W` paper `0.139` vs observed `0.139` (`MATCH`); `dyn_W` paper `0.041` vs observed `0.042` (`MISMATCH`)
  - `fix3a` (folder: `target_15.0ns_ExtraTimingOpt`): `total_W` paper `0.136` vs observed `0.136` (`MATCH`); `dyn_W` paper `0.038` vs observed `0.039` (`MISMATCH`)
  - `fix3b` (folder: `target_15.0ns_ExtraTimingOpt`): `total_W` paper `0.136` vs observed `0.136` (`MATCH`); `dyn_W` paper `0.038` vs observed `0.039` (`MISMATCH`)
  - `fix3b2` (folder: `target_15.0ns_ExtraTimingOpt`): `total_W` paper `0.136` vs observed `0.136` (`MATCH`); `dyn_W` paper `0.038` vs observed `0.039` (`MISMATCH`)
- **`tableIV_check.csv`:** `39` mismatches out of `72` checks (`33` match). Every variant matches all 4 fields (`total_delay_ns`, `logic_ns`, `route_ns`, `logic_levels`) on its Best directive (`Explore` for `fix3a`; `ExtraTimingOpt` for `v0_baseline`, `fix1`, `fix2`, `fix3b`, `fix3b2`); mismatches occur on the non-best directives.
- *(Note from `table_comparison.csv`)*: `final_results.md` line 42 formats `Best Directive & WNS` as `Extra (+0.026)` / `Explore (+0.171)` rather than exact directive text `ExtraTimingOpt` / `Explore`.

## (e) Stale-Value Notes from `analysis/DATA_AUDIT.md`
- **`tests.c` count (`43` vs `44`):** `sw/tests.c` contains `44` `check(...)` calls; earlier summaries/script comment cited `43`. The paper uses `44`.
- **`ablation-no-fix3a` stall counts:** Earlier `ablation_results.md` (`d7d2b10`) reported `2,889,970` / `5,962,583` (Snake), `24,082 / 92,589` (Dhrystone), `5,790,668 / 54,395,666` (CoreMark); simulator logs record `2,894,457 / 5,958,096`, `24,207 / 92,464`, and `5,790,937 / 54,395,397` (corrected on `results` branch; total cycles unchanged).
- **CoreMark CPI/MIPS in older `ablation_results.md` Table 5.1:** Preliminary `fix1` `1.584321` (52.60 MIPS) and `fix2`/`fix3a` `1.687241` (59.27 / 74.08 MIPS) were corrected on `results` branch (`final_tables.md`) to `1.621839` (51.38 MIPS) and `1.658346` (60.30 / 75.38 MIPS).
- **`ablation-fix2-alone` feasibility:** Earlier theoretical `NOT INDEPENDENT` note in `ablation_design_note.md` was superseded by passing all 44 unit tests, 22 hazard checks, and all 3 benchmark CRCs.
- **`figures_data.csv` provenance note:** Supersedes earlier unrounded CoreMark Fix 3B' best-of-3 MIPS (`results` branch `69f1f4d:final_tables.md` already has `80.77` MIPS).
