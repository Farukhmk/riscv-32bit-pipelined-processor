#!/bin/bash
set -e

SCRIPT_DIR=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
REPO_DIR=$(cd "$SCRIPT_DIR/.." && pwd)
TEST_DIR="$REPO_DIR/analysis/scratch/test_coremark"

mkdir -p "$TEST_DIR"
cd "$TEST_DIR"

cp "$REPO_DIR/sw/build/coremark_program.hex" program.hex
cp "$REPO_DIR/sw/build/coremark_data_b0.hex" data_b0.hex
cp "$REPO_DIR/sw/build/coremark_data_b1.hex" data_b1.hex
cp "$REPO_DIR/sw/build/coremark_data_b2.hex" data_b2.hex
cp "$REPO_DIR/sw/build/coremark_data_b3.hex" data_b3.hex

vdir="$REPO_DIR/analysis/sweep_work/fix3b2/rtl"

verilator --binary --timing -Wno-fatal -Mdir obj_dir --top-module tb_workload_profile \
    -DFIX3B \
    -GWORKLOAD_NAME=\"coremark\" -GVARIANT_NAME=\"fix3b2\" \
    -I"$vdir" "$vdir"/*.sv "$REPO_DIR/analysis/tb_workload_profile.sv" > verilator.log 2>&1

./obj_dir/Vtb_workload_profile
