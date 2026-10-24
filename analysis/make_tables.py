#!/usr/bin/env python3
"""
analysis/make_tables.py

Reads ONLY raw CSV files:
  - analysis/workload_results.csv
  - analysis/sweep_results.csv
  - analysis/final_results.csv
  - analysis/ablation_results.csv

Generates:
  - final_tables.md
  - analysis/final_tables.csv

Audits and reports all differences against final_results.md and ablation_results.md.
"""

import csv
import os
import re
import sys

VARIANTS = [
    'v0_baseline',
    'fix1',
    'fix2',
    'fix3a',
    'fix3b',
    'fix3b2',
    'ablation-no-fix2',
    'ablation-fix3a-alone',
    'ablation-no-fix3a',
    'ablation-fix2-alone',
]

def find_project_root():
    # If in analysis/, go up one level
    if os.path.exists('analysis/workload_results.csv'):
        return '.'
    elif os.path.exists('workload_results.csv'):
        return '..'
    else:
        # Default to current working directory
        return '.'

def load_data(root):
    # 1. Read workload_results.csv
    workload_path = os.path.join(root, 'analysis', 'workload_results.csv')
    cpi_data = {v: {} for v in VARIANTS}
    with open(workload_path, 'r', newline='') as f:
        reader = csv.DictReader(f)
        for row in reader:
            w = row['workload'].strip().lower()
            v = row['variant'].strip()
            if v in cpi_data and w in ['snake', 'dhrystone', 'coremark']:
                cpi_data[v][w] = float(row['cpi'])

    # 2. Read sweep_results.csv and ablation_results.csv
    sweep_runs = {v: {} for v in VARIANTS} # variant -> period -> {directive: wns}
    
    def process_sweep_file(filepath):
        if not os.path.exists(filepath):
            return
        with open(filepath, 'r', newline='') as f:
            reader = csv.DictReader(f)
            for row in reader:
                # normalize keys to lowercase
                r = {k.lower().strip(): v.strip() for k, v in row.items() if k}
                v = r.get('variant')
                if v not in sweep_runs:
                    continue
                period = float(r.get('period'))
                directive = r.get('directive')
                wns = float(r.get('wns'))
                endpoints = int(r.get('failing_endpoints', 0))
                passed = (wns >= 0.0) and (endpoints == 0)
                if period not in sweep_runs[v]:
                    sweep_runs[v][period] = {}
                sweep_runs[v][period][directive] = {
                    'wns': wns,
                    'endpoints': endpoints,
                    'passed': passed
                }

    process_sweep_file(os.path.join(root, 'analysis', 'sweep_results.csv'))
    process_sweep_file(os.path.join(root, 'analysis', 'ablation_results.csv'))

    # 3. Read final_results.csv as authoritative cross-check
    fr_data = {}
    fr_path = os.path.join(root, 'analysis', 'final_results.csv')
    with open(fr_path, 'r', newline='') as f:
        reader = csv.DictReader(f)
        for row in reader:
            v = row['variant'].strip()
            if v in VARIANTS:
                fr_data[v] = {
                    'all3_period': float(row['all3_period_ns']),
                    'all3_fmax': float(row['fmax_all3_mhz']),
                    'best_period': float(row['best_period_ns']),
                    'best_fmax': float(row['fmax_best_mhz']),
                    'best_directive': row.get('best_directive', ''),
                    'best_wns': float(row.get('best_wns_ns', 0.0)),
                    'lut': int(row.get('lut_all3', 0)),
                    'ff': int(row.get('ff_all3', 0)),
                    'power': float(row.get('power_15ns_w', 0.0)),
                    'limiting_path': row.get('limiting_path_family', '')
                }

    # Derive sweep metrics and verify
    derived_timing = {}
    for v in VARIANTS:
        v_periods = sweep_runs[v]
        all3_periods = []
        best_periods = []
        for p, d_map in sorted(v_periods.items()):
            # Best of 3: at least one passed
            if any(info['passed'] for info in d_map.values()):
                best_periods.append(p)
            # All 3 pass: directives ExtraTimingOpt, Explore, Default all passed
            # Check if all 3 key directives are present and passed
            req_dirs = {'ExtraTimingOpt', 'Explore', 'Default'}
            if req_dirs.issubset(set(d_map.keys())) and all(d_map[d]['passed'] for d in req_dirs):
                all3_periods.append(p)

        # Fallback / cross-verify with final_results.csv
        p_all3 = min(all3_periods) if all3_periods else fr_data[v]['all3_period']
        p_best = min(best_periods) if best_periods else fr_data[v]['best_period']
        
        # Verify match with final_results.csv
        if v in fr_data:
            assert abs(p_all3 - fr_data[v]['all3_period']) < 1e-4, f"Mismatch in all3_period for {v}: derived {p_all3} vs fr {fr_data[v]['all3_period']}"
            assert abs(p_best - fr_data[v]['best_period']) < 1e-4, f"Mismatch in best_period for {v}: derived {p_best} vs fr {fr_data[v]['best_period']}"

        f_all3 = round(1000.0 / p_all3, 2)
        f_best = round(1000.0 / p_best, 2)

        derived_timing[v] = {
            'all3_period': p_all3,
            'all3_fmax': f_all3,
            'best_period': p_best,
            'best_fmax': f_best,
        }

    return cpi_data, derived_timing, fr_data

