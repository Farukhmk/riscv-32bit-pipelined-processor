# run_part2_batches.ps1
param (
    [switch]$Batch2Only = $false
)

$VIVADO = "C:\Xilinx\2025.1\Vivado\bin\vivado.bat"
$SCRIPT_DIR = Split-Path -Parent $MyInvocation.MyCommand.Path
$TCL_SCRIPT = Join-Path $SCRIPT_DIR "run_point.tcl"

if (-not $Batch2Only) {
    Write-Host "=================================================="
    Write-Host "LAUNCHING BATCH 1 (3 runs in parallel)"
    Write-Host "  1. v0_baseline 14.5 ns ExtraTimingOpt"
    Write-Host "  2. fix2 10.0 ns Explore"
    Write-Host "  3. fix2 10.0 ns Default"
    Write-Host "=================================================="

    $p1 = Start-Process -FilePath $VIVADO -ArgumentList "-mode batch -source `"$TCL_SCRIPT`" -tclargs -variant v0_baseline -period 14.5 -directive ExtraTimingOpt" -RedirectStandardOutput "$SCRIPT_DIR\sweep_work\v0_baseline\run_14.5ns_ExtraTimingOpt.log" -RedirectStandardError "$SCRIPT_DIR\sweep_work\v0_baseline\run_14.5ns_ExtraTimingOpt.err" -PassThru
    $p2 = Start-Process -FilePath $VIVADO -ArgumentList "-mode batch -source `"$TCL_SCRIPT`" -tclargs -variant fix2 -period 10.0 -directive Explore" -RedirectStandardOutput "$SCRIPT_DIR\sweep_work\fix2\run_10.0ns_Explore.log" -RedirectStandardError "$SCRIPT_DIR\sweep_work\fix2\run_10.0ns_Explore.err" -PassThru
    $p3 = Start-Process -FilePath $VIVADO -ArgumentList "-mode batch -source `"$TCL_SCRIPT`" -tclargs -variant fix2 -period 10.0 -directive Default" -RedirectStandardOutput "$SCRIPT_DIR\sweep_work\fix2\run_10.0ns_Default.log" -RedirectStandardError "$SCRIPT_DIR\sweep_work\fix2\run_10.0ns_Default.err" -PassThru

    Write-Host "Waiting for Batch 1 processes ($($p1.Id), $($p2.Id), $($p3.Id)) to complete..."
    $p1, $p2, $p3 | Wait-Process
    Write-Host "Batch 1 finished with exit codes: $($p1.ExitCode), $($p2.ExitCode), $($p3.ExitCode)"
}

Write-Host "=================================================="
Write-Host "LAUNCHING BATCH 2 (2 runs in parallel)"
Write-Host "  1. v0_baseline 14.5 ns Explore"
Write-Host "  2. v0_baseline 14.5 ns Default"
Write-Host "=================================================="

$p4 = Start-Process -FilePath $VIVADO -ArgumentList "-mode batch -source `"$TCL_SCRIPT`" -tclargs -variant v0_baseline -period 14.5 -directive Explore" -RedirectStandardOutput "$SCRIPT_DIR\sweep_work\v0_baseline\run_14.5ns_Explore.log" -RedirectStandardError "$SCRIPT_DIR\sweep_work\v0_baseline\run_14.5ns_Explore.err" -PassThru
$p5 = Start-Process -FilePath $VIVADO -ArgumentList "-mode batch -source `"$TCL_SCRIPT`" -tclargs -variant v0_baseline -period 14.5 -directive Default" -RedirectStandardOutput "$SCRIPT_DIR\sweep_work\v0_baseline\run_14.5ns_Default.log" -RedirectStandardError "$SCRIPT_DIR\sweep_work\v0_baseline\run_14.5ns_Default.err" -PassThru

Write-Host "Waiting for Batch 2 processes ($($p4.Id), $($p5.Id)) to complete..."
$p4, $p5 | Wait-Process
Write-Host "Batch 2 finished with exit codes: $($p4.ExitCode), $($p5.ExitCode)"
Write-Host "=================================================="
Write-Host "ALL PART 2 RUNS COMPLETED!"
Write-Host "=================================================="
