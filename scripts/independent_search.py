"""Independent exact check. Run with Python >=3.10 from any directory."""
from pathlib import Path
from collections import defaultdict
from itertools import product
import json
root = Path(__file__).resolve().parents[1]
word = bytes(map(int,(root/"claim/word.txt").read_text().strip()))
seeds = sum((json.loads((root/"claim"/f).read_text()) for f in ("seeds.json","nine-candidate.json")),[])
D = [(0,-1),(1,0),(0,1),(-1,0)]  # south-positive world
def step(board,x,y,h):
    c=board.get((x,y),0)
    if c==3: del board[x,y]
    else: board[x,y]=c+1
    h=(h+(1 if c==2 else -1))%4
    return x+D[h][0],y+D[h][1],h,c

def tails():
    out=[]
    for s in range(384):
        w=word[s:]+word[:s]
        x=y=h=0
        sites=defaultdict(list)
        for c in w:
            sites[x,y].append(c)
            h=(h+(1 if c==2 else -1))%4
            a,b=D[h]; x+=a;y+=b
        dx,dy=x,y
        assert h==0 and abs(dx)==abs(dy)==4
        orbits=defaultdict(dict)
        for (x,y),cs in sites.items():
            q,r=divmod(x,abs(dx))
            n=q if dx>0 else -q
            orbits[r,y-n*dy][n]=cs
        shape={}; paint={}
        for (a,b),blocks in orbits.items():
            lo,hi=min(blocks),max(blocks)
            for i in range(lo,hi+1):
                reads=sum((blocks[j] for j in sorted(blocks,reverse=True) if j<=i),[])
                assert all((v+1)%4==z for v,z in zip(reads,reads[1:]))
                if reads[0]: paint[a+i*dx,b+i*dy]=reads[0]
            assert not reads[0]
            shape[a,b]=lo
        out.append((dx,dy,shape,paint))
    return out

def required(x,y,tail):
    dx,dy,shape,paint=tail
    q,r=divmod(x,abs(dx));n=q if dx>0 else -q
    lo=shape.get((r,y-n*dy))
    return None if lo is None or n<lo else paint.get((x,y),0)

def verify_seed(seed,t,allowed=True):
    board={(x,y):c for x,y,c in seed}; x=y=h=0; prev=None
    for i in range(t): x,y,h,prev=step(board,x,y,h)
    init=board.copy(); x0,y0,h0=x,y,h; reads=[];foot=set()
    for i in range(384):
        foot.add((x,y)); x,y,h,c=step(board,x,y,h);reads.append(c)
    rot=(word+word[:-1]).find(bytes(reads))
    assert rot>=0 and h==h0
    dx,dy=x-x0,y-y0
    align={(u-dx,v-dy):w for (u,v),w in board.items()}
    mismatch={p for p in init.keys()|align.keys() if init.get(p,0)!=align.get(p,0)}
    # Same x residue + perpendicular intercept iff in same D-orbit. Store the
    # most backward footprint coordinate, then test the oriented half-ray.
    starts={}
    for u,v in foot:
        key=(u%abs(dx),u*dy-v*dx)
        starts[key]=min(starts.get(key,10**15),u*dx)
    bad=[p for p in mismatch if p[0]*dx>=starts.get((p[0]%abs(dx),p[0]*dy-p[1]*dx),10**15)]
    assert (not bad)==allowed
    assert t==0 or prev!=word[rot-1]
    return (rot,x0,y0,dx,dy,len(mismatch),prev,word[rot-1])