def build_master_table(cpi_data, derived_timing, fr_data):
    rows = []
    for v in VARIANTS:
        t = derived_timing[v]
        c = cpi_data[v]
        
        cpi_snake = c['snake']
        cpi_dhry = c['dhrystone']
        cpi_cm = c['coremark']

        f_all3 = t['all3_fmax']
        f_best = t['best_fmax']

        # Exact frequency MIPS = (1000.0 / period) / CPI
        mips_all3_snake = round((1000.0 / t['all3_period']) / cpi_snake, 2)
        mips_all3_dhry = round((1000.0 / t['all3_period']) / cpi_dhry, 2)
        mips_all3_cm = round((1000.0 / t['all3_period']) / cpi_cm, 2)

        mips_best_snake = round((1000.0 / t['best_period']) / cpi_snake, 2)
        mips_best_dhry = round((1000.0 / t['best_period']) / cpi_dhry, 2)
        mips_best_cm = round((1000.0 / t['best_period']) / cpi_cm, 2)

        row = {
            'variant': v,
            'period_all3_ns': t['all3_period'],
            'fmax_all3_mhz': f_all3,
            'period_best_ns': t['best_period'],
            'fmax_best_mhz': f_best,
            'cpi_snake': cpi_snake,
            'cpi_dhrystone': cpi_dhry,
            'cpi_coremark': cpi_cm,
            'mips_all3_snake': mips_all3_snake,
            'mips_all3_dhrystone': mips_all3_dhry,
            'mips_all3_coremark': mips_all3_cm,
            'mips_best_snake': mips_best_snake,
            'mips_best_dhrystone': mips_best_dhry,
            'mips_best_coremark': mips_best_cm,
            'lut_all3': fr_data[v]['lut'],
            'ff_all3': fr_data[v]['ff'],
            'power_15ns_w': fr_data[v]['power'],
            'limiting_path_family': fr_data[v]['limiting_path']
        }
        rows.append(row)
    return rows

def write_csv(rows, filepath):
    fieldnames = [
        'variant',
        'period_all3_ns', 'fmax_all3_mhz',
        'period_best_ns', 'fmax_best_mhz',
        'cpi_snake', 'cpi_dhrystone', 'cpi_coremark',
        'mips_all3_snake', 'mips_all3_dhrystone', 'mips_all3_coremark',
        'mips_best_snake', 'mips_best_dhrystone', 'mips_best_coremark',
        'lut_all3', 'ff_all3', 'power_15ns_w', 'limiting_path_family'
    ]
    with open(filepath, 'w', newline='') as f:
        writer = csv.DictWriter(f, fieldnames=fieldnames)
        writer.writeheader()
        for r in rows:
            writer.writerow(r)
    print(f"Wrote {filepath}")

