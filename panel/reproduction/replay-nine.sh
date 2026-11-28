#!/bin/bash
set -euo pipefail
cd "$(dirname "$0")"
table=../../nine/cache/rect4.bin
test -f "$table" || {
    "${CXX:-c++}" -O3 -std=c++17 ../../nine/code/table34.cpp -o table-nine-generator
    mkdir -p "$(dirname "$table")"
    working=$(mktemp "${table}.XXXXXX")
    trap 'rm -f "$working"' EXIT
    ./table-nine-generator "$working" 4
    mv "$working" "$table"
    trap - EXIT
}
python3 reproduce.py dump > phases.dat
for source in valid9 nine nine-stripe; do
    "${CXX:-c++}" -O3 -std=c++17 "$source.cpp" -o "$source"
done
./valid9 "$table" > validation-nine.txt
./nine 10 35 0 383 "$table" > nine-k10-control.log
./nine-stripe 10 35 0 383 "$table" > nine-stripe-k10-control.log
python3 check-nine.py --witness > nine-witness.txt
for range in '0 41' '44 261' '264 383'; do
    read -r lo hi <<< "$range"
    ./nine 9 79 "$lo" "$hi" "$table" > "nine79-$lo-$hi.log"
done
for phase in 42 43 262 263; do
    ./nine-stripe 9 79 "$phase" "$phase" "$table" > "nine79-$phase-$phase.log"
done
python3 check-nine.py > coverage-nine.txt
cat coverage-nine.txt
