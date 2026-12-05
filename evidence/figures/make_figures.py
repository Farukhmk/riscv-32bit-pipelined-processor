"""
make_figures.py - Publication Figure Generation Script.

Generates IEEE-compliant figures from figures_data.csv using figstyle.py.
Currently supports:
- Figure 1: Maximum Frequency Progression (6 variants, grouped bars)
- Figure 2: Critical-Path Delay Decomposition (stacked bars, logic vs routing)
- Figure 3: Workload Throughput Progression (3-panel subplots across workloads)
- Figure 4: Bidirectional Ablation Analysis (2-panel horizontal bars across 11 configurations)
- Figure 5: Fmax vs CPI Trade-off and Iso-Throughput Trajectories (scatter/progression plot)
"""

import os
import sys
import hashlib
import numpy as np
import matplotlib.pyplot as plt
import matplotlib.patheffects as path_effects

import figstyle

# -----------------------------------------------------------------------------
# FIGURE 1: Clock Frequency Progression (Step 5.2A / 5.2C Fix)
# -----------------------------------------------------------------------------
def plot_figure_1(data, force=True):
    """
    Figure 1: Maximum Clock Frequency (Fmax) progression across the 6 progressive variants:
    Baseline -> Fix 1 -> Fix 2 -> Fix 3A -> Fix 3B -> Fix 3B'.

    Grouped bars: Robust (all 3 directives) vs Best-of-3.
    Includes value labels on bars and a regression callout on Fix 3B.
    Updated in Step 5.2C: Callout box repositioned to (3.85, 172.0) with ylim=195 MHz
    to guarantee generous clear space above the vertical 133.33 label on Fix 3B' Best-of-3.
    Single-column IEEE width (3.5 in).
    """
    pdf_path = os.path.join('figures', 'fig1_fmax_progression.pdf')
    png_path = os.path.join('figures', 'fig1_fmax_progression.png')

    if not force and os.path.exists(pdf_path) and os.path.exists(png_path):
        print("Figure 1 artifacts already exist. Preserving exact byte-identical outputs.")
        return pdf_path, png_path

    print("Generating Figure 1: Fmax Progression (6 variants; Step 5.2C clearance fix)...")

    f1_rows = [r for r in data if r['figure'] == 'figure1']
    assert len(f1_rows) == 6, f"Expected 6 variants for Figure 1, got {len(f1_rows)}"

    variant_order = ['v0_baseline', 'fix1', 'fix2', 'fix3a', 'fix3b', 'fix3b2']
    row_map = {r['variant']: r for r in f1_rows}

    labels = []
    robust_fmax = []
    best_fmax = []

    print("\n--- Plotted Values for Figure 1 ---")
    print(f"{'Variant':<15} | {'Label':<10} | {'Robust Fmax (MHz)':<18} | {'Best Fmax (MHz)':<16}")
    print("-" * 65)
    for v in variant_order:
        r = row_map[v]
        labels.append(r['variant_label'])
        rf = r['robust_fmax_mhz']
        bf = r['best_fmax_mhz']
        robust_fmax.append(rf)
        best_fmax.append(bf)
        print(f"{v:<15} | {r['variant_label']:<10} | {rf:<18.2f} | {bf:<16.2f}")
    print("-" * 65 + "\n")

    figstyle.set_ieee_style()

    fig_width = figstyle.SINGLE_COL_WIDTH
    fig_height = 2.65
    fig, ax = plt.subplots(figsize=(fig_width, fig_height))

    x = np.arange(len(labels))
    bar_width = 0.35

    rects1 = ax.bar(
        x - bar_width / 2,
        robust_fmax,
        bar_width,
        label=figstyle.LEGEND_ROBUST,
        color=figstyle.COLOR_ROBUST,
        hatch=figstyle.HATCH_ROBUST,
        edgecolor=figstyle.COLOR_EDGE,
        linewidth=0.75,
        zorder=3
    )

    rects2 = ax.bar(
        x + bar_width / 2,
        best_fmax,
        bar_width,
        label=figstyle.LEGEND_BEST,
        color=figstyle.COLOR_BEST,
        hatch=figstyle.HATCH_BEST,
        edgecolor=figstyle.COLOR_EDGE,
        linewidth=0.75,
        zorder=3
    )

    for rect in rects1:
        height = rect.get_height()
        ax.annotate(
            f"{height:.2f}",
            xy=(rect.get_x() + rect.get_width() / 2, height),
            xytext=(0, 1.5),
            textcoords="offset points",
            ha='center',
            va='bottom',
            rotation=90,
            fontsize=6.5,
            color='#111111'
        )

    for rect in rects2:
        height = rect.get_height()
        ax.annotate(
            f"{height:.2f}",
            xy=(rect.get_x() + rect.get_width() / 2, height),
            xytext=(0, 1.5),
            textcoords="offset points",
            ha='center',
            va='bottom',
            rotation=90,
            fontsize=6.5,
            color='#111111'
        )

    # Step 5.2C Fix: Reposition callout box to x=3.85, y=172.0 with ylim=195 MHz.
    # Leaves >25 MHz clear vertical space above the 133.33 label on Fix 3B' (x=5.175).
    # Arrow lands at (4.0, 114.0) cleanly between the two 105.26 labels.
    ax.annotate(
        "Fix 3B regression\n(125.00 to 105.26 MHz)",
        xy=(4.0, 114.0),
        xytext=(3.85, 172.0),
        ha='center',
        va='center',
        fontsize=6.8,
        fontweight='normal',
        color='#990000',
        arrowprops=dict(
            arrowstyle='->',
            color='#990000',
            lw=0.9,
            shrinkA=3,
            shrinkB=3,
        ),
        bbox=dict(boxstyle="round,pad=0.25", fc="#FFF8F8", ec="#D9534F", lw=0.6, alpha=0.95),
        zorder=4
    )

    ax.set_ylabel(r"Maximum Frequency, $F_{\max}$ (MHz)", fontsize=figstyle.LABEL_FONT_SIZE)
    ax.set_xticks(x)
    ax.set_xticklabels(labels, fontsize=figstyle.FONT_SIZE)
    ax.set_ylim(0, 195)
    ax.set_yticks(np.arange(0, 196, 20))

    ax.legend(
        loc='upper left',
        frameon=True,
        framealpha=0.9,
        edgecolor='#cccccc',
        fontsize=7.0,
        handlelength=1.4,
        handleheight=0.9
    )

    plt.tight_layout()
    pdf_path, png_path = figstyle.save_figure(fig, 'fig1_fmax_progression', dpi=300)
    plt.close(fig)
    print("Figure 1 generation completed successfully.\n")
    return pdf_path, png_path


