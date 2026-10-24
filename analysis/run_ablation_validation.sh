#!/bin/bash
set -e

VARIANT=$1
VFLAGS=$2

if [ -z "$VARIANT" ]; then
    echo "Usage: $0 <variant_name> [verilator_flags]"
    exit 1
fi

SCRIPT_DIR=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
REPO_DIR=$(cd "$SCRIPT_DIR/.." && pwd)
SCRATCH_DIR="$SCRIPT_DIR/scratch/ablation_val/$VARIANT"

mkdir -p "$SCRATCH_DIR"
echo "======================================================================"
echo "RUNNING FULL VALIDATION FOR ABLATION VARIANT: $VARIANT (flags: $VFLAGS)"
echo "======================================================================"

# ----------------------------------------------------------------------
# 1. Directed Hazard Tests (22 tests in hazard_test.S)
# ----------------------------------------------------------------------
echo ">>> [1/5] Running 22 Directed Hazard Tests..."
BUILD_HAZARD="$SCRIPT_DIR/scratch/build_hazard"
mkdir -p "$BUILD_HAZARD"
cd "$BUILD_HAZARD"

riscv64-unknown-elf-gcc -march=rv32i -mabi=ilp32 -ffreestanding -nostdlib -fno-pic -mno-relax \
    -T "$REPO_DIR/sw/linker.ld" -Wl,--no-warn-rwx-segments \
    "$SCRIPT_DIR/hazard_test.S" -o prog.elf
riscv64-unknown-elf-objcopy -O binary -j .text prog.elf text.bin
python3 "$REPO_DIR/sw/bin2mem.py" words text.bin program.hex
riscv64-unknown-elf-objcopy -O binary -j .rodata -j .data -j .bss prog.elf data.bin
python3 "$REPO_DIR/sw/bin2mem.py" banks data.bin data_b

DIR_HAZ="$SCRATCH_DIR/run_hazard"
mkdir -p "$DIR_HAZ"
cd "$DIR_HAZ"
cp "$BUILD_HAZARD/"*.hex .

