#!/bin/bash
set -e

SCRIPT_DIR=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
REPO_DIR=$(cd "$SCRIPT_DIR/.." && pwd)
SWEEP_WORK="$SCRIPT_DIR/sweep_work"
SCRATCH_DIR="$SCRIPT_DIR/scratch/workloads"
CSV_OUT="$SCRIPT_DIR/workload_results.csv"

mkdir -p "$SCRATCH_DIR/hex_coremark"
cp "$REPO_DIR/sw/build/coremark_program.hex" "$SCRATCH_DIR/hex_coremark/program.hex"
cp "$REPO_DIR/sw/build/coremark_data_b0.hex" "$SCRATCH_DIR/hex_coremark/data_b0.hex"
cp "$REPO_DIR/sw/build/coremark_data_b1.hex" "$SCRATCH_DIR/hex_coremark/data_b1.hex"
cp "$REPO_DIR/sw/build/coremark_data_b2.hex" "$SCRATCH_DIR/hex_coremark/data_b2.hex"
cp "$REPO_DIR/sw/build/coremark_data_b3.hex" "$SCRATCH_DIR/hex_coremark/data_b3.hex"

VARIANTS=("v0_baseline" "fix1" "fix2" "fix3a" "fix3b" "fix3b2")

get_flags() {
    local v=$1
    if [[ "$v" == "fix3b" || "$v" == "fix3b2" ]]; then
        echo "-DFIX3B"
    elif [[ "$v" == "fix1" || "$v" == "fix2" || "$v" == "fix3a" ]]; then
        echo "-DFIX2"
    else
        echo ""
    fi
}

echo "=========================================================="
echo "RUNNING COREMARK ACROSS ALL 6 VARIANTS"
echo "=========================================================="

for v in "${VARIANTS[@]}"; do
    echo "--- Running CoreMark on $v ---"
    vdir="$SWEEP_WORK/$v/rtl"
    vflags=$(get_flags "$v")
    outdir="$SCRATCH_DIR/coremark_$v"
    mkdir -p "$outdir"
    cd "$outdir"
    cp "$SCRATCH_DIR/hex_coremark/"*.hex .

    verilator --binary --timing -Wno-fatal -Mdir obj_dir --top-module tb_workload_profile \
        $vflags \
        -GWORKLOAD_NAME=\"coremark\" -GVARIANT_NAME=\"$v\" \
        -I"$vdir" "$vdir"/*.sv "$SCRIPT_DIR/tb_workload_profile.sv" > verilator.log 2>&1

    ./obj_dir/Vtb_workload_profile > run.log 2>&1

    # Extract CSV row
    csv_row=$(grep "CSV_ROW:" run.log | head -n 1 | sed 's/CSV_ROW://')
    tot_lost=$(grep "Total Control Lost Cycles:" run.log | awk '{print $NF}')
    rec_cyc=$(grep "Reconciled Cycles" run.log | awk '{print $NF}')
    exit_c=$(grep "Exit Code" run.log | awk '{print $NF}')

    IFS=',' read -r r_w r_v r_ret r_cyc r_cpi r_lu r_be r_bl r_je r_jl r_st r_gap r_crc <<< "$csv_row"

    echo "$r_w,$r_v,$r_ret,$r_cyc,$r_cpi,$r_lu,$r_be,$r_bl,$r_je,$r_jl,$tot_lost,$r_st,$rec_cyc,$r_gap,$r_crc,$exit_c" >> "$CSV_OUT"

    cat run.log | grep -A 20 "WORKLOAD PROFILING REPORT:"
done

echo "=========================================================="
echo "COREMARK SWEEP COMPLETE!"
echo "=========================================================="
