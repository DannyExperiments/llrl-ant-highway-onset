#include <cstdint>
#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>
#include <algorithm>
#include <cassert>
#include <fstream>
#include <iostream>
#include <tuple>
#include <vector>

using namespace std;
constexpr int N=85, O=42;
constexpr int dx[4]={0,1,0,-1}, dy[4]={1,0,-1,0};
int board[N][N], phase_id, max_depth, budget;
unsigned long long calls, solutions;
int best;
using Entry=tuple<int,int,int>;
void emit(const vector<Entry>& candidates,int i,vector<Entry>& cells,int t){
    if(i==(int)candidates.size()){
        ++solutions;best=min(best,t);
        cout<<"seed "<<budget<<" "<<t<<" "<<phase_id<<" "<<cells.size();
        for(auto [a,b,c]:cells)cout<<" ("<<a<<","<<b<<","<<c<<")";
        cout<<"\n";return;
    }
    auto [a,b,m]=candidates[i];
    if(m&1)emit(candidates,i+1,cells,t);
    if((int)cells.size()>=budget)return;
    for(int c=1;c<4;++c)if(m&(1<<c)){
        cells.emplace_back(a,b,c);emit(candidates,i+1,cells,t);cells.pop_back();
    }
}

struct Score {uint8_t c,a,e,f;};
struct Tile {int key;Score weight;};
struct Loc {Tile *tile; int base;};
constexpr int V=24, K=3;
int pw[12],dig[16],word[384];
const Score* table;
struct View {
    Loc map[N][N];Tile tiles[32][32];
    int sum, hist[64];unsigned long long occupied;
    void count(int coupon,int amount) {
        hist[coupon]+=amount;
        if(hist[coupon])occupied|=1ULL<<coupon;else occupied&=~(1ULL<<coupon);
    }
    void init(int w,int ox,int oy) {
        int height=12/w;
        for(auto &row:tiles)for(auto &t:row){t.key=244140624;t.weight={};}
        for(int x=0;x<N;++x)for(int iy=0;iy<N;++iy){
            int y=N-1-iy,ix=(x+ox)/w,jy=(y+oy)/height;
            int x0=ix*w-ox,y0=jy*height-oy;
            int a=x-x0,b=y-y0;
            int j=w==3?a+3*b:(3-a)*3+b;
            if((x0+y0)&1)j=11-j;
            auto &tile=tiles[ix][jy];
            map[x][iy]={&tile,pw[j]};
            tile.key+=(dig[board[x][iy]]-4)*pw[j];
        }
        sum=0;occupied=0;fill(begin(hist),end(hist),0);
        for(auto &row:tiles)for(auto &tile:row){
            auto z=tile.weight=table[tile.key];sum+=z.c;count(z.c-z.a,1);
        }
    }
    void replace(Tile *tile,Score z) {
        auto old=tile->weight;
        sum+=z.c-old.c;
        int a=old.c-old.a,b=z.c-z.a;
        if(a!=b){count(a,-1);count(b,1);}
        tile->weight=z;
    }
    int bound(int x,int y)const{
        auto z=map[x][y].tile->weight;
        return sum+z.e-z.c-max(63-__builtin_clzll(occupied),z.e-z.f);
    }
};
View views[V+2];long long phase_nodes;int start_phase,end_phase;

