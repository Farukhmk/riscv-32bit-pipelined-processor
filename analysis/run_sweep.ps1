param (
    [string]$Variant = ""
)

$VIVADO = "C:\Xilinx\2025.1\Vivado\bin\vivado.bat"
$SCRIPT_DIR = Split-Path -Parent $MyInvocation.MyCommand.Path
$TCL_SCRIPT = Join-Path $SCRIPT_DIR "run_sweep.tcl"

Write-Host "=================================================="
Write-Host "Launching Vivado Frequency Sweep"
Write-Host "Vivado: $VIVADO"
Write-Host "Tcl Script: $TCL_SCRIPT"
if ($Variant -ne "") {
    Write-Host "Target Variant: $Variant"
    & $VIVADO -mode batch -source $TCL_SCRIPT -tclargs -variant $Variant
} else {
    Write-Host "Targeting all variants in sequence"
    & $VIVADO -mode batch -source $TCL_SCRIPT
}
