#!/bin/bash
set -e

SCRIPT_DIR=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
REPO_DIR=$(cd "$SCRIPT_DIR/.." && pwd)
SCRATCH_DIR="$SCRIPT_DIR/scratch/profile_fix3b"

mkdir -p "$SCRATCH_DIR"
cd "$SCRATCH_DIR"

echo "1. Copying program hex and data hex for snake.c ..."
cp "$SCRIPT_DIR/scratch/build_snake/"*.hex .

echo "2. Compiling tb_profile_snake_fix3b.sv with Verilator ..."
verilator --binary --timing -Wno-fatal -Mdir obj_dir --top-module tb_profile_snake_fix3b \
    -I"$REPO_DIR" "$REPO_DIR"/*.sv "$SCRIPT_DIR/tb_profile_snake_fix3b.sv"

echo "3. Running profile simulation ..."
./obj_dir/Vtb_profile_snake_fix3b > profile_output.log 2>&1

cat profile_output.log