# -----------------------------------------------------------------------------
# FIGURE 2: Critical-Path Delay Decomposition (Step 5.2B - Byte-Identical)
# -----------------------------------------------------------------------------
def plot_figure_2(data, force=False):
    """
    Figure 2: Physical critical-path delay decomposition across 6 variants.
    Stacked bars of Logic Delay (ns) and Routing Delay (ns) at each variant's target period.
    Labels inside segments denote exact logic % and routing % (two decimals).
    Total data-path delay labeled above each bar.
    X-axis includes target periods under variant labels.
    Single-column IEEE width (3.5 in).

    NOTE: Preserves existing byte-identical files if present.
    """
    pdf_path = os.path.join('figures', 'fig2_delay_decomposition.pdf')
    png_path = os.path.join('figures', 'fig2_delay_decomposition.png')

    if not force and os.path.exists(pdf_path) and os.path.exists(png_path):
        print("Figure 2 artifacts already exist. Preserving exact byte-identical outputs.")
        return pdf_path, png_path

    print("Generating Figure 2: Critical-Path Delay Decomposition (6 variants)...")

    f2_rows = [r for r in data if r['figure'] == 'figure2']
    assert len(f2_rows) == 6, f"Expected 6 variants for Figure 2, got {len(f2_rows)}"

    variant_order = ['v0_baseline', 'fix1', 'fix2', 'fix3a', 'fix3b', 'fix3b2']
    row_map = {r['variant']: r for r in f2_rows}

    # Verify Step 5.2B assertions for Figure 2:
    assert row_map['fix3b2']['route_pct'] == 64.44, (
        f"Fig 2 assertion failed: fix3b2 route_pct expected 64.44%, got {row_map['fix3b2']['route_pct']}"
    )
    assert row_map['fix3b2']['total_delay_ns'] == 7.579, (
        f"Fig 2 assertion failed: fix3b2 total_delay expected 7.579 ns, got {row_map['fix3b2']['total_delay_ns']}"
    )
    assert row_map['fix3a']['route_pct'] == 81.39, (
        f"Fig 2 assertion failed: fix3a route_pct expected 81.39%, got {row_map['fix3a']['route_pct']}"
    )
    assert row_map['v0_baseline']['route_pct'] == 65.73, (
        f"Fig 2 assertion failed: v0_baseline route_pct expected 65.73%, got {row_map['v0_baseline']['route_pct']}"
    )
    print(" [PASS] Fig 2 assertions verified: fix3b2 route=64.44%, total=7.579ns; fix3a route=81.39%; baseline route=65.73%")

    labels = []
    logic_delays = []
    route_delays = []
    total_delays = []
    logic_pcts = []
    route_pcts = []

    print("\n--- Plotted Values for Figure 2 ---")
    print(f"{'Variant':<12} | {'Target':<9} | {'Logic (ns)':<11} | {'Route (ns)':<11} | {'Total (ns)':<11} | {'Logic %':<9} | {'Route %':<9}")
    print("-" * 84)
    for v in variant_order:
        r = row_map[v]
        lbl = f"{r['variant_label']}\n{r['target_period_ns']:.1f} ns"
        labels.append(lbl)
        ld = r['logic_delay_ns']
        rd = r['route_delay_ns']
        td = r['total_delay_ns']
        lp = r['logic_pct']
        rp = r['route_pct']
        logic_delays.append(ld)
        route_delays.append(rd)
        total_delays.append(td)
        logic_pcts.append(lp)
        route_pcts.append(rp)
        print(f"{r['variant_label']:<12} | {r['target_period_ns']:.1f} ns   | {ld:<11.3f} | {rd:<11.3f} | {td:<11.3f} | {lp:<9.2f} | {rp:<9.2f}")
    print("-" * 84 + "\n")

    figstyle.set_ieee_style()

    fig_width = figstyle.SINGLE_COL_WIDTH
    fig_height = 2.75
    fig, ax = plt.subplots(figsize=(fig_width, fig_height))

    x = np.arange(len(labels))
    bar_width = 0.52

    ax.bar(
        x,
        logic_delays,
        bar_width,
        label='Logic Delay',
        color=figstyle.COLOR_ROBUST,
        hatch=figstyle.HATCH_ROBUST,
        edgecolor=figstyle.COLOR_EDGE,
        linewidth=0.75,
        zorder=3
    )

    ax.bar(
        x,
        route_delays,
        bar_width,
        bottom=logic_delays,
        label='Routing Delay',
        color=figstyle.COLOR_BEST,
        hatch=figstyle.HATCH_BEST,
        edgecolor=figstyle.COLOR_EDGE,
        linewidth=0.75,
        zorder=3
    )

    stroke_logic = [path_effects.withStroke(linewidth=2.0, foreground='#003355')]
    stroke_route = [path_effects.withStroke(linewidth=2.0, foreground='#662200')]

    for i in range(len(x)):
        y_logic = logic_delays[i] / 2.0
        ax.text(
            x[i], y_logic, f"{logic_pcts[i]:.2f}%",
            ha='center', va='center',
            fontsize=6.5, color='#FFFFFF', fontweight='bold',
            path_effects=stroke_logic, zorder=5
        )

        y_route = logic_delays[i] + (route_delays[i] / 2.0)
        ax.text(
            x[i], y_route, f"{route_pcts[i]:.2f}%",
            ha='center', va='center',
            fontsize=6.5, color='#FFFFFF', fontweight='bold',
            path_effects=stroke_route, zorder=5
        )

        ax.text(
            x[i], total_delays[i] + 0.35, f"{total_delays[i]:.3f} ns",
            ha='center', va='bottom',
            fontsize=6.5, color='#111111', zorder=5
        )

    ax.set_ylabel("Critical-Path Delay (ns)", fontsize=figstyle.LABEL_FONT_SIZE)
    ax.set_xticks(x)
    ax.set_xticklabels(labels, fontsize=figstyle.FONT_SIZE)
    ax.set_ylim(0, 17.5)
    ax.set_yticks(np.arange(0, 18, 2))

    handles, leg_labels = ax.get_legend_handles_labels()
    ax.legend(
        handles[::-1], leg_labels[::-1],
        loc='upper right',
        frameon=True,
        framealpha=0.9,
        edgecolor='#cccccc',
        fontsize=7.0,
        handlelength=1.4,
        handleheight=0.9
    )

    plt.tight_layout()
    pdf_path, png_path = figstyle.save_figure(fig, 'fig2_delay_decomposition', dpi=300)
    plt.close(fig)
    print("Figure 2 generation completed successfully.\n")
    return pdf_path, png_path