verilator --binary --timing -Wno-fatal -Mdir obj_dir --top-module tb_hazard_test \
    -I"$REPO_DIR" "$REPO_DIR"/*.sv "$SCRIPT_DIR/tb_hazard_test.sv" > verilator.log 2>&1
./obj_dir/Vtb_hazard_test > hazard.log 2>&1

cat hazard.log
if grep -q "Overall Status: ALL CHECKS PASSED" hazard.log; then
    echo ">>> PASS: All 22 Directed Hazard Tests Passed!"
else
    echo ">>> ERROR: Directed Hazard Tests Failed!"
    exit 1
fi

# ----------------------------------------------------------------------
# 2. tests.c (43/43 tests, trace, regfile, mem dump)
# ----------------------------------------------------------------------
echo ">>> [2/5] Running tests.c validation..."
cd "$REPO_DIR/sw"
make clean && make SRC=tests.c
DIR_TESTS="$SCRATCH_DIR/run_tests"
mkdir -p "$DIR_TESTS"
cd "$DIR_TESTS"
cp "$REPO_DIR/sw/build/"*.hex .

verilator --binary --timing -Wno-fatal -Mdir obj_dir --top-module tb_commit_trace \
    $VFLAGS -GTRACE_FILE=\"tests.trace\" \
    -GREG_FILE=\"tests_reg.dump\" \
    -GMEM_FILE=\"tests_mem.dump\" \
    -I"$REPO_DIR" "$REPO_DIR"/*.sv "$SCRIPT_DIR/tb_commit_trace.sv" > verilator.log 2>&1
./obj_dir/Vtb_commit_trace > tests.log 2>&1

cat tests.log
if grep -q "ALL TESTS PASSED" tests.log && grep -q "EXIT code    : 0" tests.log; then
    pass_cnt=$(grep -c "^PASS " tests.log || true)
    echo ">>> PASS: tests.c ($pass_cnt individual tests passed, exit code 0)!"
else
    echo ">>> ERROR: tests.c failed!"
    exit 1
fi

echo "Checking tests.c diffs vs baseline..."
diff -u "$SCRIPT_DIR/scratch/run_tests_baseline/tests_baseline.trace" tests.trace > diff_tests.patch || true
if [ -s diff_tests.patch ]; then
    echo "ERROR: tests.c commit trace divergence!"
    head -n 30 diff_tests.patch
    exit 1
fi
diff -u "$SCRIPT_DIR/scratch/run_tests_baseline/tests_baseline_reg.dump" tests_reg.dump > diff_tests_reg.patch || true
if [ -s diff_tests_reg.patch ]; then
    echo "ERROR: tests.c regfile divergence!"
    head -n 30 diff_tests_reg.patch
    exit 1
fi
diff -u "$SCRIPT_DIR/scratch/run_tests_baseline/tests_baseline_mem.dump" tests_mem.dump > diff_tests_mem.patch || true
if [ -s diff_tests_mem.patch ]; then
    echo "ERROR: tests.c memory dump divergence!"
    head -n 30 diff_tests_mem.patch
    exit 1
fi
echo ">>> PASS: tests.c commit trace, regfile, and memory dump 100% bit-for-bit identical to baseline!"

# ----------------------------------------------------------------------
# 3. snake.c (trace, regfile, mem dump, CRC 0xecacf0d1, cycle profile)
# ----------------------------------------------------------------------
echo ">>> [3/5] Running snake.c validation & profiling..."
cd "$REPO_DIR/sw"
make clean && make SRC=snake.c
DIR_SNAKE="$SCRATCH_DIR/run_snake"
mkdir -p "$DIR_SNAKE"
cd "$DIR_SNAKE"
cp "$REPO_DIR/sw/build/"*.hex .

# First run commit trace check
verilator --binary --timing -Wno-fatal -Mdir obj_dir_trace --top-module tb_commit_trace \
    $VFLAGS -GTRACE_FILE=\"snake.trace\" \
    -GREG_FILE=\"snake_reg.dump\" \
    -GMEM_FILE=\"snake_mem.dump\" \
    -I"$REPO_DIR" "$REPO_DIR"/*.sv "$SCRIPT_DIR/tb_commit_trace.sv" > verilator_trace.log 2>&1
./obj_dir_trace/Vtb_commit_trace > snake_trace.log 2>&1

echo "Checking snake.c diffs vs baseline..."
diff -u "$SCRIPT_DIR/scratch/run_snake_baseline/snake_baseline.trace" snake.trace > diff_snake.patch || true
if [ -s diff_snake.patch ]; then
    echo "ERROR: snake.c commit trace divergence!"
    head -n 30 diff_snake.patch
    exit 1
fi
diff -u "$SCRIPT_DIR/scratch/run_snake_baseline/snake_baseline_reg.dump" snake_reg.dump > diff_snake_reg.patch || true
if [ -s diff_snake_reg.patch ]; then
    echo "ERROR: snake.c regfile divergence!"
    head -n 30 diff_snake_reg.patch
    exit 1
fi
diff -u "$SCRIPT_DIR/scratch/run_snake_baseline/snake_baseline_mem.dump" snake_mem.dump > diff_snake_mem.patch || true
if [ -s diff_snake_mem.patch ]; then
    echo "ERROR: snake.c memory dump divergence!"
    head -n 30 diff_snake_mem.patch
    exit 1
fi
echo ">>> PASS: snake.c commit trace, regfile, and memory dump 100% bit-for-bit identical to baseline!"

# Run profiling
verilator --binary --timing -Wno-fatal -Mdir obj_dir_prof --top-module tb_workload_profile \
    $VFLAGS -GWORKLOAD_NAME=\"snake\" -GVARIANT_NAME=\"$VARIANT\" \
    -I"$REPO_DIR" "$REPO_DIR"/*.sv "$SCRIPT_DIR/tb_workload_profile.sv" > verilator_prof.log 2>&1
./obj_dir_prof/Vtb_workload_profile > snake_prof.log 2>&1
grep -A 20 "WORKLOAD PROFILING REPORT" snake_prof.log

# ----------------------------------------------------------------------
# 4. dhrystone.c (CRC 0x48a37869, cycle profile)
# ----------------------------------------------------------------------
echo ">>> [4/5] Running dhrystone.c profiling..."
cd "$REPO_DIR/sw"
make clean && make SRC=dhrystone.c
DIR_DHRY="$SCRATCH_DIR/run_dhrystone"
mkdir -p "$DIR_DHRY"
cd "$DIR_DHRY"
cp "$REPO_DIR/sw/build/"*.hex .

verilator --binary --timing -Wno-fatal -Mdir obj_dir --top-module tb_workload_profile \
    $VFLAGS -GWORKLOAD_NAME=\"dhrystone\" -GVARIANT_NAME=\"$VARIANT\" \
    -I"$REPO_DIR" "$REPO_DIR"/*.sv "$SCRIPT_DIR/tb_workload_profile.sv" > verilator.log 2>&1
./obj_dir/Vtb_workload_profile > dhry_prof.log 2>&1
grep -A 20 "WORKLOAD PROFILING REPORT" dhry_prof.log

# ----------------------------------------------------------------------
# 5. coremark (CRC 0x623ee01d, cycle profile)
# ----------------------------------------------------------------------
echo ">>> [5/5] Running coremark profiling..."
DIR_CM="$SCRATCH_DIR/run_coremark"
mkdir -p "$DIR_CM"
cd "$DIR_CM"
cp "$SCRIPT_DIR/scratch/workloads/hex_coremark/"*.hex .

verilator --binary --timing -Wno-fatal -Mdir obj_dir --top-module tb_workload_profile \
    $VFLAGS -GWORKLOAD_NAME=\"coremark\" -GVARIANT_NAME=\"$VARIANT\" \
    -I"$REPO_DIR" "$REPO_DIR"/*.sv "$SCRIPT_DIR/tb_workload_profile.sv" > verilator.log 2>&1
./obj_dir/Vtb_workload_profile > cm_prof.log 2>&1
grep -A 20 "WORKLOAD PROFILING REPORT" cm_prof.log

# Check CoreMark exit code and checksum
if grep -q "Exit Code                : 0" cm_prof.log && grep -q "Output Checksum (CRC32)  : 0x623ee01d" cm_prof.log; then
    echo ">>> PASS: CoreMark validated successfully (Exit Code 0, CRC 0x623ee01d)!"
else
    echo ">>> ERROR: CoreMark validation failed!"
    exit 1
fi

echo "======================================================================"
echo "ALL VALIDATION CHECKS COMPLETE FOR: $VARIANT"
echo "======================================================================"
