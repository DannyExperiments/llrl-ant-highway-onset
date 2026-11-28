# Independent nine-cell reproduction

context: subagent

The supplied nine-cell board has first certified onset 79 at phase 263. I independently simulated all reads through candidate windows and applied the infinite first-read certificate from the two-row reproduction. The blank control gives onset 256241 and fails the test through time 79. All seven shards finished. Their 384 disjoint phase results contain 11,188,968,474 predecessor states and exactly one seed through update 79, at 79. The recovered seed agrees cell for cell with the supplied nine-cell list in the fixed initial frame. Therefore g(9) = 79 and its minimizer is unique modulo never-read cells.

## Scope and inputs

The nine-cell program is an extension of my independently derived symbolic predecessor search in `panel/reproduction/exhaust.cpp`. I used the four-score table's numerical encoding and its mathematical specification from the reverse attempt. I independently checked the table for all inputs. I did not copy the other attempt's predecessor program or its table validator. The shared numerical input is the 976,562,500-byte λ = 4 file `nine/cache/rect4.bin`. The finite seed is taken from `claim/nine-candidate.json`; `claim/word.txt` supplies the reference pattern. The proof of the complete infinite sweep and the coordinate/projection conventions are in [the proof](../proof/PROOF.md).

My new programs restrict only the first backward step to colors different from the preceding symbol of the target phase. A backward predecessor using that symbol already starts the same infinite periodic word one step earlier. Omitting it retains every earliest onset in the horizon, and each retained output corresponds to its true earliest onset. There is no initial coordinate cap: arbitrary cells outside all reads are immaterial. Every required nonzero is in the array and the inverse path alternates horizontal and vertical steps, so its coordinates through 79 are within 40 units of the entry point, inside the array's radius 42.

## Independent numerical verification

Each rectangle weight accounts for its initially painted sites at four cost units each and its own ant updates at one unit each. A local excursion may start at any legitimate incoming boundary pose following any outside segment. Let C and A denote outside-ending costs when the ant starts outside or anywhere, respectively. Let E and F be the corresponding costs when it ends inside. At a fixed concrete local board b, `valid9.cpp` checks C and A against four times its support for the zero-update path. It traverses the deterministic local dynamics forward from every admissible internal pose of every concrete board.

For a boundary entrance, it checks every internal endpoint against the outside cost of that starting board plus elapsed steps, and checks each exit against the same accumulated budget. The checks also use the start-anywhere outside cost and the option of starting directly at any internal pose with the given paint cost. For a non-entrance pose, only the direct start-inside option is needed. The finite traversal can stop after 255 updates because every table entry is an unsigned byte: every later inequality holds automatically. These inequalities, by induction over excursions, prove admissibility for every finite global trajectory. This procedure checks 16,777,216 concrete boards, 402,653,184 admissible internal poses and 1,839,033,003 transition steps. A separate pass checks all 227,363,409 records with a wildcard, requiring each of the four costs to be at most the corresponding costs of all four children at one wildcard. Induction on the number of wildcards proves the bound on every partial board.

The table's canonical orientation has size 3 by 4 and index x + 3y. A quarter-turn or half-turn places each physical 3 by 4 or 4 by 3 tile in the canonical orientation with matching incoming-axis parity. Nonsingleton color masks are relaxed to wildcards. This can lower the numerical bound and never loses a feasible predecessor.

## Additive bound and choice of rectangles

For disjoint tiles, all paint and step costs sum. With current ant tile P, the sum of the C values changes by E(P) − C(P) to account for the single inside endpoint. Only one tile can contain the starting ant. Subtracting the larger of the maximum C − A and E(P) − F(P) allows any possible starting tile. The resulting cost is a lower bound even when the starting and ending tile coincide. Thus a cost exceeding remaining steps plus four times nine rules out all shorter as well as full-depth continuations.

`nine.cpp` uses the 24 complete regular partitions obtained from both rectangle orientations and grid offsets. After nine backwards steps it keeps three selected regular partitions for the subtree. `nine-stripe.cpp` instead also builds a row-stripe partition and a column-stripe partition at that split. Dynamic programming chooses disjoint consecutive strips, their widths or heights of three or four, and a separate transverse offset for each strip. Each resulting rectangle tiling is still disjoint. Looking for a stronger inequality by choosing partitions adaptively does not affect admissibility. The scores are maintained on a depth-first traversal by applying and undoing each changed singleton digit. Partial tiles clipped by the local array have wildcards outside it. The all-wildcard table entry costs zero.

## Commands and records

The one-command replay is `panel/reproduction/replay-nine.sh`. It reconstructs `phases.dat` with my independent phase constructor, checks the numerical table, builds the two predecessor executables, runs the controls, enumerates every shard and audits their union. It can rebuild the shared table from the reverse attempt's table generator if that cache is absent. From `panel/reproduction`, the phase commands use the following fixed assignments. In each line `$table` denotes `../../nine/cache/rect4.bin`.

```bash
./nine 9 79 0 41 "$table" > nine79-0-41.log
./nine 9 79 44 261 "$table" > nine79-44-261.log
./nine 9 79 264 383 "$table" > nine79-264-383.log
./nine-stripe 9 79 42 42 "$table" > nine79-42-42.log
./nine-stripe 9 79 43 43 "$table" > nine79-43-43.log
./nine-stripe 9 79 262 262 "$table" > nine79-262-262.log
./nine-stripe 9 79 263 263 "$table" > nine79-263-263.log
python3 check-nine.py > coverage-nine.txt
```

The final audit requires every phase exactly once, its complete shard summary, exact agreement between phase and shard node totals, and exactly the seed verified by the independent simulator. The verified output is in `audits/recorded-nine/coverage-nine.txt`. The complete numerical admissibility check is in `audits/recorded-nine/validation-nine.txt`, the exact forward controls are in `audits/recorded-nine/nine-witness.txt`, and the two complete k = 10 regression runs are in `audits/recorded-nine/nine-k10-control.log` and `audits/recorded-nine/nine-stripe-k10-control.log`.

pass: true
