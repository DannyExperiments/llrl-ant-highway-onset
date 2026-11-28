from collections import defaultdict
from pathlib import Path
import json, sys
claim=Path(__file__).resolve().parents[2]/'claim'
W=tuple(map(int,(claim/'word.txt').read_text().strip()))
U=[(0,1),(1,0),(0,-1),(-1,0)]
P=len(W)

def orbit(x,y,D):
    # x-coordinate chooses a canonical representative with 0 <= rx < |Dx|.
    a,b=D
    rx=x%abs(a)
    level=(x-rx)//a
    return (rx,y-level*b),level

def phase(s):
    x=y=h=0
    sites={}
    for i in range(P):
        c=W[(s+i)%P]
        if (x,y) not in sites:
            sites[x,y]=[c,0]
        start,n=sites[x,y]
        assert (start+n)%4==c
        sites[x,y][1]+=1
        h=(h+(1 if c==2 else -1))%4
        a,b=U[h]
        x+=a; y+=b
    D=x,y
    assert h==0 and abs(x)==abs(y)==4
    groups=defaultdict(dict)
    for (x,y),(c,n) in sites.items():
        key,l=orbit(x,y,D)
        groups[key][l]=(c,n)
    support={}
    lower={}
    for key,values in groups.items():
        levels=sorted(values)
        lower[key]=levels[0]
        for idx,l in enumerate(levels):
            c,n=values[l]
            if idx:
                assert (c+n)%4==values[levels[idx-1]][0]
            if idx+1==len(levels):
                assert c==0
            elif c:
                for r in range(l,levels[idx+1]):
                    support[key[0]+r*D[0],key[1]+r*D[1]]=c
    return D,lower,support

def color(p,m):
    D,lower,support=m
    key,l=orbit(*p,D)
    if key in lower and l>=lower[key]:
        return support.get(p,0)
    return -1

def dump(models):
    for s,m in enumerate(models):
        D,lower,support=m
        assert all(max(abs(x),abs(y))<40 for x,y in support)
        print(s,D[0],D[1],len(lower),len(support))
        for (x,y),l in sorted(lower.items()): print(x,y,l)
        for (x,y),c in sorted(support.items()): print(x,y,c)

def turn(p,h):
    x,y=p
    for _ in range(h%4):
        x,y=y,-x
    return x,y

def verify_board(board,p,h,m):
    _,_,support=m
    for q,c in support.items():
        a,b=turn(q,h)
        if board.get((a+p[0],b+p[1]),0)!=c: return False
    for (x,y),c in board.items():
        val=color(turn((x-p[0],y-p[1]),-h),m)
        if val>=0 and val!=c: return False
    return True

def simulate(seed,limit,models):
    grid={(x,y):c for x,y,c in seed}
    x=y=h=0
    seen=[]
    for i in range(limit+P):
        c=grid.get((x,y),0)
        seen.append(c)
        grid[x,y]=(c+1)%4
        if c==3: del grid[x,y]
        h=(h+(1 if c==2 else -1))%4
        a,b=U[h]; x+=a; y+=b
    seq=bytes(seen)
    matches=[]
    for s,m in enumerate(models):
        needle=bytes(W[s:]+W[:s])
        j=seq.find(needle)
        while 0<=j<=limit:
            matches.append((j,s))
            j=seq.find(needle,j+1)
    if not matches:return None
    grid={(x,y):c for x,y,c in seed}
    x=y=h=t=0
    for j,s in sorted(matches):
        while t<j:
            c=grid.get((x,y),0); grid[x,y]=(c+1)%4
            if c==3:del grid[x,y]
            h=(h+(1 if c==2 else -1))%4
            a,b=U[h]; x+=a; y+=b; t+=1
        if verify_board(grid,(x,y),h,models[s]): return j,s,(x,y),h
    return None

M=list(map(phase,range(P)))
assert len(set(W[i:]+W[:i] for i in range(P)))==384
if __name__=='__main__':
    if sys.argv[1]=='dump':dump(M)
    else:
        for k,t,seed in json.loads((claim/'seeds.json').read_text()):
            ans=simulate([(x,-y,c) for x,y,c in seed],t,M)
            assert ans and ans[0]==t,(k,ans)
            print(k,ans)
        ans=simulate([],257000,M)
        assert ans
        print('blank',ans)
        negative=simulate([],35,M)
        assert negative is None
        print('negative: blank through update 35',negative)
        # A nonzero cell far along the planted seed's future sweep leaves its
        # first full period untouched, but must invalidate the exact certificate.
        k,t,source=json.loads((claim/'seeds.json').read_text())[0]
        seed=[(x,-y,c) for x,y,c in source]
        _,s,entry,h=simulate(seed,t,M)
        a,b=turn(M[s][0],h)
        far=(entry[0]+10000*a,entry[1]+10000*b,1)
        assert color(turn((far[0]-entry[0],far[1]-entry[1]),-h),M[s])==0
        poisoned=simulate(seed+[far],t,M)
        assert poisoned is None
        print('negative: planted seed with a painted far-sweep site',poisoned)
        for k,t,source in json.loads((claim/'seeds.json').read_text()):
            reported=(Path(__file__).parent/f'k{k}.txt').read_text().splitlines()
            expect=f'seed {k} {t} 263 {k} '+ ' '.join('(%d,%d,%d)'%tuple(c) for c in sorted(source))
            assert len(reported)==2 and reported[0]==expect
            assert reported[1].endswith(f'matches 1 best {t}')
            print('enumeration matches supplied seed',k)
