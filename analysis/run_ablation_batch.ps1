# run_ablation_batch.ps1
param (
    [string]$Variant = "ablation-no-fix2",
    [string]$Period = "10.0"
)

$VIVADO = "C:\Xilinx\2025.1\Vivado\bin\vivado.bat"
$SCRIPT_DIR = Split-Path -Parent $MyInvocation.MyCommand.Path
$TCL_SCRIPT = Join-Path $SCRIPT_DIR "run_point.tcl"
$WORK_DIR = Join-Path $SCRIPT_DIR "sweep_work\$Variant"

Write-Host "=================================================="
Write-Host "LAUNCHING DIRECTIVES FOR $Variant AT $Period ns:"
Write-Host "  1. $Variant $Period ns Explore"
Write-Host "  2. $Variant $Period ns Default"
Write-Host "=================================================="

$p1 = Start-Process -FilePath $VIVADO -ArgumentList "-mode batch -source `"$TCL_SCRIPT`" -tclargs -variant $Variant -period $Period -directive Explore" -RedirectStandardOutput "$WORK_DIR\run_${Period}ns_Explore.log" -RedirectStandardError "$WORK_DIR\run_${Period}ns_Explore.err" -PassThru
$p2 = Start-Process -FilePath $VIVADO -ArgumentList "-mode batch -source `"$TCL_SCRIPT`" -tclargs -variant $Variant -period $Period -directive Default" -RedirectStandardOutput "$WORK_DIR\run_${Period}ns_Default.log" -RedirectStandardError "$WORK_DIR\run_${Period}ns_Default.err" -PassThru

Write-Host "Processes launched with PIDs: $($p1.Id), $($p2.Id). Waiting for completion..."
$p1, $p2 | Wait-Process
Write-Host "Batch finished with exit codes: $($p1.ExitCode), $($p2.ExitCode)"