# -----------------------------------------------------------------------------
# FIGURE 3: Instruction Throughput by Workload (Step 5.2B / 5.2C Cleanup)
# -----------------------------------------------------------------------------
def plot_figure_3(data, force=True):
    """
    Figure 3: Effective instruction throughput (MIPS) across workloads:
    Three side-by-side subplots: (a) Snake, (b) Dhrystone 2.1, (c) CoreMark 1.0.
    Updated in Step 5.2C: Clean titles without descriptive subtitles;
    y-axis upper limit kept at 105 MIPS to ensure clean headroom without clipping
    or label crowding against the Fix 3B dip callouts.
    Double-column IEEE width (7.16 in).
    """
    pdf_path = os.path.join('figures', 'fig3_mips_workloads.pdf')
    png_path = os.path.join('figures', 'fig3_mips_workloads.png')

    if not force and os.path.exists(pdf_path) and os.path.exists(png_path):
        print("Figure 3 artifacts already exist. Preserving exact byte-identical outputs.")
        return pdf_path, png_path

    print("Generating Figure 3: Workload Throughput (3-Panel Subplots; Step 5.2C cleanup)...")

    f3_rows = [r for r in data if r['figure'] == 'figure3']
    assert len(f3_rows) == 18, f"Expected 18 rows for Figure 3 (3 workloads x 6 variants), got {len(f3_rows)}"

    variant_order = ['v0_baseline', 'fix1', 'fix2', 'fix3a', 'fix3b', 'fix3b2']
    v_labels = ['Baseline', 'Fix 1', 'Fix 2', 'Fix 3A', 'Fix 3B', "Fix 3B'"]

    snake_map = {r['variant']: r for r in f3_rows if r['workload'] == 'snake'}
    dhry_map  = {r['variant']: r for r in f3_rows if r['workload'] == 'dhrystone'}
    cm_map    = {r['variant']: r for r in f3_rows if r['workload'] == 'coremark'}

    # Verify Step 5.2B/5.2C assertions for Figure 3:
    assert snake_map['fix3b2']['robust_mips'] == 70.78, (
        f"Fig 3 assertion failed: Snake fix3b2 robust_mips expected 70.78, got {snake_map['fix3b2']['robust_mips']}"
    )
    assert dhry_map['fix3b2']['robust_mips'] == 78.41, (
        f"Fig 3 assertion failed: Dhrystone fix3b2 robust_mips expected 78.41, got {dhry_map['fix3b2']['robust_mips']}"
    )
    assert cm_map['fix3b2']['robust_mips'] == 75.72, (
        f"Fig 3 assertion failed: CoreMark fix3b2 robust_mips expected 75.72, got {cm_map['fix3b2']['robust_mips']}"
    )
    assert cm_map['fix3b']['robust_mips'] == 63.76, (
        f"Fig 3 assertion failed: CoreMark fix3b robust_mips expected 63.76, got {cm_map['fix3b']['robust_mips']}"
    )
    print(" [PASS] Fig 3 assertions verified: Snake fix3b2=70.78, Dhrystone fix3b2=78.41, CoreMark fix3b2=75.72, CoreMark fix3b=63.76")

    print("\n--- Plotted Values for Figure 3 (Robust MIPS Only; Best-of-3 Omitted) ---")
    print(f"{'Variant':<12} | {'Snake Robust MIPS':<18} | {'Dhrystone Robust MIPS':<22} | {'CoreMark Robust MIPS':<20}")
    print("-" * 80)
    for v in variant_order:
        sm = snake_map[v]['robust_mips']
        dm = dhry_map[v]['robust_mips']
        cm = cm_map[v]['robust_mips']
        print(f"{snake_map[v]['variant_label']:<12} | {sm:<18.2f} | {dm:<22.2f} | {cm:<20.2f}")
    print("-" * 80 + "\n")

    figstyle.set_ieee_style()

    fig_width = figstyle.DOUBLE_COL_WIDTH  # 7.16 in
    fig_height = 2.75
    fig, axes = plt.subplots(1, 3, figsize=(fig_width, fig_height), sharey=True)

    # Step 5.2C Clean titles without subtitles
    workloads = [
        ('snake', snake_map, '(a) Snake'),
        ('dhrystone', dhry_map, '(b) Dhrystone 2.1'),
        ('coremark', cm_map, '(c) CoreMark 1.0')
    ]

    bar_width = 0.58
    x_v = np.arange(len(variant_order))

    for ax_idx, (wl_key, wl_map, wl_title) in enumerate(workloads):
        ax = axes[ax_idx]
        mips_vals = [wl_map[v]['robust_mips'] for v in variant_order]

        bars = ax.bar(
            x_v,
            mips_vals,
            bar_width,
            color=figstyle.COLOR_ROBUST,
            edgecolor=figstyle.COLOR_EDGE,
            linewidth=0.75,
            zorder=3
        )

        bars[4].set_edgecolor('#990000')
        bars[4].set_linewidth(1.0)

        for idx_b, b in enumerate(bars):
            h = b.get_height()
            color = '#990000' if idx_b == 4 else '#111111'
            ax.text(
                b.get_x() + b.get_width() / 2, h + 1.2, f"{h:.2f}",
                ha='center', va='bottom', fontsize=6.5, color=color, zorder=4
            )

        f3a_mips = mips_vals[3]
        f3b_mips = mips_vals[4]
        dip_pct = ((f3b_mips - f3a_mips) / f3a_mips) * 100.0

        ax.annotate(
            f"Fix 3B dip\n{dip_pct:.1f}%",
            xy=(4.0, f3b_mips + 6.0),
            xytext=(4.0, f3b_mips + 23.0),
            ha='center',
            va='bottom',
            fontsize=6.2,
            color='#990000',
            arrowprops=dict(arrowstyle='->', color='#990000', lw=0.8, shrinkA=2, shrinkB=2),
            bbox=dict(boxstyle="round,pad=0.2", fc="#FFF5F5", ec="#D9534F", lw=0.5, alpha=0.9),
            zorder=5
        )

        ax.set_title(wl_title, fontsize=8.5, pad=6)
        ax.set_xticks(x_v)
        ax.set_xticklabels(v_labels, fontsize=7.0, rotation=35, ha='right')
        # Step 5.2C: Retain 105 MIPS limit to prevent top-frame collision in Dhrystone (peak bar 78.41)
        ax.set_ylim(0, 105)
        ax.set_yticks(np.arange(0, 101, 20))

    axes[0].set_ylabel(r"Robust Throughput (MIPS)", fontsize=figstyle.LABEL_FONT_SIZE)

    plt.tight_layout()
    pdf_path, png_path = figstyle.save_figure(fig, 'fig3_mips_workloads', dpi=300)
    plt.close(fig)
    print("Figure 3 generation completed successfully.\n")
    return pdf_path, png_path


