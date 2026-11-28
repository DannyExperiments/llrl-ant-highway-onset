from collections import defaultdict
from pathlib import Path
MOVES=[(0,-1),(1,0),(0,1),(-1,0)]
def step(c,h):return (h+(1 if c==2 else -1))%4
def simulate(n, seeds=()):
    board={(x,y):c for x,y,c in seeds}
    p=(0,0);h=0;reads=[]
    for k in range(n):
        c=board.get(p,0);reads.append(c);board[p]=(c+1)%4
        h=step(c,h);dx,dy=MOVES[h];p=(p[0]+dx,p[1]+dy)
    return reads
def walk(word):
    p=(0,0);h=0;out=[]
    for c in word:
        out.append((p,c));h=step(c,h);dx,dy=MOVES[h];p=(p[0]+dx,p[1]+dy)
    return out,p,h

if __name__=='__main__':
    s=simulate(257400);t=256241;w=s[t:t+384];assert w*3==s[t:t+1152] and s[t-1]!=w[-1]
    Path('audit/word.txt').write_text(''.join(map(str,w))+'\n')
    print('blank checked through',len(s),'end pose per phase zero',walk(w)[1:])
    counts=[]
    for k in range(384):
        path,d,h=walk(w[k:]+w[:k]); seen={};req={};extra=0
        for j in range(14):
            new=0
            for (x,y),c in path:
                p=x+j*d[0],y+j*d[1]
                if p not in seen:
                    req[p]=c
                    new+=bool(c)
                elif seen[p]!=c:raise ValueError('inconsistent')
                seen[p]=(c+1)%4
            if new:extra=j
        counts.append((sum(c!=0 for c in req.values()),extra))
    print('origin phase weights',sorted(set(x for x,_ in counts)),'last first-nonzero repetition',max(y for _,y in counts))
