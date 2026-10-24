#!/bin/bash
set -e

SCRIPT_DIR=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
REPO_DIR=$(cd "$SCRIPT_DIR/.." && pwd)
SCRATCH_DIR="$SCRIPT_DIR/scratch"

echo "=== FIX 3B2 VALIDATION ==="

# 1. Tests.c
echo "--- 1. Building and running tests.c ---"
mkdir -p "$SCRATCH_DIR/build_tests"
cd "$REPO_DIR/sw"
make clean && make SRC=tests.c
cp "$REPO_DIR/sw/build/"*.hex "$SCRATCH_DIR/build_tests/"

mkdir -p "$SCRATCH_DIR/run_tests_fix3b2"
cd "$SCRATCH_DIR/run_tests_fix3b2"
cp "$SCRATCH_DIR/build_tests/"*.hex .

verilator --binary --timing -Wno-fatal -Mdir obj_dir --top-module tb_commit_trace \
    -DFIX3B -GTRACE_FILE=\"tests_fix3b2.trace\" \
    -GREG_FILE=\"tests_fix3b2_reg.dump\" \
    -GMEM_FILE=\"tests_fix3b2_mem.dump\" \
    -I"$REPO_DIR" "$REPO_DIR"/*.sv "$SCRIPT_DIR/tb_commit_trace.sv"

./obj_dir/Vtb_commit_trace > tests_fix3b2.log 2>&1
cat tests_fix3b2.log

echo "Checking tests.c diffs vs baseline..."
diff -u "$SCRATCH_DIR/run_tests_baseline/tests_baseline.trace" tests_fix3b2.trace > diff_tests.patch || true
if [ -s diff_tests.patch ]; then
    echo "ERROR: tests.c commit trace divergence!"
    head -n 30 diff_tests.patch
    exit 1
else
    echo "PASS: tests.c commit trace 100% identical!"
fi

diff -u "$SCRATCH_DIR/run_tests_baseline/tests_baseline_reg.dump" tests_fix3b2_reg.dump > diff_tests_reg.patch || true
if [ -s diff_tests_reg.patch ]; then
    echo "ERROR: tests.c regfile divergence!"
    head -n 30 diff_tests_reg.patch
    exit 1
else
    echo "PASS: tests.c regfile 100% identical!"
fi

diff -u "$SCRATCH_DIR/run_tests_baseline/tests_baseline_mem.dump" tests_fix3b2_mem.dump > diff_tests_mem.patch || true
if [ -s diff_tests_mem.patch ]; then
    echo "ERROR: tests.c memory dump divergence!"
    head -n 30 diff_tests_mem.patch
    exit 1
else
    echo "PASS: tests.c memory dump 100% identical!"
fi

# 2. Snake.c
echo "--- 2. Building and running snake.c ---"
mkdir -p "$SCRATCH_DIR/build_snake"
cd "$REPO_DIR/sw"
make clean && make SRC=snake.c
cp "$REPO_DIR/sw/build/"*.hex "$SCRATCH_DIR/build_snake/"

mkdir -p "$SCRATCH_DIR/run_snake_fix3b2"
cd "$SCRATCH_DIR/run_snake_fix3b2"
cp "$SCRATCH_DIR/build_snake/"*.hex .

verilator --binary --timing -Wno-fatal -Mdir obj_dir --top-module tb_commit_trace \
    -DFIX3B -GTRACE_FILE=\"snake_fix3b2.trace\" \
    -GREG_FILE=\"snake_fix3b2_reg.dump\" \
    -GMEM_FILE=\"snake_fix3b2_mem.dump\" \
    -I"$REPO_DIR" "$REPO_DIR"/*.sv "$SCRIPT_DIR/tb_commit_trace.sv"

./obj_dir/Vtb_commit_trace > snake_fix3b2.log 2>&1
grep -A 10 "COMMIT TRACE FINISHED" snake_fix3b2.log

echo "Checking snake.c diffs vs baseline..."
diff -u "$SCRATCH_DIR/run_snake_baseline/snake_baseline.trace" snake_fix3b2.trace > diff_snake.patch || true
if [ -s diff_snake.patch ]; then
    echo "ERROR: snake.c commit trace divergence!"
    head -n 30 diff_snake.patch
    exit 1
else
    echo "PASS: snake.c commit trace 100% identical!"
fi

diff -u "$SCRATCH_DIR/run_snake_baseline/snake_baseline_reg.dump" snake_fix3b2_reg.dump > diff_snake_reg.patch || true
if [ -s diff_snake_reg.patch ]; then
    echo "ERROR: snake.c regfile divergence!"
    head -n 30 diff_snake_reg.patch
    exit 1
else
    echo "PASS: snake.c regfile 100% identical!"
fi

diff -u "$SCRATCH_DIR/run_snake_baseline/snake_baseline_mem.dump" snake_fix3b2_mem.dump > diff_snake_mem.patch || true
if [ -s diff_snake_mem.patch ]; then
    echo "ERROR: snake.c memory dump divergence!"
    head -n 30 diff_snake_mem.patch
    exit 1
else
    echo "PASS: snake.c memory dump 100% identical!"
fi

echo "=== ALL SIMULATION VALIDATIONS PASSED ==="
