# Three exact onset minima for the LLRL ant

[![Repository verification](https://github.com/DannyExperiments/llrl-ant-highway-onset/actions/workflows/verify.yml/badge.svg?branch=main)](https://github.com/DannyExperiments/llrl-ant-highway-onset/actions/workflows/verify.yml) [![Small-row replay](https://github.com/DannyExperiments/llrl-ant-highway-onset/actions/workflows/replay.yml/badge.svg?branch=main)](https://github.com/DannyExperiments/llrl-ant-highway-onset/actions/workflows/replay.yml) [![PDF build](https://github.com/DannyExperiments/llrl-ant-highway-onset/actions/workflows/pdf.yml/badge.svg?branch=main)](https://github.com/DannyExperiments/llrl-ant-highway-onset/actions/workflows/pdf.yml) [![Version DOI](visualization/version-doi.svg)](https://doi.org/10.5281/zenodo.24627892)

How soon can a four-colour LLRL ant enter the blank ant’s period-384 highway? With at most **9, 10 and 11 painted cells**, the earliest possible entries are **79, 35 and 8 updates**, respectively. Each minimum is attained by a unique seed when the ant starts at the origin facing north. Budgets seven and eight remain open. [Original benchmark](https://github.com/elder-plinius/V3R1T4S/blob/main/known-unknowns/graphs-games-automata/llrl-ant-minimal-seed.md)

[**Read the full proof**](PROOF.md) · [Paper (PDF)](paper/manuscript.pdf) · [LaTeX source](paper/manuscript.tex) · [Bibliography](paper/references.bib) · [Mathematical review](audits/DIRECTOR_REVIEW.md) · [Literature review](audits/LITERATURE.md)

A translation certificate proves that each witness stays on the highway indefinitely. To exclude earlier entry, the searches start from each possible highway phase and trace the allowed read colours back to the initial board. Both nine-cell implementations check every phase. Earlier public simulator data yield the ten- and eleven-cell witnesses by deletion. The optimality and uniqueness claims require the exhaustive searches.

## Following a seed into the highway

![Rotating nine-cell trajectory with the initial paint on the floor and update count on the vertical axis](visualization/spacetime.gif)

On the eleven-cell seed, the first two reads are blank. The ant turns west at the origin, then south at the next cell. At update eight it begins the periodic read-colour sequence. [Eleven-cell animation](visualization/highway.gif) · [Seed coordinates and proof](PROOF.md) · [Download the offline explorer](https://raw.githubusercontent.com/DannyExperiments/llrl-ant-highway-onset/v1.0.0/visualization/ant-explorer.zip) · [Illustrated guide](visualization/README.md)

[Reproduce the checks](REPRODUCIBILITY.md) · [Claims and evidence](CLAIMS_EVIDENCE_MATRIX.md) · [Scope](CLAIM_SCOPE_AND_LIMITATIONS.md) · [Citation](CITATION.cff)

Internally reviewed, not peer reviewed.
