#!/bin/bash
set -e

SCRIPT_DIR=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
REPO_DIR=$(cd "$SCRIPT_DIR/.." && pwd)
SWEEP_WORK="$SCRIPT_DIR/sweep_work"
SCRATCH_DIR="$SCRIPT_DIR/scratch/sim_verify"

echo "=== Verifying Snake.c Cycles Across All 5 Variants ==="
mkdir -p "$SCRATCH_DIR"

# 1. Build snake.c
echo "Building snake.c ..."
cd "$REPO_DIR/sw"
make clean && make SRC=snake.c
mkdir -p "$SCRATCH_DIR/hex"
cp "$REPO_DIR/sw/build/"*.hex "$SCRATCH_DIR/hex/"

run_variant() {
    local vname=$1
    local vdir=$2
    local vflags=$3
    local outdir="$SCRATCH_DIR/$vname"

    echo "----------------------------------------"
    echo "Running simulation for $vname ..."
    mkdir -p "$outdir"
    cd "$outdir"
    cp "$SCRATCH_DIR/hex/"*.hex .

    verilator --binary --timing -Wno-fatal -Mdir obj_dir --top-module tb_commit_trace \
        $vflags -GTRACE_FILE=\"/dev/null\" -GREG_FILE=\"/dev/null\" -GMEM_FILE=\"/dev/null\" \
        -I"$vdir" "$vdir"/*.sv "$SCRIPT_DIR/tb_commit_trace.sv"
    
    ./obj_dir/Vtb_commit_trace | tee sim.log
}

run_variant "v0_baseline" "$SWEEP_WORK/v0_baseline/rtl" ""
run_variant "fix1"        "$SWEEP_WORK/fix1/rtl"        "-DFIX2"
run_variant "fix2"        "$SWEEP_WORK/fix2/rtl"        "-DFIX2"
run_variant "fix3a"       "$SWEEP_WORK/fix3a/rtl"       "-DFIX2"
run_variant "fix3b"       "$SWEEP_WORK/fix3b/rtl"       "-DFIX3B"

echo "========================================"
echo "SUMMARY OF VERIFIED SIMULATION RUNS:"
echo "========================================"
for v in v0_baseline fix1 fix2 fix3a fix3b; do
    echo -n "$v: "
    grep -E "Cycles|Instructions" "$SCRATCH_DIR/$v/sim.log" | tr '\n' '  '
    echo ""
done
