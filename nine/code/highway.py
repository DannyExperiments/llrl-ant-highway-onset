"""Extract a verified infinite first-read model for all 384 phases.

Output rows describe a ray (x,y)+i*(dx,dy), i>=0. Points with explicit
nonzero requirements follow. All points off every ray remain free.
"""
from collections import defaultdict
from itertools import pairwise
from pathlib import Path
import sys

PERIOD = 384
D = ((0,-1), (1,0), (0,1), (-1,0))
def advance(board, state):
    x,y,d=state
    c=board.get((x,y),0)
    if c==3:
        del board[x,y]
    else:
        board[x,y]=c+1
    d=(d+(1 if c==2 else -1))%4
    return (x+D[d][0], y+D[d][1], d), c

def template(word):
    x=y=d=0
    reads=defaultdict(list)
    for i,c in enumerate(word):
        reads[x,y].append((i,c))
        d=(d+(1 if c==2 else -1))%4
        x+=D[d][0]
        y+=D[d][1]
    dx,dy=x,y
    assert d==0 and dx!=0
    def key(x,y):
        n=x//dx
        return (x-n*dx,y-n*dy),n
    lines=defaultdict(dict)
    for p,events in reads.items():
        anchor,n=key(*p)
        lines[anchor][n]=events
    rays=[]
    painted={}
    for (ax,ay),blocks in sorted(lines.items()):
        lo,hi=min(blocks),max(blocks)
        rays.append((ax+lo*dx,ay+lo*dy))
        for n in range(lo,hi+1):
            # On the n-th cell of a ray, larger block indices arrive earlier.
            events=[c for j in sorted(blocks,reverse=True) if j<=n for _,c in blocks[j]]
            assert all((a+1)%4==b for a,b in pairwise(events))
            if events[0]:
                painted[ax+n*dx,ay+n*dy]=events[0]
            if n==hi:
                assert events[0]==0  # whole stable tail has the same events
    def required(x,y):
        anchor,n=key(x,y)
        if anchor not in lines or n<min(lines[anchor]):
            return None
        return painted.get((x,y),0)
    return (dx,dy),rays,painted,required

def main(dest):
    board={}
    state=(0,0,0)
    history=[]
    start=256241
    for i in range(start):
        state,c=advance(board,state)
        history.append(c)
    board0=board.copy()
    x0,y0,d0=state
    word=[]
    for i in range(PERIOD):
        state,c=advance(board,state)
        word.append(c)
    assert len({tuple(word[h:]+word[:h]) for h in range(PERIOD)})==PERIOD
    assert history[-1]!=word[-1]
    with dest.open('w') as out:
        for phase in range(PERIOD):
            w=word[phase:]+word[:phase]
            (dx,dy),rays,paint,req=template(w)
            print(phase,dx,dy,w[-1],len(rays),len(paint),file=out)
            for x,y in rays:
                print(x,y,file=out)
            for (x,y),c in sorted(paint.items()):
                print(x,y,c,file=out)
            if phase==0:
                def local(x,y):
                    x-=x0
                    y-=y0
                    for _ in range(d0):
                        x,y=y,-x
                    return x,y
                seen={local(x,y):c for (x,y),c in board0.items()}
                assert all(req(*p) in (None,c) for p,c in seen.items())
                assert all(seen.get(p,0)==c for p,c in paint.items())
    print("blank_onset",start,"primitive_period",len(word),"blank_state_at_onset",x0,y0,d0,"phases",PERIOD)
if __name__=='__main__':
    main(Path(sys.argv[1]))