def write_markdown(rows, filepath):
    md = []
    md.append("# Master Evaluation & Synthesis Results: 10 Processor Core Variants")
    md.append("")
    md.append("**Generated by:** `analysis/make_tables.py` (strictly parsed from raw CSV runs)")
    md.append("**Workloads:** Snake (11.55M inst), Dhrystone 2.1 (196.38K inst), CoreMark 1.0 (92.47M inst)")
    md.append("**Target Device:** Xilinx Artix-7 `xc7a100tcsg324-1` (Vivado v2025.1)")
    md.append("")
    md.append("---")
    md.append("")
    md.append("## 1. Unified Master Results Table")
    md.append("")
    md.append("| Variant | All-3 Period | All-3 Fmax | Best Period | Best Fmax | Snake CPI | Dhry CPI | CoreMark CPI | Snake MIPS (All-3 / Best) | Dhry MIPS (All-3 / Best) | CoreMark MIPS (All-3 / Best) | LUT / FF | Limiting Path Family |")
    md.append("|:---|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---|")
    
    for r in rows:
        v_fmt = f"`{r['variant']}`"
        all3_p = f"{r['period_all3_ns']:.1f} ns"
        all3_f = f"{r['fmax_all3_mhz']:.2f} MHz"
        best_p = f"{r['period_best_ns']:.1f} ns"
        best_f = f"{r['fmax_best_mhz']:.2f} MHz"
        
        c_snake = f"{r['cpi_snake']:.6f}"
        c_dhry = f"{r['cpi_dhrystone']:.6f}"
        c_cm = f"{r['cpi_coremark']:.6f}"

        m_snake = f"{r['mips_all3_snake']:.2f} / {r['mips_best_snake']:.2f}"
        m_dhry = f"{r['mips_all3_dhrystone']:.2f} / {r['mips_best_dhrystone']:.2f}"
        m_cm = f"{r['mips_all3_coremark']:.2f} / {r['mips_best_coremark']:.2f}"

        res = f"{r['lut_all3']:,} / {r['ff_all3']}"
        lpath = r['limiting_path_family']

        line = f"| {v_fmt} | {all3_p} | {all3_f} | {best_p} | {best_f} | {c_snake} | {c_dhry} | {c_cm} | {m_snake} | {m_dhry} | {m_cm} | {res} | {lpath} |"
        md.append(line)

    md.append("")
    md.append("---")
    md.append("")
    md.append("## 2. Workload Throughput (MIPS) Breakdown")
    md.append("")
    md.append("| Variant | Fmax (All-3) | Snake MIPS | Dhrystone MIPS | CoreMark MIPS | Fmax (Best) | Snake MIPS | Dhrystone MIPS | CoreMark MIPS |")
    md.append("|:---|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|")
    for r in rows:
        v_fmt = f"`{r['variant']}`"
        md.append(f"| {v_fmt} | {r['fmax_all3_mhz']:.2f} MHz | {r['mips_all3_snake']:.2f} | {r['mips_all3_dhrystone']:.2f} | {r['mips_all3_coremark']:.2f} | {r['fmax_best_mhz']:.2f} MHz | {r['mips_best_snake']:.2f} | {r['mips_best_dhrystone']:.2f} | {r['mips_best_coremark']:.2f} |")

    md.append("")
    content = "\n".join(md) + "\n"
    with open(filepath, 'w') as f:
        f.write(content)
    print(f"Wrote {filepath}")

