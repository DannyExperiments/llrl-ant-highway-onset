# Independent criterion assessment

**Verdict.** Three new rows are verified. The unique fixed-frame minimisers enter the highway at update 79 for budget 9, update 35 for budget 10 and update 8 for budget 11. My own enumeration verifies the last two rows directly. For budget 9, I directly certified the plant and checked the finished coverage receipts of two independent exhaustive checkers. Taking the packet's prior results for budgets 0 through 6 and K₀ = 12 into account, budgets 7 and 8 and their complete minimiser lists remain open. The full bank target and a new completion of named partial p1 or p2 remain unearned.

## Original two-row verification

| Budget | Earliest onset in updates | Fixed-frame minimisers | Highway phase at entry |
| --- | ---: | ---: | ---: |
| 10 | 35 | 1 | 263 |
| 11 | 8 | 1 | 263 |

Both coordinate lists match the two corresponding records in claim/seeds.json exactly. The universe of seeds includes arbitrary finite support on the infinite square lattice. The uniqueness statement identifies seeds modulo cells never read.

## Exact certificates and controls

I wrote a simulator using Cartesian coordinates with positive y north and converted the reported seeds from the packet's frame. Its blank-grid run reproduces all 384 symbols of the supplied primitive period. The blank grid first enters after exactly 256241 updates. The blank grid fails the highway test at update 10. Both planted seeds pass. To test the infinite sweep, I added a cell of color 1 at the ant's position at update 8 translated by 1000 highway displacements. The certificate rejects this altered seed despite its unchanged first period. Placing the extra cell 1000 displacements behind the same reference point preserves onset 8.

For a candidate entry, the simulator executes one period, checks the full color word and heading, and translates its resulting sparse board back by the measured displacement. For every location where those two boards differ, it tests exact membership in the future read set. This set is the union of the integer rays from the sites read in the period, in the direction of the displacement. Every mismatch lies outside the set for the blank-grid control and both plants. Induction under translation certifies the infinite trace. The pre-entry symbol differs from its cyclic predecessor, and the period has 384 distinct cyclic rotations, which establishes the claimed earliest entry for each plant.

## Exhaustive lower bounds and minimiser lists

Independently of the run's two lens implementations, I generated the future first-read constraints for every one of the 384 onset phases, in a frame with the ant at the origin facing north. Each phase's finite nonzero assignment passes the one-period translation check. I then reversed the dynamics. A known cell's post-update color uniquely fixes its predecessor. A previously unrestricted cell admits all four colors. In each case the final heading determines the predecessor position, and the color determines the predecessor heading. The program rotates each resulting seed into the stipulated fixed start frame before comparing records.

The search optionally prunes when its required nonzero count cannot fall to either budget within the corresponding number of remaining steps. To erase a current required color c in reverse takes at least c visits to that cell, and the ant alternates square-lattice parity. For each parity I let the search erase the cheapest cells first using all available visits on that parity. This overestimates the number that can be erased, so pruning preserves every qualifying seed. Within 35 inverse updates the ant cannot exit the stored square of radius 36. All required nonzero highway cells were explicitly checked to lie inside that square, and the forward certificate covers the entire infinite future. The square therefore introduces no cap on seed coordinates or trajectories. Any extra nonzero outside all prefix and future reads is immaterial. Both optimisers use the entire budget in compulsory cells.

The complete run examined 2,690,110,113 reverse states across the phase roots. It found exactly one record of size at most 11 through 8 steps and exactly one of size at most 10 through 35 steps. The earliest matching times were 8 and 35, respectively. These finite time thresholds establish global lower bounds because every possible earlier onset lies in the corresponding search interval.

For onset zero, the least number of required nonzeros is 12. The ten distinct minimisers correspond to phases 65, 66, 263, 264, 265, 266, 267, 268, 285 and 286. I also verified each of these seeds directly against its phase. The full fixed-frame triples are in criterion-work/onset_zero_minimisers.json.

## Supplemental nine-cell result

My geometric test directly certified exact entry of the nine-cell plant at update 79 in phase 263. All 50 board differences after translating back lie outside the infinite future read set, and the preceding read is 2 where the periodic predecessor is 3. See criterion-nine.md for the direct plant test and its original conditional assessment.

The two independent searches have since finished. The first receipt reports 384 phases, 13,170,078,751 nodes, minimum 79 and the single submitted seed. The reproduction receipt covers 11,188,968,474 nodes. I checked its seven phase intervals against the audit count file and found that each phase from 0 through 383 appears exactly once. Only phase 263 yielded a match, with the exact same nine-cell seed as the first receipt and the plant file. The reproduction receipt also records the blank, planted-positive and earlier-time negative controls. Together, the completed enumerations exclude every earlier onset and establish uniqueness for this budget. Sources are `nine/expected/coverage79.txt` and `audits/recorded-nine/coverage-nine.txt`.

## Remaining criterion obligations

The project-level result covers three new rows. My independent enumeration covers budgets 10 and 11 and the onset-zero minimisers, while the budget-9 lower bound and uniqueness come from the completed checkers. Budgets 7 and 8 still need exact values and complete minimiser lists. Full target confirmation also requires the prescribed controls and independent exhaustive checks for every relevant budget, and the current literature checks named in the bank. This panel did not inspect the run's lens implementations, certify the previously published positive-budget rows through 6 or run a publication-priority search.

## Reproduction

See [the packaged replay commands](../REPRODUCIBILITY.md) for two complete small-row enumerations and both nine-cell enumerations. The criterion assessment above is retained as context for the archived run.
