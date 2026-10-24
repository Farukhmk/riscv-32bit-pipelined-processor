#!/bin/bash
set -e

SCRIPT_DIR=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
REPO_DIR=$(cd "$SCRIPT_DIR/.." && pwd)
RUN_DIR="$SCRIPT_DIR/scratch/run_profile_snake"

mkdir -p "$RUN_DIR"
cd "$RUN_DIR"

echo "Copying hex files from sw/build ..."
cp "$REPO_DIR/sw/build/"*.hex "$RUN_DIR/"
cp "$SCRIPT_DIR/tb_profile_snake.sv" "$RUN_DIR/"

echo "Compiling tb_profile_snake with Verilator ..."
verilator --binary --timing -Wno-fatal -Mdir obj_dir --top-module tb_profile_snake \
  -I"$REPO_DIR" "$REPO_DIR"/*.sv tb_profile_snake.sv

echo "Running profiling simulation ..."
./obj_dir/Vtb_profile_snake > profile_output.log 2>&1

echo "Simulation completed. Output preview:"
grep -A 100 "FIX 2 PROFILING DATA COLLECTION COMPLETE" profile_output.log