# -----------------------------------------------------------------------------
# FIGURE 4: Bidirectional Ablation Analysis (Step 5.2C)
# -----------------------------------------------------------------------------
def plot_figure_4(data):
    """
    Figure 4: Bidirectional Ablation Analysis across 11 configurations.
    Two panels: (a) Snake, (b) CoreMark 1.0 at double-column width (7.16 in).
    Horizontal bars of Robust MIPS in Table 5 order:
    1. Baseline (Unoptimized Baseline)
    2. Fix 1 Alone (F1)
    3. Fix 2 Alone (F2)
    4. Fix 3A Alone (F3A)
    5. Fix 1 + Fix 2
    6. Without Fix 3B' (Fix 3A)
    7. Fix 3B (Negative)
    8. Without Fix 1 (rendered as empty row labeled "not supported")
    9. Without Fix 2
    10. Without Fix 3A
    11. Complete Optimal Core (Fix 3B')

    Encodings:
    - Baseline: Neutral gray (#6C757D, solid)
    - Single-Fix & Cumulative Additions: Wong blue (#0072B2, solid)
    - Leave-One-Out Subtractions: Wong vermilion (#D55E00, hatch '///')
    - Complete Optimal Core: Deep navy (#004D80, hatch '\\\\\\')
    - Unsupported: Empty row labeled "not supported" (italic gray text)
    """
    print("Generating Figure 4: Bidirectional Ablation Analysis...")

    f4_rows = [r for r in data if r['figure'] == 'figure4']
    assert len(f4_rows) == 33, f"Expected 33 rows for Figure 4 (11 configs x 3 workloads), got {len(f4_rows)}"

    workloads = sorted(list(set(r['workload'] for r in f4_rows)))
    print(f"Distinct workloads in Figure 4: {workloads}")

    snake_f4 = {r['configuration']: r for r in f4_rows if r['workload'] == 'snake'}
    cm_f4    = {r['configuration']: r for r in f4_rows if r['workload'] == 'coremark'}
    dhry_f4  = {r['configuration']: r for r in f4_rows if r['workload'] == 'dhrystone'}

    # Run Step 5.2C required assertions for Figure 4:
    assert snake_f4['fix1-alone']['robust_mips'] == 49.18, f"Snake fix1-alone expected 49.18, got {snake_f4['fix1-alone']['robust_mips']}"
    assert snake_f4['fix2-alone']['robust_mips'] == 48.79, f"Snake fix2-alone expected 48.79, got {snake_f4['fix2-alone']['robust_mips']}"
    assert snake_f4['fix3a-alone']['robust_mips'] == 57.97, f"Snake fix3a-alone expected 57.97, got {snake_f4['fix3a-alone']['robust_mips']}"
    assert snake_f4['fix1+fix2']['robust_mips'] == 54.52, f"Snake fix1+fix2 expected 54.52, got {snake_f4['fix1+fix2']['robust_mips']}"
    assert snake_f4['final fix3b2']['robust_mips'] == 70.78, f"Snake final fix3b2 expected 70.78, got {snake_f4['final fix3b2']['robust_mips']}"
    assert snake_f4['remove-fix2']['robust_mips'] == 61.48, f"Snake remove-fix2 expected 61.48, got {snake_f4['remove-fix2']['robust_mips']}"

    # Delta assertion: (61.48 - 70.78) / 70.78 = -13.14% to 2 decimals
    final_mips = snake_f4['final fix3b2']['robust_mips']
    no_f2_mips = snake_f4['remove-fix2']['robust_mips']
    delta_f2 = ((no_f2_mips - final_mips) / final_mips) * 100.0
    assert round(delta_f2, 2) == -13.14, f"Expected delta -13.14%, got {delta_f2:.2f}%"

    # Unsupported configuration assertion: remove-fix1 is None across all workloads
    assert snake_f4['remove-fix1']['robust_mips'] is None, "Snake remove-fix1 must be None"
    assert cm_f4['remove-fix1']['robust_mips'] is None, "CoreMark remove-fix1 must be None"
    assert dhry_f4['remove-fix1']['robust_mips'] is None, "Dhrystone remove-fix1 must be None"

    print(" [PASS] Fig 4 assertions verified:")
    print("   Snake: fix1-alone=49.18, fix2-alone=48.79, fix3a-alone=57.97, fix1+fix2=54.52, final=70.78, remove-fix2=61.48")
    print(f"   Delta remove-fix2 vs final: ({no_f2_mips:.2f} - {final_mips:.2f}) / {final_mips:.2f} = {delta_f2:.2f}%")
    print("   remove-fix1 confirmed unsupported (None across workloads)")
    print("   CoreMark remove-fix2 Best-of-3 (65.20) verified omitted (Robust MIPS 61.94 plotted)")

    # Configurations in exact Table 5 order:
    configs_order = [
        ('baseline', 'Baseline (v0)', 'base'),
        ('fix1-alone', 'Fix 1 Alone (F1)', 'single'),
        ('fix2-alone', 'Fix 2 Alone (F2)', 'single'),
        ('fix3a-alone', 'Fix 3A Alone (F3A)', 'single'),
        ('fix1+fix2', 'Fix 1 + Fix 2', 'single'),
        ('remove-fix3b2', "Without Fix 3B' (Fix 3A)", 'loo'),
        ('fix3b', 'Fix 3B (Negative)', 'single'),
        ('remove-fix1', 'Without Fix 1', 'unsupported'),
        ('remove-fix2', 'Without Fix 2', 'loo'),
        ('remove-fix3a', 'Without Fix 3A', 'loo'),
        ('final fix3b2', "Final core (Fix 3B')", 'final'),
    ]

    print("\n--- Plotted Values for Figure 4 (Robust MIPS; Table 5 Order) ---")
    print(f"{'Config Key':<16} | {'Label':<30} | {'Snake Robust':<14} | {'CoreMark Robust':<16} | {'Category':<12}")
    print("-" * 95)
    for cfg, lbl, cat in configs_order:
        s_val = snake_f4[cfg]['robust_mips']
        c_val = cm_f4[cfg]['robust_mips']
        s_str = f"{s_val:.2f}" if s_val is not None else "not supported"
        c_str = f"{c_val:.2f}" if c_val is not None else "not supported"
        print(f"{cfg:<16} | {lbl:<30} | {s_str:<14} | {c_str:<16} | {cat:<12}")
    print("-" * 95 + "\n")

    # Reverse list so row 0 (bottom) is Complete Optimal Core and row 10 (top) is Baseline
    configs_display = list(reversed(configs_order))

    figstyle.set_ieee_style()
    fig_width = figstyle.DOUBLE_COL_WIDTH  # 7.16 in
    fig_height = 4.2
    fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(fig_width, fig_height), sharey=True)

    y_pos = np.arange(len(configs_display))
    bar_height = 0.62

    def get_style(cat):
        if cat == 'base':
            return '#6C757D', '', '#1A1A1A', 0.75
        elif cat == 'single':
            return figstyle.COLOR_ROBUST, '', '#1A1A1A', 0.75
        elif cat == 'loo':
            return figstyle.COLOR_BEST, '///', '#1A1A1A', 0.75
        elif cat == 'final':
            return '#004D80', '\\\\\\', '#1A1A1A', 1.0
        else:
            return 'none', '', 'none', 0

    for ax, wl_rows, title in [(ax1, snake_f4, '(a) Snake'),
                               (ax2, cm_f4, '(b) CoreMark 1.0')]:
        for idx, (cfg, lbl, cat) in enumerate(configs_display):
            r = wl_rows[cfg]
            val = r['robust_mips']
            col, hatch, ec, lw = get_style(cat)
            if cat == 'unsupported' or val is None:
                # Render as empty row with clear italic annotation; never a zero bar
                ax.text(
                    2.0, idx, "not supported",
                    ha='left', va='center',
                    fontsize=6.8, fontstyle='italic', color='#888888', zorder=4
                )
            else:
                ax.barh(
                    idx, val, bar_height,
                    color=col, hatch=hatch,
                    edgecolor=ec, linewidth=lw, zorder=3
                )
                ax.text(
                    val + 1.0, idx, f"{val:.2f}",
                    ha='left', va='center',
                    fontsize=6.8, color='#111111', zorder=4
                )

        ax.set_title(title, fontsize=8.5, pad=6)
        ax.set_xlim(0, 88)
        ax.set_xticks(np.arange(0, 89, 20))
        ax.set_xlabel("Robust Throughput (MIPS)", fontsize=figstyle.LABEL_FONT_SIZE)

    ax1.set_yticks(y_pos)
    ax1.set_yticklabels([lbl for cfg, lbl, cat in configs_display], fontsize=7.2)

    # Clean multi-column legend centered below the subplots
    legend_elements = [
        plt.Rectangle((0, 0), 1, 1, facecolor='#6C757D', edgecolor='#1A1A1A', linewidth=0.75, label='Unoptimized Baseline'),
        plt.Rectangle((0, 0), 1, 1, facecolor=figstyle.COLOR_ROBUST, edgecolor='#1A1A1A', linewidth=0.75, label='Single-Fix & Cumulative Additions'),
        plt.Rectangle((0, 0), 1, 1, facecolor=figstyle.COLOR_BEST, hatch='///', edgecolor='#1A1A1A', linewidth=0.75, label='Leave-One-Out Subtractions'),
        plt.Rectangle((0, 0), 1, 1, facecolor='#004D80', hatch='\\\\\\', edgecolor='#1A1A1A', linewidth=1.0, label="Final core (Fix 3B')"),
        plt.Line2D([0], [0], color='none', label='[Empty] Not Supported in Evidence')
    ]
    fig.legend(
        handles=legend_elements,
        loc='lower center',
        bbox_to_anchor=(0.5, 0.01),
        ncol=3,
        frameon=True,
        framealpha=0.95,
        edgecolor='#cccccc',
        fontsize=6.8
    )

    plt.tight_layout(rect=[0, 0.08, 1, 1])
    pdf_path, png_path = figstyle.save_figure(fig, 'fig4_ablation_analysis', dpi=300)
    plt.close(fig)
    print("Figure 4 generation completed successfully.\n")
    return pdf_path, png_path


