#!/bin/bash
set -e

SCRIPT_DIR=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
REPO_DIR=$(cd "$SCRIPT_DIR/.." && pwd)
SWEEP_WORK="$SCRIPT_DIR/sweep_work"

echo "=== Extracting Variant RTLs into $SWEEP_WORK ==="
mkdir -p "$SWEEP_WORK"

# 1. v0_baseline
mkdir -p "$SWEEP_WORK/v0_baseline/rtl"
cp "$REPO_DIR/baseline_results/v0_baseline/rtl/"*.sv "$SWEEP_WORK/v0_baseline/rtl/"

# 2. fix1
mkdir -p "$SWEEP_WORK/fix1/rtl"
cd "$REPO_DIR"
git archive fix1-registered-branch-redirect | tar -x -C "$SWEEP_WORK/fix1/rtl" --wildcards '*.sv'

# 3. fix2
mkdir -p "$SWEEP_WORK/fix2/rtl"
cd "$REPO_DIR"
git archive fix2-registered-load-forwarding | tar -x -C "$SWEEP_WORK/fix2/rtl" --wildcards '*.sv'

# 4. fix3a
mkdir -p "$SWEEP_WORK/fix3a/rtl"
cd "$REPO_DIR"
git archive fix3a-branch-comparator | tar -x -C "$SWEEP_WORK/fix3a/rtl" --wildcards '*.sv'

# 5. fix3b
mkdir -p "$SWEEP_WORK/fix3b/rtl"
cd "$REPO_DIR"
git archive fix3b-decode-jal | tar -x -C "$SWEEP_WORK/fix3b/rtl" --wildcards '*.sv'

# Summary check
echo "=== Verification of Extracted Files ==="
for v in v0_baseline fix1 fix2 fix3a fix3b; do
    count=$(ls "$SWEEP_WORK/$v/rtl/"*.sv 2>/dev/null | wc -l)
    echo "Variant $v: $count SV files"
done