int view_width[V],oxv[V],oyv[V];
// At the split choose a disjoint sequence of stripes of variable width/height.
// Each stripe picks its own tile orientation and its own lateral offset.
void striped(int axis,int x,int iy){
    int reward[N+8][V]={};
    int endx=x,endy=N-1-iy;
    for(int v=0;v<V;v++){
        int w=view_width[v],h=12/w;
        for(int a=0;a*w-oxv[v]<N;++a)for(int b=0;b*h-oyv[v]<N;++b){
            int j=(axis==0?b*h-oyv[v]:a*w-oxv[v])+4;
            auto z=views[v].tiles[a][b].weight;
            int c=z.c;
            if(a==(endx+oxv[v])/w && b==(endy+oyv[v])/h)c=z.e;
            reward[j][v]+=c;
        }
    }
    int policy[N+8]={},value[N+9]={};
    for(int j=N+3;j>=0;--j){
        int best=-1;
        for(int v=0;v<V;++v){
            int stride=axis==0?12/view_width[v]:view_width[v];
            int off=axis==0?oyv[v]:oxv[v];
            if((j-4+off)%stride)continue;
            int q=reward[j][v]+value[min(N+4,j+stride)];
            if(q>best){best=q;policy[j]=v;}
        }
        value[j]=best;
    }
    int v_at[N];int stripe_at[N];int stripe=0;
    for(int j=0;j<N+4;){
        int v=policy[j],stride=axis==0?12/view_width[v]:view_width[v];
        for(int a=max(0,j-4);a<min(N,j-4+stride);++a){v_at[a]=v;stripe_at[a]=stripe;}
        j+=stride;++stripe;
    }
    auto &out=views[V+axis];out.sum=0;out.occupied=0;fill(begin(out.hist),end(out.hist),0);
    for(auto &row:out.tiles)for(auto &t:row)t.key=-1;
    for(int a=0;a<N;a++)for(int b=0;b<N;b++){
        int direction=axis==0?N-1-b:a;
        int v=v_at[direction],z=stripe_at[direction],w=view_width[v];
        auto loc=views[v].map[a][b];
        int cross=axis==0?(a+oxv[v])/w:(N-1-b+oyv[v])/(12/w);
        Tile *tile=&out.tiles[z][cross];out.map[a][b]={tile,loc.base};
        if(tile->key<0){*tile=*loc.tile;out.sum+=tile->weight.c;out.count(tile->weight.c-tile->weight.a,1);}
    }
}
void visit(int x,int y,int h,int n,int t,const int *ids,int nv) {
    ++calls;
    if(n<=budget){
        vector<Entry> candidates,cells;
        for(int i=0;i<N;++i)for(int j=0;j<N;++j)if(board[i][j]!=15 && board[i][j]!=1) {
            int a=i-x,b=j-y;
            for(int z=0;z<h;++z){int v=a; a=-b;b=v;}
            candidates.emplace_back(a,-b,board[i][j]);
        }
        sort(candidates.begin(),candidates.end());emit(candidates,0,cells,t);
    }
    if(t==max_depth || n-(max_depth-t)>budget)return;
    int threshold=max_depth-t+4*budget;
    for(int i=0;i<nv;++i)if(views[ids[i]].bound(x,y)>threshold)return;
    int top[K];
    if(t==9 && nv>K){
        int temp[V];copy(ids,ids+nv,temp);
        partial_sort(temp,temp+K,temp+nv,[&](int a,int b){return views[a].bound(x,y)>views[b].bound(x,y);});
        striped(0,x,y);striped(1,x,y);top[0]=V;top[1]=V+1;top[2]=temp[0];nv=K;ids=top;
    }
    int u=x-dx[h],v=y-dy[h],&val=board[u][v],after=val;
    int before=(after>>1)|((after&1)<<3);
    if(t==0)before&=~(1<<word[(phase_id+383)%384]);
    for(int right=0;right<=1;++right){
        int m=before&(right?4:11);
        if(!m)continue;
        int diff=dig[m]-dig[after];
        Score old[V];
        if(diff)for(int i=0;i<nv;++i){
            auto &view=views[ids[i]];auto loc=view.map[u][v];
            old[i]=loc.tile->weight;loc.tile->key+=diff*loc.base;
            view.replace(loc.tile,table[loc.tile->key]);
        }
        val=m;
        visit(u,v,(h+(right?3:1))%4,n+(!(m&1))-(!(after&1)),t+1,ids,nv);
        if(diff)for(int i=0;i<nv;++i){
            auto &view=views[ids[i]];auto loc=view.map[u][v];
            loc.tile->key-=diff*loc.base;view.replace(loc.tile,old[i]);
        }
    }
    val=after;
}
int main(int argc,char**argv){
    assert(argc==6);
    start_phase=stoi(argv[3]);end_phase=stoi(argv[4]);
    int fd=open(argv[5],O_RDONLY);assert(fd>=0 && lseek(fd,0,SEEK_END)==976562500);
    table=(const Score*)mmap(nullptr,976562500,PROT_READ,MAP_PRIVATE,fd,0);assert(table!=MAP_FAILED);
    pw[0]=1;for(int i=1;i<12;++i)pw[i]=5*pw[i-1];
    for(int m=1;m<16;++m)dig[m]=(m&(m-1))?4:__builtin_ctz(m);
    ifstream wi("../../claim/word.txt");char wc;for(int &w:word){wi>>wc;w=wc-'0';assert(w>=0 && w<=3);}
    budget=stoi(argv[1]);max_depth=stoi(argv[2]);best=max_depth+1;
    assert(max_depth>=0 && max_depth<=2*O-2);
    ifstream in("phases.dat");assert(in);
    int phase_count=0;
    int a,b,groups,initial;
    while(in>>phase_id>>a>>b>>groups>>initial) {
        assert(phase_id==phase_count++ && initial+max_depth<128);
        for(auto&r:board)fill(begin(r),end(r),15);
        for(int i=0;i<groups;i++){
            int rx,ry,l;in>>rx>>ry>>l;
            for(;l<=O+5;++l){
                int x=rx+a*l,y=ry+b*l;
                if(abs(x)<=O&&abs(y)<=O)board[x+O][y+O]=1;
            }
        }
        for(int i=0;i<initial;i++){
            int x,y,c;in>>x>>y>>c;assert(board[x+O][y+O]==1);board[x+O][y+O]=1<<c;
        }
        if(phase_id<start_phase||phase_id>end_phase)continue;
        int ids[V],v=0;
        for(int w:{3,4})for(int a=0;a<w;++a)for(int b=0;b<12/w;++b){
            ids[v]=v;view_width[v]=w;oxv[v]=a;oyv[v]=b;views[v++].init(w,a,b);
        }
        auto before=calls;
        visit(O,O,0,initial,0,ids,V);
        cout<<"phase "<<phase_id<<" nodes "<<calls-before<<endl;
    }
    assert(phase_count==384);
    cout<<"budget "<<budget<<" horizon "<<max_depth<<" nodes "<<calls<<" matches "<<solutions<<" best "<<best<<"\n";
}
