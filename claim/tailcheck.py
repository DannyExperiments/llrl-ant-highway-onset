"""Independent infinite-trace check using displacement classes of lattice sites."""
from collections import Counter, defaultdict
from functools import lru_cache
from pathlib import Path
from base import MOVES,step,walk
import json,re
WORD=tuple(map(int,(Path(__file__).parent/'word.txt').read_text().strip()))

class Tail:
    def __init__(self,phase):
        word=WORD[phase:]+WORD[:phase]
        path,self.d,h=walk(word)
        assert h==0 and max(map(abs,self.d))==4
        visits=defaultdict(list)
        for t,(p,c) in enumerate(path):
            key,index=self.coords(p);visits[key].append((index,t,c))
        self.lanes={}
        self.required={}
        for key,events in visits.items():
            lo=min(i for i,_,_ in events); hi=max(i for i,_,_ in events)
            req=[]
            for s in range(lo,hi+1):
                # At site s the first period event at offset i occurs in period s-i.
                seq=sorted((s-i,t,c) for i,t,c in events if i<=s)
                cs=[c for _,_,c in seq]
                if any((a+1)%4!=b for a,b in zip(cs,cs[1:])):raise ValueError('inconsistent proposed tail')
                req.append(cs[0])
                if cs[0]: self.required[(key[0]+s*self.d[0],key[1]+s*self.d[1])]=cs[0]
            assert req[-1]==0,'would require infinitely many painted cells'
            self.lanes[key]=lo,hi,req
    def coords(self,p):
        dx,dy=self.d
        n=(p[0]*(1 if dx>0 else -1))//abs(dx)
        return (p[0]-n*dx,p[1]-n*dy),n
    def at(self,p):
        k,i=self.coords(p)
        if k not in self.lanes:return None
        lo,hi,arr=self.lanes[k]
        return None if i<lo else arr[min(i,hi)-lo]
@lru_cache(None)
def tail(phase):return Tail(phase)
def rotate_north(x,y,h):
    for _ in range(h):x,y=y,-x
    return x,y
def check(seed,t):
    board={(x,y):c for x,y,c in seed};p=(0,0);h=0;reads=[];seen=set()
    for i in range(t):
        c=board.get(p,0);reads.append(c);seen.add(p);board[p]=(c+1)%4; h=step(c,h)
        dx,dy=MOVES[h];p=(p[0]+dx,p[1]+dy)
    b={rotate_north(x-p[0],y-p[1],h):c for (x,y),c in board.items() if c!=0}
    found=[]
    for phase in range(384):
        z=tail(phase)
        if any(b.get(pos,0)!=v for pos,v in z.required.items()): continue
        if any(z.at(pos) not in (None,v) for pos,v in b.items()):continue
        j=t;ph=phase
        while j and reads[j-1]==WORD[(ph-1)%384]:
            j-=1;ph=(ph-1)%384
        found.append((j,ph))
    return found
if __name__=='__main__':
    import sys
    if len(sys.argv)>1:
        for k,t,seed in json.loads(Path(sys.argv[1]).read_text()):
            result=check(seed,t);assert len(seed)<=k and any(j==t for j,phase in result);print(k,t,seed,result)
    else:
        for line in Path('data/published-minimisers.txt').read_text().splitlines():
            if not line.startswith('k='):continue
            k,t=map(int,re.match(r'k=(\d+) onset=(\d+)',line).groups())
            seed=[tuple(map(int,v.split(','))) for v in line.split(' seed=')[1].split(';')] if k else []
            result=check(seed,t);assert any(j==t for j,_ in result)
            print(k,t,result)
        assert check([],10)==[]
        print('Known negative blank at time 10 rejected')
