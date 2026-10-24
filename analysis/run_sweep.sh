#!/bin/bash
# Wrapper to launch the sweep from WSL if needed via PowerShell / cmd
SCRIPT_DIR=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
WIN_SCRIPT_DIR=$(wslpath -w "$SCRIPT_DIR")
VIVADO="C:/Xilinx/2025.1/Vivado/bin/vivado.bat"

if [ -n "$1" ]; then
    cmd.exe /c "$VIVADO -mode batch -source $WIN_SCRIPT_DIR\\run_sweep.tcl -tclargs -variant $1"
else
    cmd.exe /c "$VIVADO -mode batch -source $WIN_SCRIPT_DIR\\run_sweep.tcl"
fi
