# Public priority review of the nine-cell LLRL candidate

context: subagent

As of November 28, 2026 at 06:35 UTC, I found no earlier public report of a nine-cell seed entering the specified colour-word highway at update 79, no lower bound excluding onset by update 78 at this budget, and no proof of a unique minimiser. The novelty conclusion for **g(9) = 79 with exactly one fixed-frame minimiser** is conditional on the exhaustive checks establishing the last two statements. This panel independently checked the seed's upper bound and compared the result with the public record. [Packaged witness checker](../scripts/check_witnesses.py)

The project table in draft PR 709 reports g(0..5) and K₀ = 12. Draft PR 924 adds g(6) = 139 and explicitly leaves budgets seven through eleven open. These prior endpoints imply 3 ≤ g(9) ≤ 139. Fresh searches covering issue and PR bodies, titles and comments returned the same three project PRs, including the bank proposal, and zero standalone issues. A worldwide PR search for the target ID with 79 returned zero. Web searches for the exact cell, the 79-step witness, period 384 and the mirror rule RRLR uncovered no earlier report. The earlier panel records the two software releases, the papers, OEIS searches and changed-file inventories for both claim packages. [PR 709](https://github.com/elder-plinius/V3R1T4S/pull/709) · [PR 924](https://github.com/elder-plinius/V3R1T4S/pull/924) · [Primary audit](LITERATURE.md)

I independently replayed the nine-cell seed on the infinite lattice and checked the future read colours against all translated periods. At update 79 it matches phase 263 of the blank colour word. At update 78 it reads 2 where the preceding highway phase requires 3. This establishes the first entry for this seed. The earlier general-purpose exhaustive programs could be adapted or rerun to ask the minimum question. I found no public output from them settling this row. [Prior search package](https://github.com/elder-plinius/V3R1T4S/pull/924/files)

| Public configuration examined | Reconstructing the nine-cell start by deletions |
|---|---|
| All 384 phases of the archived H384 word, trimmed to future-read nonzero cells | At most six of the nine required triples occur in any one phase. |
| Released GL_Ant preset, every step through its first periodic read | At most five triples match. Both archived versions carry the same preset. |
| Every positive-budget seed in PRs 709 and 924, every transient step through its first periodic read | None contains all nine. The greatest overlap is seven for a snapshot on the one-cell seed's trajectory. |
| Blank trajectory, every step from 0 through 256241 | Two trimmed snapshots contain all nine. At updates 44908 and 73638 they have 2009 and 2717 nonzero cells, respectively. The first reconstruction deletes 2000 cells. |
| October 21 public RRLR mirrored census | In its printed 12-cell launch seed and 14-cell pre-launch seed, at most two and five positions respectively match, allowing all eight lattice symmetries and even ignoring colour. Its knockout data examines single-cell edits of the pre-launch seed. |

Each LLRL comparison fixes the ant at the origin facing north, retains only nonzero cells that will be read, and requires equal position and colour for a match. The two large blank-trajectory supersets are constructive overlap. Their published origin supplies neither a rule selecting these nine retained cells nor a global lower bound. The mirrored census independently documented the highway and a 12-cell launch before the first project submission. [GL_Ant release](https://zenodo.org/records/15034623) · [Census data at the October commit](https://github.com/timClicks/turmite-autoresearch/blob/7b1b7d4/experiments/2026-10-21-highway-preconditions/results/seeds.tsv)

pass: true
