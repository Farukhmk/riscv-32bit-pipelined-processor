#!/bin/bash
set -e

SCRIPT_DIR=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
REPO_DIR=$(cd "$SCRIPT_DIR/.." && pwd)
SCRATCH_DIR="$SCRIPT_DIR/scratch"
TB_DIR="/mnt/c/Users/sharu/Desktop/gptriscv/files/tb"

echo "=== Running Section A: Forwarding Testbench Verification ==="

run_tb() {
    local variant=$1
    local tb_name=$2
    local variant_dir="$SCRATCH_DIR/$variant"
    local run_dir="$SCRATCH_DIR/run_${variant}_${tb_name}"

    mkdir -p "$run_dir"
    cp "$TB_DIR/$tb_name.sv" "$run_dir/"
    cp "$TB_DIR/program.hex" "$run_dir/"
    for i in 0 1 2 3; do
        touch "$run_dir/data_b${i}.hex"
    done

    echo "------------------------------------------------------------"
    echo "Running $tb_name on $variant ..."
    cd "$run_dir"
    verilator --binary --timing -Wno-fatal -Mdir obj_dir --top-module "$tb_name" \
        -I"$variant_dir" "$variant_dir"/*.sv "$tb_name.sv" > verilator_build.log 2>&1
    
    set +e
    ./obj_dir/V"$tb_name" > sim_output.log 2>&1
    local ret=$?
    set -e

    echo "Exit code: $ret"
    cat sim_output.log
}

for var in baseline fix1 fix2; do
    for tb in tb_forwarding_rs1 tb_forwarding_all; do
        run_tb "$var" "$tb"
    done
done
