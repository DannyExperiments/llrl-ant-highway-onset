# Fresh director replays, 28 November 2026

| Search through update 79 at budget 9 | Locally visited nodes | Archived nodes | Phases checked | Minimizing seeds |
|---|---:|---:|---:|---:|
| First predecessor search | 13,176,816,794 | 13,170,078,751 | 384 | 1 |
| Independent predecessor search | 11,255,826,426 | 11,188,968,474 | 384 | 1 |

Both fresh runs generated their own rectangle tables from the shared generator and validated the bounds. Both returned the identical nine-cell arrangement at update 79, phase 263. The 340 phases where the first backward move is impossible agree exactly with the archive. The surviving 44 phases were searched through the stated horizon. Raw fresh phase totals, node sums and seeds were checked from disk. The attached JSON records include raw log hashes. The source code, validators and comparison receipts suffice for reproduction.

The search sizes can vary between toolchains. A reachable example exhibiting a pruning difference for two equal-ranked views is in [the selection control](selection-control.txt). See [the proof audit](DIRECTOR_REVIEW.md) for why either choice is sound.

The short compiled forward and reverse searches completed for both smaller horizons. The additional independent Python search visited 465 states for the eleven-cell row, and 1,687,133 for the ten-cell row, returning exactly the corresponding minimizer in both cases. Direct checks covered the infinite tails, the blank onset and a deliberately corrupted distant board. These checks are internal computational review.

[First search receipt](primary-local-replay.json) · [Second search receipt](alternate-local-replay.json)
