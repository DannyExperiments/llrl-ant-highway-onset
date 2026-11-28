"""Expand every symbolic initial board returned by the forward search at its budget."""
import json
from pathlib import Path
from itertools import product

root = Path(__file__).resolve().parent
for budget, onset, cells in json.loads((root.parent / 'claim/seeds.json').read_text()):
    lines = (root / f'k{budget}.txt').read_text().splitlines()
    assert lines[-1].startswith('done nodes '), 'incomplete forward enumeration'
    solutions = set()
    for line in lines:
        if not line.startswith('H '):
            continue
        _, phase_at_horizon_plus_five, *terms = line.split()
        assert int(phase_at_horizon_plus_five) == (263 + 5) % 384
        domains = []
        for term in terms:
            x, y, mask = map(int, term.split(','))
            domains.append([(x, y, c) for c in range(4) if mask & (1 << c)])
        for assignments in product(*domains):
            seed = tuple(sorted((x, y, c) for x, y, c in assignments if c))
            if len(seed) <= budget:
                solutions.add(seed)
    assert solutions == {tuple(sorted(map(tuple, cells)))}, (budget, solutions)
    print(f'Forward search independently recovered only the supplied seed at budget {budget}.')
