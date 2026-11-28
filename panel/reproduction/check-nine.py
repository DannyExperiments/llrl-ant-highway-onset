from pathlib import Path
import json, re, sys
from reproduce import M, simulate, claim
folder=Path(__file__).resolve().parent
if "--logs-dir" in sys.argv:
    folder = Path(sys.argv[sys.argv.index("--logs-dir") + 1])
k,t,source=json.loads((claim/'nine-candidate.json').read_text())[0]
seed=[(x,-y,c) for x,y,c in source]
run=simulate(seed,t,M)
assert run and run[0]==t
print('witness',k,run)
blank=simulate([],257000,M)
assert blank and blank[:2]==(256241,0)
assert simulate([],79,M) is None
print('blank',blank,'blank through 79 rejected')
if '--witness' in sys.argv:sys.exit(0)
shards=[(0,41),(42,42),(43,43),(44,261),(262,262),(263,263),(264,383)]
covered=set();matches=[];nodes=0
for low,high in shards:
    f=folder/f'nine79-{low}-{high}.log'
    if not f.exists():continue
    data=f.read_text().splitlines()
    if not data or not data[-1].startswith('budget '):continue
    rows=[tuple(map(int,m.groups())) for l in data if (m:=re.fullmatch(r'phase (\d+) nodes (\d+)',l))]
    assert [r for r,n in rows]==list(range(low,high+1))
    total=re.fullmatch(r'budget 9 horizon 79 nodes (\d+) matches (\d+) best (\d+)',data[-1])
    assert total
    count,match,best=map(int,total.groups())
    hits=[l for l in data if l.startswith('seed ')]
    assert sum(n for r,n in rows)==count and len(hits)==match
    matches+=hits;covered.update(r for r,n in rows);nodes+=count
    print('completed',low,high,'nodes',count,'matches',match)
print('completed phase count',len(covered),'out of 384, total nodes',nodes)
if '--partial' in sys.argv and len(covered)<384:sys.exit(0)
assert covered==set(range(384))
for tag in ['nine','nine-stripe']:
    ctl=(folder/f'{tag}-k10-control.log').read_text().splitlines()
    _,target,plant=next(row for row in json.loads((claim/'seeds.json').read_text()) if row[0]==10)
    plant_hit=simulate([(x,-y,c) for x,y,c in plant],target,M)
    assert plant_hit and plant_hit[0]==target
    wanted=f'seed 10 {target} {plant_hit[1]} 10 '+' '.join('(%d,%d,%d)'%tuple(c) for c in sorted(plant))
    assert [l for l in ctl if l.startswith('seed ')]==[wanted]
    assert ctl[-1].endswith(f' matches 1 best {target}')
    assert [int(l.split()[1]) for l in ctl if l.startswith('phase ')]==list(range(384))
    print(tag,'complete known-positive and earlier-time negative control',target)
expected=f'seed {k} {t} {run[1]} {len(source)} '+' '.join('(%d,%d,%d)'%tuple(c) for c in sorted(source))
assert matches==[expected],matches
print('unique minimizer',matches[0])