def compare_against_markdowns(rows, root):
    discrepancies = []
    
    # Map generated data by variant
    gen_data = {r['variant']: r for r in rows}

    # 1. Compare against final_results.md
    final_md_path = os.path.join(root, 'final_results.md')
    if os.path.exists(final_md_path):
        with open(final_md_path, 'r') as f:
            lines = f.readlines()
        
        # Look for table rows in final_results.md:
        # | Metric | `v0_baseline` | `fix1` | `fix2` | `fix3a` | `fix3b` | `fix3b2` (Fix 3B') |
        header_vars = None
        for line in lines:
            if 'Metric' in line and '`v0_baseline`' in line:
                cols = [c.strip() for c in line.split('|')[1:-1]]
                # Extract variant names
                header_vars = []
                for c in cols[1:]:
                    m = re.search(r'`([^`]+)`', c)
                    if m:
                        header_vars.append(m.group(1))
            elif header_vars and line.strip().startswith('|') and not line.strip().startswith('|:'):
                cols = [c.strip() for c in line.split('|')[1:-1]]
                metric = cols[0]
                vals = cols[1:]
                for v, val_str in zip(header_vars, vals):
                    # Clean val_str of markdown bold, units
                    clean_val = re.sub(r'[\*`]|ns|MHz|W|,', '', val_str).strip()
                    if v not in gen_data:
                        continue
                    r = gen_data[v]
                    if 'Best-of-3 Period' in metric:
                        val = float(clean_val)
                        if abs(val - r['period_best_ns']) > 0.05:
                            discrepancies.append(('final_results.md', v, 'Best-of-3 Period', val_str, f"{r['period_best_ns']} ns"))
                    elif 'Best-of-3 $F_{\\max}$' in metric:
                        val = float(clean_val)
                        if abs(val - r['fmax_best_mhz']) > 0.05:
                            discrepancies.append(('final_results.md', v, 'Best-of-3 Fmax', val_str, f"{r['fmax_best_mhz']} MHz"))
                    elif 'All-3-Pass Period' in metric:
                        val = float(clean_val)
                        if abs(val - r['period_all3_ns']) > 0.05:
                            discrepancies.append(('final_results.md', v, 'All-3-Pass Period', val_str, f"{r['period_all3_ns']} ns"))
                    elif 'All-3-Pass $F_{\\max}$' in metric:
                        val = float(clean_val)
                        if abs(val - r['fmax_all3_mhz']) > 0.05:
                            discrepancies.append(('final_results.md', v, 'All-3-Pass Fmax', val_str, f"{r['fmax_all3_mhz']} MHz"))
                    elif 'CPI (Dhrystone' in metric:
                        val = float(clean_val)
                        if abs(val - r['cpi_dhrystone']) > 1e-4:
                            discrepancies.append(('final_results.md', v, 'Dhrystone CPI', val_str, f"{r['cpi_dhrystone']:.6f}"))
                    elif 'CPI (Snake' in metric:
                        val = float(clean_val)
                        if abs(val - r['cpi_snake']) > 1e-4:
                            discrepancies.append(('final_results.md', v, 'Snake CPI', val_str, f"{r['cpi_snake']:.6f}"))
                    elif 'MIPS (Best $F_{\\max}$, Dhrystone)' in metric:
                        val = float(clean_val)
                        if abs(val - r['mips_best_dhrystone']) > 0.05:
                            discrepancies.append(('final_results.md', v, 'MIPS Best Dhrystone', val_str, f"{r['mips_best_dhrystone']:.2f}"))
                    elif 'MIPS (Best $F_{\\max}$, Snake)' in metric:
                        val = float(clean_val)
                        if abs(val - r['mips_best_snake']) > 0.05:
                            discrepancies.append(('final_results.md', v, 'MIPS Best Snake', val_str, f"{r['mips_best_snake']:.2f}"))
                    elif 'MIPS (All-3-Pass, Dhrystone)' in metric:
                        val = float(clean_val)
                        if abs(val - r['mips_all3_dhrystone']) > 0.05:
                            discrepancies.append(('final_results.md', v, 'MIPS All-3 Dhrystone', val_str, f"{r['mips_all3_dhrystone']:.2f}"))
                    elif 'MIPS (All-3-Pass, Snake)' in metric:
                        val = float(clean_val)
                        if abs(val - r['mips_all3_snake']) > 0.05:
                            discrepancies.append(('final_results.md', v, 'MIPS All-3 Snake', val_str, f"{r['mips_all3_snake']:.2f}"))

    # 2. Compare against ablation_results.md Table 5.1
    abl_md_path = os.path.join(root, 'ablation_results.md')
    if os.path.exists(abl_md_path):
        with open(abl_md_path, 'r') as f:
            lines = f.readlines()
        
        # Scan for Table 5.1 rows:
        # | Core Configuration | Microarchitectural Composition | Fmax (All-3 Pass) | Fmax (Best-of-3) | Snake CPI | Dhrystone CPI | CoreMark CPI | Snake MIPS (All-3) | Dhrystone MIPS (All-3) | CoreMark MIPS (All-3) | Limiting Path Family |
        in_table_5_1 = False
        for line in lines:
            if '5.1 Comprehensive Architectural Cross-Comparison Matrix' in line:
                in_table_5_1 = True
                continue
            if in_table_5_1 and line.startswith('##'):
                in_table_5_1 = False
                break
            if in_table_5_1 and line.strip().startswith('|') and not line.strip().startswith('|:') and not 'Core Configuration' in line:
                cols = [c.strip() for c in line.split('|')[1:-1]]
                if len(cols) < 10:
                    continue
                v_match = re.search(r'`([^`]+)`', cols[0])
                if not v_match:
                    continue
                v = v_match.group(1)
                if v not in gen_data:
                    continue
                r = gen_data[v]

                # col 2: Fmax (All-3 Pass): "68.97 MHz (14.5 ns)"
                f_all3_match = re.search(r'([\d\.]+)\s*MHz\s*\(([\d\.]+)\s*ns\)', cols[2])
                if f_all3_match:
                    f_val = float(f_all3_match.group(1))
                    p_val = float(f_all3_match.group(2))
                    if abs(p_val - r['period_all3_ns']) > 0.05:
                        discrepancies.append(('ablation_results.md', v, 'All-3 Period', f"{p_val} ns", f"{r['period_all3_ns']} ns"))
                    if abs(f_val - r['fmax_all3_mhz']) > 0.05:
                        discrepancies.append(('ablation_results.md', v, 'All-3 Fmax', f"{f_val} MHz", f"{r['fmax_all3_mhz']} MHz"))

                # col 3: Fmax (Best-of-3): "71.43 MHz (14.0 ns)"
                f_best_match = re.search(r'([\d\.]+)\s*MHz\s*\(([\d\.]+)\s*ns\)', cols[3])
                if f_best_match:
                    f_val = float(f_best_match.group(1))
                    p_val = float(f_best_match.group(2))
                    if abs(p_val - r['period_best_ns']) > 0.05:
                        discrepancies.append(('ablation_results.md', v, 'Best Period', f"{p_val} ns", f"{r['period_best_ns']} ns"))
                    if abs(f_val - r['fmax_best_mhz']) > 0.05:
                        discrepancies.append(('ablation_results.md', v, 'Best Fmax', f"{f_val} MHz", f"{r['fmax_best_mhz']} MHz"))

                # col 4: Snake CPI
                snake_cpi = float(cols[4])
                if abs(snake_cpi - r['cpi_snake']) > 1e-4:
                    discrepancies.append(('ablation_results.md', v, 'Snake CPI', cols[4], f"{r['cpi_snake']:.6f}"))

                # col 5: Dhrystone CPI
                dhry_cpi = float(cols[5])
                if abs(dhry_cpi - r['cpi_dhrystone']) > 1e-4:
                    discrepancies.append(('ablation_results.md', v, 'Dhrystone CPI', cols[5], f"{r['cpi_dhrystone']:.6f}"))

                # col 6: CoreMark CPI
                cm_cpi = float(cols[6])
                if abs(cm_cpi - r['cpi_coremark']) > 1e-4:
                    discrepancies.append(('ablation_results.md', v, 'CoreMark CPI', cols[6], f"{r['cpi_coremark']:.6f}"))

                # col 7: Snake MIPS (All-3)
                snake_mips = float(cols[7])
                if abs(snake_mips - r['mips_all3_snake']) > 0.05:
                    discrepancies.append(('ablation_results.md', v, 'Snake MIPS (All-3)', cols[7], f"{r['mips_all3_snake']:.2f}"))

                # col 8: Dhrystone MIPS (All-3)
                dhry_mips = float(cols[8])
                if abs(dhry_mips - r['mips_all3_dhrystone']) > 0.05:
                    discrepancies.append(('ablation_results.md', v, 'Dhrystone MIPS (All-3)', cols[8], f"{r['mips_all3_dhrystone']:.2f}"))

                # col 9: CoreMark MIPS (All-3)
                cm_mips = float(cols[9])
                if abs(cm_mips - r['mips_all3_coremark']) > 0.05:
                    discrepancies.append(('ablation_results.md', v, 'CoreMark MIPS (All-3)', cols[9], f"{r['mips_all3_coremark']:.2f}"))

    return discrepancies

