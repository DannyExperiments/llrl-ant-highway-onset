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
struct Cell {int x,y,c;};
Cell positive[128];
int pos_idx[N][N];
int region(int x,int y){return (x%2)*2+y%2;}
// Relax all route constraints except the available updates by parity class,
// axis reach and minimum revisits. This can only increase the erase capacity.
bool achievable(int x,int y,int h,int n,int r) {
    if(n<=budget) return true;
    int quota[4]={r/4,r/4,r/4,r/4};
    int xx=x,yy=y,axis=h%2;
    for(int j=0;j<r%4;++j){
        if(axis==0)yy^=1;else xx^=1;
        ++quota[region(xx,yy)];axis^=1;
    }
    int hist[4][4]={};
    for(int i=0;i<n;++i){
        auto p=positive[i];
        int ax=abs(p.x-x), ay=abs(p.y-y);
        int reach=r-4*(p.c-1);
        if (ax>(reach+(h%2==1))/2 || ay>(reach+(h%2==0))/2 || reach<1)continue;
        ++hist[region(p.x,p.y)][p.c];
    }
    int possible=0;
    for(int i=0;i<4;++i) for(int c=1;c<4;++c){
        int take=min(hist[i][c],quota[i]/c);possible+=take;quota[i]-=c*take;
    }
    return n-possible<=budget;
}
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
void visit(int x,int y,int h,int n,int t) {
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
    if(t==max_depth || n-(max_depth-t)>budget || !achievable(x,y,h,n,max_depth-t))return;
    int u=x-dx[h], v=y-dy[h];
    int &val=board[u][v], after=val;
    int before=(after>>1)|((after&1)<<3);
    int oldcost=(after&1)==0, idx=pos_idx[u][v];
    for(int right=0;right<=1;++right){
        int m=before&(right?4:11);
        if(!m)continue;
        int newcost=(m&1)==0;
        if(oldcost && !newcost && idx!=n-1){
            positive[idx]=positive[n-1];pos_idx[positive[idx].x][positive[idx].y]=idx;
        } else if(!oldcost && newcost) {
            positive[n]={u,v,__builtin_ctz((unsigned)m)};pos_idx[u][v]=n;
        } else if(oldcost && newcost)positive[idx].c=__builtin_ctz((unsigned)m);
        val=m;
        visit(u,v,(h+(right?3:1))%4,n-oldcost+newcost,t+1);
        if(oldcost && !newcost){
            if(idx!=n-1){positive[n-1]=positive[idx];pos_idx[positive[idx].x][positive[idx].y]=n-1;}
            positive[idx]={u,v,__builtin_ctz((unsigned)after)};pos_idx[u][v]=idx;
        } else if(oldcost)positive[idx].c=__builtin_ctz((unsigned)after);
    }
    val=after;
}
int main(int argc,char**argv){
    assert(argc==3);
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
            int x,y,c;in>>x>>y>>c;assert(board[x+O][y+O]==1);board[x+O][y+O]=1<<c;pos_idx[x+O][y+O]=i;positive[i]={x+O,y+O,c};
        }
        visit(O,O,0,initial,0);
    }
    assert(phase_count==384);
    cout<<"budget "<<budget<<" horizon "<<max_depth<<" nodes "<<calls<<" matches "<<solutions<<" best "<<best<<"\n";
}
