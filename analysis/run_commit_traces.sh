#!/bin/bash
set -e

SCRIPT_DIR=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
REPO_DIR=$(cd "$SCRIPT_DIR/.." && pwd)
SCRATCH_DIR="$SCRIPT_DIR/scratch"

echo "=== Running Commit-Trace Verification ==="

# Build tests.c
echo "1. Building tests.c ..."
mkdir -p "$SCRATCH_DIR/build_tests"
cd "$REPO_DIR/sw"
make clean && make SRC=tests.c
cp "$REPO_DIR/sw/build/"*.hex "$SCRATCH_DIR/build_tests/"

# Run tests.c on baseline
echo "2. Running commit trace on baseline (tests.c) ..."
mkdir -p "$SCRATCH_DIR/run_tests_baseline"
cd "$SCRATCH_DIR/run_tests_baseline"
cp "$SCRATCH_DIR/build_tests/"*.hex .
verilator --binary --timing -Wno-fatal -Mdir obj_dir --top-module tb_commit_trace \
    -GTRACE_FILE=\"tests_baseline.trace\" \
    -I"$SCRATCH_DIR/baseline" "$SCRATCH_DIR/baseline"/*.sv "$SCRIPT_DIR/tb_commit_trace.sv"
./obj_dir/Vtb_commit_trace

# Run tests.c on fix2
echo "3. Running commit trace on fix2 (tests.c) ..."
mkdir -p "$SCRATCH_DIR/run_tests_fix2"
cd "$SCRATCH_DIR/run_tests_fix2"
cp "$SCRATCH_DIR/build_tests/"*.hex .
verilator --binary --timing -Wno-fatal -Mdir obj_dir --top-module tb_commit_trace \
    -DFIX2 -GTRACE_FILE=\"tests_fix2.trace\" \
    -I"$REPO_DIR" "$REPO_DIR"/*.sv "$SCRIPT_DIR/tb_commit_trace.sv"
./obj_dir/Vtb_commit_trace

echo "4. Comparing tests.c commit traces ..."
diff -u "$SCRATCH_DIR/run_tests_baseline/tests_baseline.trace" "$SCRATCH_DIR/run_tests_fix2/tests_fix2.trace" > "$SCRATCH_DIR/diff_tests.patch" || true
if [ -s "$SCRATCH_DIR/diff_tests.patch" ]; then
    echo "DIVERGENCE FOUND in tests.c:"
    head -n 30 "$SCRATCH_DIR/diff_tests.patch"
else
    echo "SUCCESS: tests.c commit traces are 100% IDENTICAL!"
fi

# Build snake.c
echo "5. Building snake.c ..."
mkdir -p "$SCRATCH_DIR/build_snake"
cd "$REPO_DIR/sw"
make clean && make SRC=snake.c
cp "$REPO_DIR/sw/build/"*.hex "$SCRATCH_DIR/build_snake/"

# Run snake.c on baseline
echo "6. Running commit trace on baseline (snake.c) ..."
mkdir -p "$SCRATCH_DIR/run_snake_baseline"
cd "$SCRATCH_DIR/run_snake_baseline"
cp "$SCRATCH_DIR/build_snake/"*.hex .
verilator --binary --timing -Wno-fatal -Mdir obj_dir --top-module tb_commit_trace \
    -GTRACE_FILE=\"snake_baseline.trace\" \
    -I"$SCRATCH_DIR/baseline" "$SCRATCH_DIR/baseline"/*.sv "$SCRIPT_DIR/tb_commit_trace.sv"
./obj_dir/Vtb_commit_trace

# Run snake.c on fix2
echo "7. Running commit trace on fix2 (snake.c) ..."
mkdir -p "$SCRATCH_DIR/run_snake_fix2"
cd "$SCRATCH_DIR/run_snake_fix2"
cp "$SCRATCH_DIR/build_snake/"*.hex .
verilator --binary --timing -Wno-fatal -Mdir obj_dir --top-module tb_commit_trace \
    -DFIX2 -GTRACE_FILE=\"snake_fix2.trace\" \
    -I"$REPO_DIR" "$REPO_DIR"/*.sv "$SCRIPT_DIR/tb_commit_trace.sv"
./obj_dir/Vtb_commit_trace

echo "8. Comparing snake.c commit traces ..."
diff -u "$SCRATCH_DIR/run_snake_baseline/snake_baseline.trace" "$SCRATCH_DIR/run_snake_fix2/snake_fix2.trace" > "$SCRATCH_DIR/diff_snake.patch" || true
if [ -s "$SCRATCH_DIR/diff_snake.patch" ]; then
    echo "DIVERGENCE FOUND in snake.c:"
    head -n 30 "$SCRATCH_DIR/diff_snake.patch"
else
    echo "SUCCESS: snake.c commit traces are 100% IDENTICAL!"
fi
