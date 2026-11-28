# Reproducibility

Use Python 3.10 or later, Bash, a C++17 compiler and a POSIX environment with mmap. Linux is the target for CI. Set CXX to override the default c++ command. Keep separate working trees if running the nine-cell commands concurrently, since they generate into the same cache directory.

| Command | What it verifies |
|---|---|
| `python3 scripts/check_witnesses.py` | Exact blank onset, three exact plant onsets and all three far-sweep negatives |
| `PYTHONDONTWRITEBYTECODE=1 python3 scripts/independent_search.py` | A third implementation of the all-phase exhaustive 10- and 11-cell checks, plus all three witness onsets, blank onset, ray controls and phase-support threshold |
| `bash scripts/replay.sh small` | Independent forward and reverse exhaustive checks for budgets 10 and 11 |
| `bash scripts/replay.sh nine-a` | First nine-cell phase constructor, rectangle table generator and validator, all-phase exhaustive search and winner audit |
| `bash scripts/replay.sh nine-b` | Independent phase constructor, validator, predecessor search, controls and all-phase coverage audit for budget 9 |
| `bash scripts/replay.sh all` | All of the exact searches above |

The nine-cell jobs generate one or two 976,562,500-byte rectangle tables. Allow at least 4 GiB disk space and several GiB RAM for table generation. The run time depends strongly on CPU and compiler. The commands generate their inputs and do not download datasets or run saved executable files. The previously recorded outputs under `audits/` and `nine/expected/` serve as comparison receipts. The second implementation can generate its table without the first replay; by design it shares the table generator and independently validates admissibility. Each nine-cell implementation enumerates all 384 phases once and checks its exhaustive output against the exact supplied seed. Both small searches use fresh enumeration outputs.

Certificate and small-row jobs are defined in the push and pull-request workflow. The complete nine-cell jobs run separately with the above commands. Both compiled nine-cell searches completed from separate clean working copies during the director review. The resulting phase coverage, totals and references are in [the local replay record](audits/LOCAL_REPLAY.md).

Compile the paper from [the LaTeX source](paper/manuscript.tex) and [bibliography](paper/references.bib) as described in the paper directory. Rebuild the eleven-cell animation with `PYTHONDONTWRITEBYTECODE=1 python3 scripts/build_assets.py` and Pillow. The explorer runs offline.

Generate the rotating lattice/time plot with Pillow and `python3 visualization/render_spacetime.py`.

From a clean checkout, run `python3 scripts/verify_repository.py` to check the full tracked inventory and hashes, then `python3 scripts/check_presentation.py` to check the manuscript receipt, document links and offline guide.
