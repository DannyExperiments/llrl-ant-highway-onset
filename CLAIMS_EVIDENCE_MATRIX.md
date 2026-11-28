# Claims and evidence

| Claim | Status | Dependencies and evidence |
|---|---|---|
| Earliest onsets 79, 35, 8 | Computational theorem, internally reviewed | The infinite-tail certificate gives each upper bound. Complete search over the 384 possible entry phases gives the lower bounds. [Proof](proof/PROOF.md) · [Checked runs](audits/LOCAL_REPLAY.md) |
| One minimizing fixed-frame seed per budget | Computational theorem, internally reviewed | The same searches enumerate every feasible minimizer. Each witness uses its paint allowance on observed cells. [Director review](audits/DIRECTOR_REVIEW.md) |
| Exact minima at budgets seven and eight | Open | The three-row theorem leaves both budgets unresolved. [Scope](CLAIM_SCOPE_AND_LIMITATIONS.md) |
