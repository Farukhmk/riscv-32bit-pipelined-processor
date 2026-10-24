#!/bin/bash
set -e

SCRIPT_DIR=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
REPO_DIR=$(cd "$SCRIPT_DIR/.." && pwd)
SWEEP_WORK="$SCRIPT_DIR/sweep_work"
SCRATCH_DIR="$SCRIPT_DIR/scratch/workloads"
CSV_OUT="$SCRIPT_DIR/workload_results.csv"

mkdir -p "$SCRATCH_DIR"

echo "workload,variant,retired,cycles,cpi,lu_stalls,br_jalr_events,br_jalr_lost,jal_events,jal_lost,total_lost,startup_term,reconciled_cycles,gap,output_crc32,exit_code" > "$CSV_OUT"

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

# ==============================================================================
# 1. DHRYSTONE
# ==============================================================================
echo "=========================================================="
echo "RUNNING DHRYSTONE ACROSS ALL 6 VARIANTS"
echo "=========================================================="

cd "$REPO_DIR/sw"
make clean && make SRC=dhrystone.c
mkdir -p "$SCRATCH_DIR/hex_dhrystone"
cp "$REPO_DIR/sw/build/"*.hex "$SCRATCH_DIR/hex_dhrystone/"

for v in "${VARIANTS[@]}"; do
    echo "--- Running Dhrystone on $v ---"
    vdir="$SWEEP_WORK/$v/rtl"
    vflags=$(get_flags "$v")
    outdir="$SCRATCH_DIR/dhrystone_$v"
    mkdir -p "$outdir"
    cd "$outdir"
    cp "$SCRATCH_DIR/hex_dhrystone/"*.hex .

    verilator --binary --timing -Wno-fatal -Mdir obj_dir --top-module tb_workload_profile \
        $vflags \
        -GWORKLOAD_NAME=\"dhrystone\" -GVARIANT_NAME=\"$v\" \
        -I"$vdir" "$vdir"/*.sv "$SCRIPT_DIR/tb_workload_profile.sv" > verilator.log 2>&1

    ./obj_dir/Vtb_workload_profile > run.log 2>&1

    # Extract CSV row
    csv_row=$(grep "CSV_ROW:" run.log | head -n 1 | sed 's/CSV_ROW://')
    # Extract total_lost, reconciled_cycles, exit_code
    tot_lost=$(grep "Total Control Lost Cycles:" run.log | awk '{print $NF}')
    rec_cyc=$(grep "Reconciled Cycles" run.log | awk '{print $NF}')
    exit_c=$(grep "Exit Code" run.log | awk '{print $NF}')
    
    # csv_row format: workload,variant,retired,cycles,cpi,lu_stalls,br_jalr_events,br_jalr_lost,jal_events,jal_lost,startup_term,gap,checksum
    IFS=',' read -r w var ret cyc cpi lu bje bjl je jl st gap crc <<< "$csv_row"
    echo "$w,$var,$ret,$cyc,$cpi,$lu,$bje,$bjl,$je,$jl,$tot_lost,$st,$rec_cyc,$gap,$crc,$exit_c" >> "$CSV_OUT"

    grep -A 17 "WORKLOAD PROFILING REPORT" run.log
done

# ==============================================================================
# 2. SNAKE
# ==============================================================================
echo "=========================================================="
echo "RUNNING SNAKE ACROSS ALL 6 VARIANTS"
echo "=========================================================="

cd "$REPO_DIR/sw"
make clean && make SRC=snake.c
mkdir -p "$SCRATCH_DIR/hex_snake"
cp "$REPO_DIR/sw/build/"*.hex "$SCRATCH_DIR/hex_snake/"

for v in "${VARIANTS[@]}"; do
    echo "--- Running Snake on $v ---"
    vdir="$SWEEP_WORK/$v/rtl"
    vflags=$(get_flags "$v")
    outdir="$SCRATCH_DIR/snake_$v"
    mkdir -p "$outdir"
    cd "$outdir"
    cp "$SCRATCH_DIR/hex_snake/"*.hex .

    verilator --binary --timing -Wno-fatal -Mdir obj_dir --top-module tb_workload_profile \
        $vflags \
        -GWORKLOAD_NAME=\"snake\" -GVARIANT_NAME=\"$v\" \
        -I"$vdir" "$vdir"/*.sv "$SCRIPT_DIR/tb_workload_profile.sv" > verilator.log 2>&1

    ./obj_dir/Vtb_workload_profile > run.log 2>&1

    csv_row=$(grep "CSV_ROW:" run.log | head -n 1 | sed 's/CSV_ROW://')
    tot_lost=$(grep "Total Control Lost Cycles:" run.log | awk '{print $NF}')
    rec_cyc=$(grep "Reconciled Cycles" run.log | awk '{print $NF}')
    exit_c=$(grep "Exit Code" run.log | awk '{print $NF}')

    IFS=',' read -r w var ret cyc cpi lu bje bjl je jl st gap crc <<< "$csv_row"
    echo "$w,$var,$ret,$cyc,$cpi,$lu,$bje,$bjl,$je,$jl,$tot_lost,$st,$rec_cyc,$gap,$crc,$exit_c" >> "$CSV_OUT"

    grep -A 17 "WORKLOAD PROFILING REPORT" run.log
done

echo "=========================================================="
echo "ALL WORKLOADS COMPLETED!"
echo "Results stored in $CSV_OUT"
echo "=========================================================="
cat "$CSV_OUT"