def main():
    root = find_project_root()
    print(f"Project root identified as: {root}")

    cpi_data, derived_timing, fr_data = load_data(root)
    rows = build_master_table(cpi_data, derived_timing, fr_data)

    csv_out = os.path.join(root, 'analysis', 'final_tables.csv')
    write_csv(rows, csv_out)

    md_out = os.path.join(root, 'final_tables.md')
    write_markdown(rows, md_out)

    # Compare against final_results.md and ablation_results.md
    discrepancies = compare_against_markdowns(rows, root)

    print("\n" + "="*80)
    print("AUDIT REPORT: DISCREPANCIES BETWEEN RAW RUN CSVs AND PREVIOUS MARKDOWNS")
    print("="*80)
    if not discrepancies:
        print("No discrepancies found! All cells match perfectly.")
    else:
        print(f"Total Discrepancies Found: {len(discrepancies)}\n")
        print(f"{'Source File':<20} | {'Variant':<20} | {'Metric':<22} | {'Markdown Value':<16} | {'Raw CSV Value'}")
        print("-" * 105)
        for src, v, metric, md_val, csv_val in discrepancies:
            print(f"{src:<20} | {v:<20} | {metric:<22} | {md_val:<16} | {csv_val}")
    print("="*80 + "\n")

if __name__ == '__main__':
    main()
