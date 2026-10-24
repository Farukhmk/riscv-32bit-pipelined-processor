#!/bin/bash
set -e

SCRIPT_DIR=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
REPO_DIR=$(cd "$SCRIPT_DIR/.." && pwd)
SCRATCH_DIR="$SCRIPT_DIR/scratch"
RUN_DIR="$SCRATCH_DIR/run_profile_snake_v2"

mkdir -p "$RUN_DIR"
cd "$RUN_DIR"

echo "1. Preparing snake hex files ..."
cp "$SCRATCH_DIR/build_snake/"*.hex .

echo "2. Compiling tb_profile_snake_v2 with Verilator ..."
verilator --binary --timing -Wno-fatal -Mdir obj_dir --top-module tb_profile_snake_v2 \
    -I"$REPO_DIR" "$REPO_DIR"/*.sv "$SCRIPT_DIR/tb_profile_snake_v2.sv"

echo "3. Running tb_profile_snake_v2 simulation ..."
./obj_dir/Vtb_profile_snake_v2 > profile_output_v2.log 2>&1
cat profile_output_v2.log | grep -A 60 "RECONCILED BRANCH & JUMP PROFILE"