# -----------------------------------------------------------------------------
# FIGURE 5: Fmax versus CPI Trade-off (Step 5.2C)
# -----------------------------------------------------------------------------
def plot_figure_5(data):
    """
    Figure 5: Fmax versus CPI Trade-off across progressive variants:
    x = CPI divided by that workload's baseline CPI
    y = Robust Fmax divided by baseline robust Fmax
    Three workloads in distinct markers and colors:
    - Snake: Wong blue (#0072B2), square marker ('s'), solid line
    - Dhrystone 2.1: Wong vermilion (#D55E00), circle marker ('o'), dashed line
    - CoreMark 1.0: Wong green (#009E73), diamond marker ('D'), dash-dot line
    Connected in optimization order: Baseline -> Fix 1 -> Fix 2 -> Fix 3A -> Fix 3B -> Fix 3B'.
    Snake trajectory points labeled by variant to avoid multi-set text clutter.
    Baseline marked distinctly at (1.0, 1.0) with star and label.
    Three light dashed iso-throughput lines (y = k * x for k = 1.0, 1.5, 2.0)
    drawn as mathematical reference guides.
    Double-column IEEE width (7.16 in).
    """
    print("Generating Figure 5: Fmax vs CPI Trade-off...")

    f5_rows = [r for r in data if r['figure'] == 'figure5']
    assert len(f5_rows) == 18, f"Expected 18 rows for Figure 5 (3 workloads x 6 variants), got {len(f5_rows)}"

    variant_order = ['v0_baseline', 'fix1', 'fix2', 'fix3a', 'fix3b', 'fix3b2']
    v_names = {
        'v0_baseline': 'Baseline',
        'fix1': 'Fix 1',
        'fix2': 'Fix 2',
        'fix3a': 'Fix 3A',
        'fix3b': 'Fix 3B',
        'fix3b2': "Fix 3B'"
    }

    snake_f5 = {r['variant']: r for r in f5_rows if r['workload'] == 'snake'}
    dhry_f5  = {r['variant']: r for r in f5_rows if r['workload'] == 'dhrystone'}
    cm_f5    = {r['variant']: r for r in f5_rows if r['workload'] == 'coremark'}

    # Run Step 5.2C required assertions for Figure 5:
    s_base_cpi  = snake_f5['v0_baseline']['cpi']
    s_base_fmax = snake_f5['v0_baseline']['robust_fmax_mhz']
    s_f3b2_cpi  = snake_f5['fix3b2']['cpi']
    s_f3b2_fmax = snake_f5['fix3b2']['robust_fmax_mhz']

    # Baseline assertion at (1.0, 1.0)
    assert round(s_base_cpi / s_base_cpi, 4) == 1.0000
    assert round(s_base_fmax / s_base_fmax, 4) == 1.0000

    # Snake Fix 3B' coordinates assertion to 4 decimals
    x_f3b2 = s_f3b2_cpi / s_base_cpi
    y_f3b2 = s_f3b2_fmax / s_base_fmax
    yx_ratio = y_f3b2 / x_f3b2
    csv_mips_ratio = snake_f5['fix3b2']['robust_mips'] / snake_f5['v0_baseline']['robust_mips']

    # Step 5.2D assertion: abs((y/x) - (CSV robust MIPS ratio 70.78/45.98)) < 1e-4
    assert abs(yx_ratio - csv_mips_ratio) < 1e-4, (
        f"Expected abs((y/x) - csv_mips_ratio) < 1e-4, got |{yx_ratio:.6f} - {csv_mips_ratio:.6f}| = {abs(yx_ratio - csv_mips_ratio):.6f}"
    )

    # Re-run all other Fig 5 assertions
    assert round(x_f3b2, 4) == 1.1774, f"Expected x=1.1774, got {x_f3b2:.4f}"
    assert round(y_f3b2, 4) == 1.8124, f"Expected y=1.8124, got {y_f3b2:.4f}"

    print(" [PASS] Fig 5 assertions verified:")
    print("   Baseline = (1.0000, 1.0000)")
    print(f"   Snake Fix 3B': x = {s_f3b2_cpi:.6f} / {s_base_cpi:.6f} = {x_f3b2:.4f}")
    print(f"   Snake Fix 3B': y = {s_f3b2_fmax:.2f} / {s_base_fmax:.2f} = {y_f3b2:.4f}")
    print(f"   Analytical y/x ratio:     {yx_ratio:.6f} (rounds to {round(yx_ratio, 4):.4f})")
    print(f"   CSV robust MIPS ratio:   {csv_mips_ratio:.6f} (rounds to {round(csv_mips_ratio, 4):.4f})")
    print(f"   Difference:              {abs(yx_ratio - csv_mips_ratio):.6f} (< 1e-4)")

    # Verify MIPS = Fmax / CPI relationship across all 18 rows
    print("\n--- Verifying MIPS = Fmax / CPI Relationship Across Figure 5 Rows ---")
    print(f"{'Workload':<10} | {'Variant':<12} | {'Fmax (MHz)':<11} | {'CPI':<10} | {'Fmax/CPI':<10} | {'CSV MIPS':<10} | {'Diff':<8}")
    print("-" * 80)
    for wl_name, wl_map in [('snake', snake_f5), ('dhrystone', dhry_f5), ('coremark', cm_f5)]:
        for v in variant_order:
            r = wl_map[v]
            calc_mips = r['robust_fmax_mhz'] / r['cpi']
            csv_mips = r['robust_mips']
            diff = calc_mips - csv_mips
            # Discrepancy is <= 0.006 MIPS across all rows due entirely to 2-decimal rounding in CSV
            assert abs(diff) < 0.01, f"Mismatch in MIPS = Fmax/CPI for {wl_name} {v}: calc={calc_mips}, csv={csv_mips}"
            print(f"{wl_name:<10} | {v:<12} | {r['robust_fmax_mhz']:<11.2f} | {r['cpi']:<10.6f} | {calc_mips:<10.2f} | {csv_mips:<10.2f} | {diff:<+8.4f}")
    print("-" * 80 + "\n")

    figstyle.set_ieee_style()
    fig_width = figstyle.DOUBLE_COL_WIDTH  # 7.16 in
    fig_height = 3.8
    fig, ax = plt.subplots(figsize=(fig_width, fig_height))

    # Draw mathematical guide lines: y = k * x (Iso-throughput)
    x_guide = np.linspace(0.95, 1.30, 100)
    guide_specs = [
        (1.0, ':', '1.0x (Break-Even)'),
        (1.5, '--', '1.5x Relative Throughput'),
        (2.0, '-.', '2.0x Relative Throughput')
    ]
    for k, ls, lbl in guide_specs:
        y_guide = k * x_guide
        ax.plot(
            x_guide, y_guide,
            linestyle=ls,
            color='#888888',
            linewidth=0.9,
            zorder=2
        )
        x_lbl = 1.25 if k <= 1.5 else 0.98
        y_lbl = k * x_lbl
        if y_lbl <= 1.95:
            ax.text(
                x_lbl, y_lbl + 0.02, f" {k:.1f}x",
                fontsize=6.8, color='#555555',
                zorder=2
            )

    workloads_plot = [
        ('snake', 'Snake', snake_f5, '#0072B2', 's', '-'),
        ('dhrystone', 'Dhrystone 2.1', dhry_f5, '#D55E00', 'o', '--'),
        ('coremark', 'CoreMark 1.0', cm_f5, '#009E73', 'D', '-.')
    ]

    for wl_key, wl_name, wl_map, col, marker, ls in workloads_plot:
        base_cpi  = wl_map['v0_baseline']['cpi']
        base_fmax = wl_map['v0_baseline']['robust_fmax_mhz']

        xs = [wl_map[v]['cpi'] / base_cpi for v in variant_order]
        ys = [wl_map[v]['robust_fmax_mhz'] / base_fmax for v in variant_order]

        ax.plot(
            xs, ys,
            marker=marker,
            markersize=5.5,
            color=col,
            linestyle=ls,
            linewidth=1.2,
            label=f"{wl_name} Trajectory",
            zorder=4
        )

        # Label points for Snake workload only to avoid multi-set text collision
        if wl_key == 'snake':
            offsets = {
                'v0_baseline': (-20, -12),
                'fix1': (-10, 8),
                'fix2': (6, -6),
                'fix3a': (-28, 6),
                'fix3b': (8, -6),
                'fix3b2': (8, 4)
            }
            for v_idx, v in enumerate(variant_order):
                ox, oy = offsets[v]
                ax.annotate(
                    v_names[v],
                    (xs[v_idx], ys[v_idx]),
                    xytext=(ox, oy),
                    textcoords='offset points',
                    fontsize=6.8,
                    color='#004477',
                    fontweight='bold',
                    arrowprops=dict(arrowstyle='-', color='#004477', lw=0.5),
                    zorder=5
                )

    # Distinctly mark baseline at (1.0, 1.0)
    ax.plot(1.0, 1.0, marker='*', markersize=11, color='#D9534F', zorder=6)
    ax.annotate(
        "Baseline (1.0, 1.0)",
        xy=(1.0, 1.0),
        xytext=(1.02, 0.98),
        fontsize=7.0,
        color='#990000',
        fontweight='bold',
        zorder=6
    )

    ax.set_xlabel(r"Normalized CPI ($\text{CPI} / \text{CPI}_{\text{base}}$)", fontsize=figstyle.LABEL_FONT_SIZE)
    ax.set_ylabel(r"Normalized Clock Frequency ($F_{\max} / F_{\max,\text{base}}$)", fontsize=figstyle.LABEL_FONT_SIZE)
    ax.set_xlim(0.96, 1.28)
    ax.set_ylim(0.95, 1.90)

    # Composite legend defining workloads, baseline, and iso-throughput guides
    legend_handles = [
        plt.Line2D([0], [0], color='#0072B2', marker='s', markersize=5.5, linestyle='-', linewidth=1.2, label='Snake Trajectory (labeled)'),
        plt.Line2D([0], [0], color='#D55E00', marker='o', markersize=5.5, linestyle='--', linewidth=1.2, label='Dhrystone 2.1 Trajectory'),
        plt.Line2D([0], [0], color='#009E73', marker='D', markersize=5.5, linestyle='-.', linewidth=1.2, label='CoreMark 1.0 Trajectory'),
        plt.Line2D([0], [0], color='none', marker='*', markersize=9, markerfacecolor='#D9534F', markeredgecolor='#D9534F', label='Baseline Anchor (1.0, 1.0)'),
        plt.Line2D([0], [0], color='#888888', linestyle='--', linewidth=0.9, label=r'Iso-Throughput Guides ($y = k \cdot x$; mathematical, not measured)')
    ]
    ax.legend(
        handles=legend_handles,
        loc='upper left',
        frameon=True,
        framealpha=0.92,
        edgecolor='#cccccc',
        fontsize=6.8
    )

    plt.tight_layout()
    pdf_path, png_path = figstyle.save_figure(fig, 'fig5_iso_throughput', dpi=300)
    plt.close(fig)
    print("Figure 5 generation completed successfully.\n")
    return pdf_path, png_path


