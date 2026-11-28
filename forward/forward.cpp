#include <algorithm>
#include <array>
#include <cassert>
#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
using namespace std;
constexpr int W=512,O=W*256+256,P=384,L=5;
constexpr int v[4]={-W,1,W,-1};
struct Cell{int x,y,c;};
struct Fixed{int offset,c;};
struct Tail {
    vector<Cell> nonzero;
    vector<Cell> rays;
    int dx,dy;
    vector<Fixed> required[4];
    char domain[W*W];
};
static Tail tail[P];
static unsigned char b[W*W],allowed[W*W];
static int touched[256],nt,paint[256],np;
static int K,T,shardbits,lo,hi;
static unsigned long long nodes,finished,leaves,passed;
static string w;
static array<vector<int>,1<<(2*L)> lookup;
static bool prefix[L+1][1<<(2*L)];
static int cmin(int m){return __builtin_ctz((unsigned)m);}
static int loc(int x,int y){return O+x+W*y;}
static void rotate(int &x,int &y,int heading) {
    for(int j=0;j<heading;j++){int a=x;x=-y;y=a;}
}
static int domain(int phase,int q,int p,int h){
    int x=q%W-p%W,y=q/W-p/W;
    rotate(x,y,(-h)&3);
    return tail[phase].domain[loc(x,y)];
}
static void printset(const vector<pair<int,int>>& masks,int phase) {
    cout<<"H "<<phase;
    for(auto [q,a]:masks)if(a!=1)cout<<" "<<q%W-W/2<<","<<q/W-W/2<<","<<a;
    cout<<"\n"<<flush;
    ++passed;
}
static void verify_at(int phase,int p,int h,bool concrete){
    int need=np;
    for(auto f:tail[phase].required[h]){
        int q=p+f.offset;
        if(concrete){if(b[q]!=f.c)return;}
        else {
            int a=allowed[q],c=(f.c-b[q]+cmin(a))&3;
            if(!(a&(1<<c)))return;
            if(c&&(a&1)&&++need>K)return;
        }
    }
    vector<pair<int,int>> masks;
    if(concrete){
        // A rare core-positive merits a full scan of the finite board. All
        // cells outside this representation are zero by the traveled radius.
        for(int q=0;q<W*W;q++)if(b[q]){
            int x=q%W-p%W,y=q/W-p/W;
            rotate(x,y,(-h)&3);
            if(abs(x)>240||abs(y)>240)continue;
            int req=tail[phase].domain[loc(x,y)];
            if(req>=0 && req!=b[q])return;
        }
        for(int i=0;i<np;i++){int q=paint[i];masks.emplace_back(q,allowed[q]);}
    }else{
        for(int j=0;j<nt;j++){
            int q=touched[j],a=allowed[q];
            int req=domain(phase,q,p,h);
            if(req>=0){
                int c=(req-b[q]+cmin(a))&3;
                if(!(a&(1<<c)))return;
                if(req==0&&c&&(a&1)&&++need>K)return;
                a=1<<c;
            }
            if(a!=1)masks.emplace_back(q,a);
        }
        for(auto f:tail[phase].required[h]){
            int q=p+f.offset;
            if(allowed[q]==15)masks.emplace_back(q,1<<f.c);
        }
    }
    printset(masks,phase);
}
static inline void concrete_finish(int n,int p,int h){
    ++finished;
    int changed[256],j=0;
    while(n++<T){
        int c=b[p];b[p]=(c+1)&3;changed[j++]=p;
        h=(h+(c==2?1:3))&3;p+=v[h];
    }
    int key=0;
    for(int i=0;i<L;i++){
        int c=b[p]; key=4*key+c;
        if(!prefix[i+1][key])goto restore;
        b[p]=(c+1)&3;changed[j++]=p;
        h=(h+(c==2?1:3))&3;p+=v[h];
    }
    for(int phase:lookup[key])verify_at(phase,p,h,true);
restore:
    while(j){int q=changed[--j];b[q]=(b[q]+3)&3;}
}
static void suffix(int j,int key,int p,int h){
    if(j==L){for(int phase:lookup[key])verify_at(phase,p,h,false);return;}
    int a=allowed[p],old=b[p],base=cmin(a);
    int options=(np==K&&(a&1))?1:a;
    if(a==15)touched[nt++]=p;
    while(options){
        int start=cmin(options);options&=options-1;
        int c=(old+start-base)&3,k=4*key+c;
        if(!prefix[j+1][k])continue;
        bool added=(a&1)&&start;
        if(added)paint[np++]=p;
        allowed[p]=1<<start;b[p]=(c+1)&3;
        int g=(h+(c==2?1:3))&3;
        suffix(j+1,k,p+v[g],g);
        if(added)--np;
    }
    allowed[p]=a;b[p]=old;
    if(a==15)--nt;
}
static void explore(int n,int p,int h,int shard){
    if(n==shardbits && (shard<lo||shard>=hi))return;
    ++nodes;
    if(np==K && n>=shardbits){concrete_finish(n,p,h);return;}
    if(n==T){++leaves;suffix(0,0,p,h);return;}
    int a=allowed[p],old=b[p],base=cmin(a);
    int rightseed=(2-old+base)&3;
    int rightbit=1<<rightseed;
    int options=(np==K&&(a&1))?1:a;
    if(a==15)touched[nt++]=p;
    for(int side=0;side<2;side++){
        int m=options&(side?rightbit:~rightbit);
        if(!m)continue;
        int c=cmin(m);
        bool added=(a&1)&&c;
        if(added){assert(!(m&(m-1)));paint[np++]=p;}
        allowed[p]=m;b[p]=(old+c-base+1)&3;
        int g=(h+(side?1:3))&3;
        explore(n+1,p+v[g],g,n<shardbits?2*shard+side:shard);
        if(added)--np;
    }
    allowed[p]=a;b[p]=old;
    if(a==15)--nt;
}
int main(int argc,char**argv){
    if(argc!=3&&argc!=6){cerr<<"forward k T [first_turns shard_from shard_to]\n";return 2;}
    K=atoi(argv[1]);T=atoi(argv[2]);
    if(T>200||K>30)return 2;
    if(argc==6){shardbits=atoi(argv[3]);lo=atoi(argv[4]);hi=atoi(argv[5]);}
    else {lo=0;hi=1;}
    fill(begin(allowed),end(allowed),15);
    ifstream("word.txt")>>w;
    for(int i=0;i<P;i++){
        int key=0;
        for(int j=0;j<L;j++){key=4*key+w[(i+j)%P]-'0';prefix[j+1][key]=true;}
        lookup[key].push_back((i+L)%P);
    }
    ifstream in("rays.txt");
    for(int i=0;i<P;i++){
        int f,dx,dy,nray,nfin;in>>f>>dx>>dy>>nray>>nfin;assert(f==i);
        auto &t=tail[i];
        fill(begin(t.domain),end(t.domain),-1);t.dx=dx;t.dy=dy;
        for(int j=0;j<nray;j++){
            int x,y;in>>x>>y;
            while(abs(x)<W/2-1&&abs(y)<W/2-1){t.domain[loc(x,y)]=0;x+=dx;y+=dy;}
        }
        for(int j=0;j<nfin;j++){
            Cell c;in>>c.x>>c.y>>c.c;t.domain[loc(c.x,c.y)]=c.c;
            if(!c.c)continue;
            t.nonzero.push_back(c);
            for(int h=0;h<4;h++){int x=c.x,y=c.y;rotate(x,y,h);t.required[h].push_back({x+W*y,c.c});}
        }
        for(auto &r:t.required)stable_sort(r.begin(),r.end(),[](auto a,auto b){return a.c>b.c;});
    }
    cout<<"forward k "<<K<<" T "<<T<<" shardbits "<<shardbits<<" lo "<<lo<<" hi "<<hi<<"\n"<<flush;
    auto tic=chrono::steady_clock::now();
    explore(0,O,0,0);
    auto sec=chrono::duration<double>(chrono::steady_clock::now()-tic).count();
    cout<<"done nodes "<<nodes<<" deterministic "<<finished<<" partialleaves "<<leaves<<" blocks "<<passed<<" wall "<<sec<<"\n";
}
