#!/bin/bash
# land.sh "<commit message>": commit tracked changes (and anything staged),
# rebase onto main, rebuild from scratch of the hash check, require all five
# files OK (build/GHEE91/ok), then fast-forward main in the main checkout.
# Retries the rebase+build if another session lands first.
cd "$(dirname "$0")/../.."
MAIN=$(git worktree list --porcelain | awk '/^worktree /{print $2; exit}')
BR=$(git branch --show-current)
LOG=build/codegen/land.log
mkdir -p build/codegen
git add -u
git diff --cached --quiet || git commit -q -m "$1" || { echo "FAIL commit"; exit 1; }
for try in 1 2 3; do
    git rebase -q main >>"$LOG" 2>&1 || { git rebase --abort 2>/dev/null; echo "FAIL rebase"; exit 1; }
    python3 configure.py >>"$LOG" 2>&1
    rm -f build/GHEE91/ok
    ninja >>"$LOG" 2>&1
    if [ ! -f build/GHEE91/ok ]; then
        grep -B2 -A6 "Error\|FAILED\|MISMATCH" "$LOG" | tail -20
        echo "FAIL build (not 5 files OK)"
        exit 1
    fi
    if git -C "$MAIN" merge -q --ff-only "$BR" >>"$LOG" 2>&1; then
        echo "LANDED $(git log -1 --format='%h %s')"
        exit 0
    fi
done
echo "FAIL merge (main kept moving)"
exit 1
