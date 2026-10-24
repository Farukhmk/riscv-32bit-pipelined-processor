#!/bin/bash
set -e

SCRIPT_DIR=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
REPO_DIR=$(cd "$SCRIPT_DIR/.." && pwd)
SCRATCH_DIR="$SCRIPT_DIR/scratch"
BUILD_DIR="$SCRATCH_DIR/build_hazard"

mkdir -p "$BUILD_DIR"
cd "$BUILD_DIR"

echo "1. Assembling hazard_test.S ..."
riscv64-unknown-elf-gcc -march=rv32i -mabi=ilp32 -ffreestanding -nostdlib -fno-pic -mno-relax \
    -T "$REPO_DIR/sw/linker.ld" -Wl,--no-warn-rwx-segments \
    "$SCRIPT_DIR/hazard_test.S" -o prog.elf

riscv64-unknown-elf-objcopy -O binary -j .text prog.elf text.bin
python3 "$REPO_DIR/sw/bin2mem.py" words text.bin program.hex

riscv64-unknown-elf-objcopy -O binary -j .rodata -j .data -j .bss prog.elf data.bin
python3 "$REPO_DIR/sw/bin2mem.py" banks data.bin data_b

echo "2. Running hazard test on baseline ..."
mkdir -p "$SCRATCH_DIR/run_hazard_baseline"
cd "$SCRATCH_DIR/run_hazard_baseline"
cp "$BUILD_DIR/"*.hex .
verilator --binary --timing -Wno-fatal -Mdir obj_dir --top-module tb_hazard_test \
    -I"$SCRATCH_DIR/baseline" "$SCRATCH_DIR/baseline"/*.sv "$SCRIPT_DIR/tb_hazard_test.sv"
./obj_dir/Vtb_hazard_test > hazard_baseline.log 2>&1
cat hazard_baseline.log

echo "3. Running hazard test on fix3b ..."
mkdir -p "$SCRATCH_DIR/run_hazard_fix3b"
cd "$SCRATCH_DIR/run_hazard_fix3b"
cp "$BUILD_DIR/"*.hex .
verilator --binary --timing -Wno-fatal -Mdir obj_dir --top-module tb_hazard_test \
    -I"$REPO_DIR" "$REPO_DIR"/*.sv "$SCRIPT_DIR/tb_hazard_test.sv"
./obj_dir/Vtb_hazard_test > hazard_fix3b.log 2>&1
cat hazard_fix3b.log