def small(k,T,ts):
    # Nonzero-color masks of each forced site's smallest allowed color. Sites
    # cover [-22,22]^2: initial mandatory cells and the entire reverse path.
    O=22; W=45; M=O*W+O
    dirs=(-W,1,W,-1)
    def ind(x,y):return M+x+W*y
    parity=[sum(1<<ind(x,y) for x in range(-O,O+1) for y in range(-O,O+1)
                if (x%2)+2*(y%2)==s) for s in range(4)]
    # All geometrically reachable read positions starting with specified heading,
    # with a visit possible by time r. Later encounters at a cell are >=4 apart.
    relative={}
    for h,dr in enumerate(dirs):
        front={-dr}; hits={-dr};relative[h,0]=0
        for r in range(1,T+1):
            relative[h,r]=sum(1<<(M+j) for j in hits)
            a=1 if (r+h)%2 else W
            front={q+d for q in front for d in (a,-a)}
            hits.update(front)
    lowest=[0]+[(i&-i).bit_length()-1 for i in range(1,16)]
    rot=[(i//2)+(i%2)*8 for i in range(16)]
    one=[1<<i for i in range(W*W)]
    solutions=set(); calls=0
    for phase,(dx,dy,shape,paint) in enumerate(ts):
        b=[15]*(W*W)
        for x in range(-O,O+1):
            for y in range(-O,O+1):
                c=required(x,y,ts[phase])
                if c is not None:b[ind(x,y)]=1<<c
        assert all(-O<=x<=O and -O<=y<=O for x,y in paint)
        force=[0]*4
        for (x,y),c in paint.items():force[c]|=one[ind(x,y)]
        def dfs(p,h,n,depth):
            nonlocal calls
            calls+=1
            if n<=k:
                choices=[]
                for i,m in enumerate(b):
                    if m in (1,15): continue
                    x=i%W-p%W;y=i//W-p//W
                    for _ in range(h):x,y=y,-x
                    choices.append([(x,y,c) for c in range(4) if m>>c&1])
                for a in product(*choices):
                    used=tuple(sorted(t for t in a if t[2]))
                    if len(used)<=k:solutions.add((depth,phase,used))
            r=T-depth
            if r==0:return
            if n>k:
                # Max erase count per residue, using only geometrically possible
                # erasures; independent budgets per residue and greedy cheapest jobs.
                par=((p%W-O)%2)+2*((p//W-O)%2)
                ax=2 if h%2==0 else 1
                nr=(par^ax,par^3,par^(ax^3),par)
                quotas=[0]*4
                for j,f in enumerate(nr):quotas[f]=(r+3-j)//4
                savings=0;delta=p-M
                for c in (1,2,3):
                    nsteps=r-4*(c-1)
                    if nsteps<1:break
                    avail=relative[h,nsteps]
                    active=force[c] & ((avail<<delta) if delta>=0 else (avail>>-delta))
                    for j,pa in enumerate(parity):
                        count=min((pa&active).bit_count(),quotas[j]//c)
                        savings+=count;quotas[j]-=count*c
                if n-savings>k:return
            q=p-dirs[h];old=b[q];oldc=lowest[old];mask=rot[old]
            if depth==0:mask&=~(1<<word[(phase-1)%384])
            for m,change in ((mask&4,-1),(mask&11,1)):
                if not m:continue
                c=lowest[m];z=one[q]
                if oldc:force[oldc]^=z
                if c:force[c]^=z
                b[q]=m;dfs(q,(h+change)%4,n+int(c!=0)-int(oldc!=0),depth+1);b[q]=old
                if oldc:force[oldc]^=z
                if c:force[c]^=z
        dfs(M,0,len(paint),0)
    print("small row",k,T,"states",calls,"solutions",sorted(solutions),flush=True)
    expected=next(seed for size,t,seed in seeds if size==k)
    assert solutions=={(T,263,tuple(sorted(map(tuple,expected))))}

if __name__=="__main__":
    assert len(word)==384 and len({word[i:]+word[:i] for i in range(384)})==384
    ts=tails()
    for k,t,g in seeds+[[0,256241,[]]]:
        cert=verify_seed(g,t);print("tail",k,t,cert,flush=True)
        s,x,y,a,b,*_=cert
        verify_seed(g+[[x+10_000*a,y+10_000*b,1]],t,False)
        verify_seed(g+[[x-10_000*a,y-10_000*b,1]],t)
    print("onset-zero minimum",min(len(p) for *_,p in ts), "phases",[i for i,m in enumerate(ts) if len(m[-1])==12],flush=True)
    print("max required radius",max(max(abs(x),abs(y)) for *_,p in ts for x,y in p),flush=True)
    for k,T in [(11,8),(10,35)]:small(k,T,ts)
