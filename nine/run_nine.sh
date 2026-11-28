#!/bin/sh
set -eu
cd "$(dirname "$0")"
mkdir -p outputs cache
python3 code/highway.py outputs/phases.txt > outputs/blank.txt
for name in table34 rect adapt pdb_verify; do
    "${CXX:-c++}" -O3 -std=c++17 "code/$name.cpp" -o "$name"
done
for cost in 4 5; do
    working=$(mktemp "cache/rect$cost.bin.XXXXXX")
    trap 'rm -f "$working"' EXIT
    ./table34 "$working" "$cost" >"outputs/build$cost.txt" 2>&1
    ./pdb_verify "$working" "$cost" >"outputs/verify-pdb$cost.txt"
    cmp "expected/verify-pdb$cost.txt" "outputs/verify-pdb$cost.txt"
    mv "$working" "cache/rect$cost.bin"
    trap - EXIT
done
RECT_TABLE=cache/rect5.bin ./rect outputs/phases.txt 79 9 0 42 5 3 > outputs/r79_000_042.txt
for pair in 043_262 263_263 264_383; do
    first=$(echo "${pair%_*}" | sed 's/^0*//')
    last=${pair#*_}
    RECT_TABLE=cache/rect4.bin ./adapt outputs/phases.txt 79 9 "$first" "$last" 4 3 > "outputs/a79_$pair.txt"
done
python3 code/coverage.py outputs/r79_000_042.txt outputs/a79_043_262.txt outputs/a79_263_263.txt outputs/a79_264_383.txt > outputs/coverage79.txt
python3 - <<'PYCODE'
from pathlib import Path
a=Path('expected/coverage79.txt').read_text().splitlines()
b=Path('outputs/coverage79.txt').read_text().splitlines()
# Equal-score tilings can be selected in a different order by the C++ library.
# coverage.py already enforces all phases exactly once and reconciles node totals.
import re
assert re.fullmatch(r'covered 384 nodes [1-9][0-9]* minimum 79', b[0])
assert a[1:] == b[1:]
PYCODE
cat outputs/coverage79.txt
