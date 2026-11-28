from pathlib import Path
from collections import defaultdict
from itertools import groupby
vecs = [(0,-1),(1,0),(0,1),(-1,0)]
w = list(map(int,Path('word.txt').read_text().strip()))
period = len(w)
out = Path('rays.txt').open('w')
costs = []
for phase in range(period):
    h = x = y = 0
    footprint = []
    for i in range(period):
        c = w[(phase+i)%period]
        footprint.append((x,y,c,i))
        h = (h + (1 if c == 2 else -1)) % 4
        dx,dy = vecs[h]
        x+=dx
        y+=dy
    D = x,y
    assert h == 0 and abs(x) == abs(y) == 4
    # Split cells into cosets of ZD. max coord gives the leading footprint cell.
    lines = defaultdict(list)
    for px,py,c,i in footprint:
        a = px // x
        key = px-a*x,py-a*y
        lines[key].append((a,i,c))
    lines_out = []
    finite = []
    for (bx,by),hits in lines.items():
        aa=[a for a,i,c in hits]
        for z in range(min(aa),max(aa)+1):
            reads = sorted(((z-a)*period+i,c) for a,i,c in hits if a<=z)
            if not reads: continue
            c0 = reads[0][1]
            assert all(c==(c0+n)%4 for n,(_,c) in enumerate(reads))
            if z == max(aa):
                assert c0 == 0
                lines_out.append((bx+z*x,by+z*y))
            else:
                finite.append((bx+z*x,by+z*y,c0))
    print(phase,*D,len(lines_out),len(finite),file=out)
    for vals in lines_out+finite: print(*vals,file=out)
    costs.append(sum(c!=0 for a,b,c in finite))
print('support extrema',min(costs),max(costs))
print('zero-onset minimizer phases',[i for i,k in enumerate(costs) if k==min(costs)])
print('maximum finite rays per phase',max(len(set(w)) for _ in range(1)) if False else 'see rays.txt')
