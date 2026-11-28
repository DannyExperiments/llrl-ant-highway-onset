"""Audit phase coverage, total nodes, and best at-most-k witnesses across shards."""
import sys
from pathlib import Path
def report(files):
    seen={}
    found=[]
    nodes=0
    for f in files:
        shard={}
        total=None
        for line in Path(f).read_text().splitlines():
            a=line.split()
            if a[0]=='PHASE':
                i,n=map(int,a[1:])
                assert i not in shard and i not in seen
                shard[i]=n
            elif a[0]=='TOTAL':
                assert total is None
                total=int(a[1])
            elif a[0]=='SEED':
                found.append((int(a[2]),int(a[1]),tuple(a[3:])))
        assert total==sum(shard.values()),f
        nodes+=total
        seen.update(shard)
    assert set(seen)==set(range(384)),sorted(set(range(384))-set(seen))
    best=min((r[0] for r in found),default=None)
    print('covered',len(seen),'nodes',nodes,'minimum',best)
    for row in sorted(set(found)):
        if row[0]==best:print('seed',*row[:2],*row[2])
if __name__=='__main__':report(sys.argv[1:])
