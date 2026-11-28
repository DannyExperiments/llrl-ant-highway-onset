#!/usr/bin/env bash
set -euo pipefail
export PYTHONDONTWRITEBYTECODE=1
cd "$(dirname "$0")/.."
python3 nine/code/coverage.py nine/expected/r79_000_042.txt \
    nine/expected/a79_043_262.txt nine/expected/a79_263_263.txt nine/expected/a79_264_383.txt |
    diff - nine/expected/coverage79.txt
python3 panel/reproduction/check-nine.py --logs-dir audits/recorded-nine |
    diff - audits/recorded-nine/coverage-nine.txt
printf '%s\n' 'Recorded nine-cell phase coverage and unique minima verified for both search implementations.'