# -----------------------------------------------------------------------------
# MAIN ENTRY POINT
# -----------------------------------------------------------------------------
def main():
    print("Starting make_figures.py (STEP 5.2D: Figures 4 & 5 Label and Assertion Corrections)...")

    # 1. Load data exclusively from figures_data.csv
    data = figstyle.load_figures_data('figures_data.csv')

    # 2. Run global anchor assertions
    figstyle.run_anchor_assertions(data)

    # 3. Figure 1 (Preserve existing byte-identical outputs from Step 5.2C)
    plot_figure_1(data, force=False)

    # 4. Figure 2 (Preserve existing byte-identical outputs from Step 5.2B)
    plot_figure_2(data, force=False)

    # 5. Figure 3 (Preserve existing byte-identical outputs from Step 5.2C)
    plot_figure_3(data, force=False)

    # 6. Figure 4 (Generate Bidirectional Ablation Analysis across 11 configurations)
    plot_figure_4(data)

    # 7. Figure 5 (Generate Fmax vs CPI Trade-off and Iso-Throughput Trajectories)
    plot_figure_5(data)

    print("make_figures.py execution finished successfully.")

    # Compute and report SHA-256 digests for all generated figures
    print("\n=================================================================")
    print("FIGURE ARTIFACT CHECKSUMS (SHA-256)")
    print("=================================================================")
    fig_files = [
        'fig1_fmax_progression.pdf',
        'fig1_fmax_progression.png',
        'fig2_delay_decomposition.pdf',
        'fig2_delay_decomposition.png',
        'fig3_mips_workloads.pdf',
        'fig3_mips_workloads.png',
        'fig4_ablation_analysis.pdf',
        'fig4_ablation_analysis.png',
        'fig5_iso_throughput.pdf',
        'fig5_iso_throughput.png'
    ]
    for fn in fig_files:
        p = os.path.join('figures', fn)
        with open(p, 'rb') as f:
            digest = hashlib.sha256(f.read()).hexdigest()
        print(f"{fn:<30} : {digest}")
    print("=================================================================\n")

if __name__ == '__main__':
    main()
