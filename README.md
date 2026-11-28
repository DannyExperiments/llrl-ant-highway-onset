# Three exact onset minima for the LLRL ant

[![Verify](https://github.com/DannyExperiments/llrl-ant-highway-onset/actions/workflows/verify.yml/badge.svg)](https://github.com/DannyExperiments/llrl-ant-highway-onset/actions/workflows/verify.yml)
[![Build manuscript](https://github.com/DannyExperiments/llrl-ant-highway-onset/actions/workflows/pdf.yml/badge.svg)](https://github.com/DannyExperiments/llrl-ant-highway-onset/actions/workflows/pdf.yml)

The four-colour LLRL ant can enter its blank-start period-384 highway after **79 updates with nine painted cells, 35 with ten, and eight with eleven**. Each is a global minimum, with one initial configuration at its budget, fixing the ant at the origin facing north and identifying boards that differ only on never-read sites. These are computer-assisted results for three rows of the [V3R1T4S benchmark](https://github.com/elder-plinius/V3R1T4S/blob/main/known-unknowns/graphs-games-automata/llrl-ant-minimal-seed.md). The full table remains open at budgets seven and eight.

| Initial nonzero budget | Earliest update count | Distinct minimisers |
|---:|---:|---:|
| 9 | 79 | 1 |
| 10 | 35 | 1 |
| 11 | 8 | 1 |

![Animated 11-cell trace, which enters its certified highway after update eight](visualization/highway.gif)

The rotating space-time view traces the nine-cell witness from its initial paint through update 79 and the first 48 highway steps.

![Nine-cell trajectory in lattice and time coordinates](visualization/spacetime.gif)

Open the [single-file offline explorer](visualization/explorer.html) to step each seed and see its initial cells, heading and time of entry. The [static seed diagram](visualization/seeds.png) shows the three fixed-frame boards.

The ant turns right on colour 2 and left on colours 0, 1 and 3. Each update increments the cell modulo four and advances the ant a single step. The eleven-cell seed starts on a blank cell. Its first update paints the origin and steps west. Its second paints the western neighbour and steps south. The highway condition concerns the full sequence of read colours, so the sequence of arrows alone cannot certify it.

To prove the lower bounds, enumerate every possible transient whose endpoint matches one of the 384 phases. Each phase gives exact first-read colour constraints across the infinite swept rays. One implementation grows transient prefixes; the reverse implementation starts at the rays and moves backwards. The nine-cell search uses two independent reverse implementations with numerically validated rectangle bounds. The match at each budget is a single explicit seed; a translation certificate establishes its exact first onset independently.

- [Full proof](proof/PROOF.md) and [paper PDF](paper/manuscript.pdf)
- [Fast checks and exact replay](REPRODUCIBILITY.md)
- [Scope and literature audit](audits/LITERATURE.md)

The period-384 highway was published by Gajardo, Lutfalla and Rao. Both the ten- and eleven-cell witnesses can be recovered by deleting cells from Lutfalla’s archived simulator phases. The new assertions are the global optima and unique minimisers. The prior six-cell result is 139 updates in draft PR 924. [Original paper](https://arxiv.org/abs/2409.10124) · [Simulator archive](https://zenodo.org/records/15034623) · [Prior six-cell result](https://github.com/elder-plinius/V3R1T4S/pull/924)
