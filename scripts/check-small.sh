#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
(
    cd forward
    python3 period.py
    cmp word.txt ../claim/word.txt
    python3 rays.py
    "${CXX:-c++}" -fsigned-char -O3 -std=c++17 forward.cpp -o forward-search
    ./forward-search 11 8 > k11.txt
    ./forward-search 10 35 > k10.txt
    python3 check_output.py
)
(
    cd panel/reproduction
    python3 reproduce.py dump > phases.dat
    "${CXX:-c++}" -O3 -std=c++17 exhaust.cpp -o reverse-search
    ./reverse-search 11 8 > k11.txt
    ./reverse-search 10 35 > k10.txt
    python3 reproduce.py verify
)
