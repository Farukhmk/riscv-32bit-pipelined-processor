#!/bin/bash
set -e

SCRIPT_DIR=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
REPO_DIR=$(cd "$SCRIPT_DIR/.." && pwd)
SCRATCH_DIR="$SCRIPT_DIR/scratch"

echo "=== Running Commit-Trace Verification (Fix 3B vs Baseline) ==="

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
    -GREG_FILE=\"tests_baseline_reg.dump\" \
    -GMEM_FILE=\"tests_baseline_mem.dump\" \
    -I"$SCRATCH_DIR/baseline" "$SCRATCH_DIR/baseline"/*.sv "$SCRIPT_DIR/tb_commit_trace.sv"
./obj_dir/Vtb_commit_trace

# Run tests.c on fix3b
echo "3. Running commit trace on fix3b (tests.c) ..."
mkdir -p "$SCRATCH_DIR/run_tests_fix3b"
cd "$SCRATCH_DIR/run_tests_fix3b"
cp "$SCRATCH_DIR/build_tests/"*.hex .
verilator --binary --timing -Wno-fatal -Mdir obj_dir --top-module tb_commit_trace \
    -DFIX3B -GTRACE_FILE=\"tests_fix3b.trace\" \
    -GREG_FILE=\"tests_fix3b_reg.dump\" \
    -GMEM_FILE=\"tests_fix3b_mem.dump\" \
    -I"$REPO_DIR" "$REPO_DIR"/*.sv "$SCRIPT_DIR/tb_commit_trace.sv"
./obj_dir/Vtb_commit_trace

echo "4. Comparing tests.c commit traces, regfile, and memory ..."
diff -u "$SCRATCH_DIR/run_tests_baseline/tests_baseline.trace" "$SCRATCH_DIR/run_tests_fix3b/tests_fix3b.trace" > "$SCRATCH_DIR/diff_tests.patch" || true
if [ -s "$SCRATCH_DIR/diff_tests.patch" ]; then
    echo "DIVERGENCE FOUND in tests.c commit trace:"
    head -n 30 "$SCRATCH_DIR/diff_tests.patch"
    exit 1
else
    echo "SUCCESS: tests.c commit traces are 100% IDENTICAL!"
fi

diff -u "$SCRATCH_DIR/run_tests_baseline/tests_baseline_reg.dump" "$SCRATCH_DIR/run_tests_fix3b/tests_fix3b_reg.dump" > "$SCRATCH_DIR/diff_tests_reg.patch" || true
if [ -s "$SCRATCH_DIR/diff_tests_reg.patch" ]; then
    echo "DIVERGENCE FOUND in tests.c register file dump:"
    head -n 30 "$SCRATCH_DIR/diff_tests_reg.patch"
    exit 1
else
    echo "SUCCESS: tests.c final register file dumps are 100% IDENTICAL!"
fi

diff -u "$SCRATCH_DIR/run_tests_baseline/tests_baseline_mem.dump" "$SCRATCH_DIR/run_tests_fix3b/tests_fix3b_mem.dump" > "$SCRATCH_DIR/diff_tests_mem.patch" || true
if [ -s "$SCRATCH_DIR/diff_tests_mem.patch" ]; then
    echo "DIVERGENCE FOUND in tests.c memory dump:"
    head -n 30 "$SCRATCH_DIR/diff_tests_mem.patch"
    exit 1
else
    echo "SUCCESS: tests.c final memory dumps are 100% IDENTICAL!"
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
    -GREG_FILE=\"snake_baseline_reg.dump\" \
    -GMEM_FILE=\"snake_baseline_mem.dump\" \
    -I"$SCRATCH_DIR/baseline" "$SCRATCH_DIR/baseline"/*.sv "$SCRIPT_DIR/tb_commit_trace.sv"
./obj_dir/Vtb_commit_trace

# Run snake.c on fix3b
echo "7. Running commit trace on fix3b (snake.c) ..."
mkdir -p "$SCRATCH_DIR/run_snake_fix3b"
cd "$SCRATCH_DIR/run_snake_fix3b"
cp "$SCRATCH_DIR/build_snake/"*.hex .
verilator --binary --timing -Wno-fatal -Mdir obj_dir --top-module tb_commit_trace \
    -DFIX3B -GTRACE_FILE=\"snake_fix3b.trace\" \
    -GREG_FILE=\"snake_fix3b_reg.dump\" \
    -GMEM_FILE=\"snake_fix3b_mem.dump\" \
    -I"$REPO_DIR" "$REPO_DIR"/*.sv "$SCRIPT_DIR/tb_commit_trace.sv"
./obj_dir/Vtb_commit_trace

echo "8. Comparing snake.c commit traces, regfile, and memory ..."
diff -u "$SCRATCH_DIR/run_snake_baseline/snake_baseline.trace" "$SCRATCH_DIR/run_snake_fix3b/snake_fix3b.trace" > "$SCRATCH_DIR/diff_snake.patch" || true
if [ -s "$SCRATCH_DIR/diff_snake.patch" ]; then
    echo "DIVERGENCE FOUND in snake.c commit trace:"
    head -n 30 "$SCRATCH_DIR/diff_snake.patch"
    exit 1
else
    echo "SUCCESS: snake.c commit traces are 100% IDENTICAL!"
fi

diff -u "$SCRATCH_DIR/run_snake_baseline/snake_baseline_reg.dump" "$SCRATCH_DIR/run_snake_fix3b/snake_fix3b_reg.dump" > "$SCRATCH_DIR/diff_snake_reg.patch" || true
if [ -s "$SCRATCH_DIR/diff_snake_reg.patch" ]; then
    echo "DIVERGENCE FOUND in snake.c register file dump:"
    head -n 30 "$SCRATCH_DIR/diff_snake_reg.patch"
    exit 1
else
    echo "SUCCESS: snake.c final register file dumps are 100% IDENTICAL!"
fi

diff -u "$SCRATCH_DIR/run_snake_baseline/snake_baseline_mem.dump" "$SCRATCH_DIR/run_snake_fix3b/snake_fix3b_mem.dump" > "$SCRATCH_DIR/diff_snake_mem.patch" || true
if [ -s "$SCRATCH_DIR/diff_snake_mem.patch" ]; then
    echo "DIVERGENCE FOUND in snake.c memory dump:"
    head -n 30 "$SCRATCH_DIR/diff_snake_mem.patch"
    exit 1
else
    echo "SUCCESS: snake.c final memory dumps are 100% IDENTICAL!"
fi
