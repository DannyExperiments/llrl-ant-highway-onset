#include "adapt_bound.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <map>
#include <set>
#include <stdexcept>
#include <tuple>
#include <vector>
using namespace std;
using Seed=vector<tuple<int,int,int>>;
struct Search {
    int T,K,S,O,phase,preceding;
    vector<int8_t> cells;
    int hist[4][4]{};
    int direction[4]{};
    vector<uint64_t> levels;
    uint64_t nodes=0;
    map<int,pair<int,set<Seed>>> solutions;
    vector<int> active;
    vector<int> index;
    PartialTable costs;
    TileBound tiles;
    int ceiling, forced=0;
    static int least(int mask){return __builtin_ctz(mask);}
    static bool interesting(int mask){return mask!=1 && mask!=15;}
    Search(int t,int k,int lambda,int parts):T(t),K(k),S(2*max(32,t+16)+1),O(S/2),cells(S*S),levels(t+1),index(S*S,-1),costs(lambda,parts),tiles(costs,S,O),ceiling(t) {
        direction[0]=-S; direction[1]=1; direction[2]=S; direction[3]=-1;
    }
    int pack(int x,int y) const {return (y+O)*S+x+O;}
    static int residue(int x,int y){return (x&1)+2*(y&1);}
    void add(int p){index[p]=active.size();active.push_back(p);}
    void erase(int p){int j=index[p];active[j]=active.back();index[active[j]]=j;active.pop_back();index[p]=-1;}
    void replace(int p,int r,int before,int after){
        tiles.change(p,before,after);
        int old=least(before),neo=least(after);
        if(old){--hist[r][old];--forced;}
        if(neo){++hist[r][neo];++forced;}

        cells[p]=after;
    }
    void collect_seed(int depth,const Seed& seed) {
        int paint=seed.size();
        auto it=solutions.find(paint);
        if(it!=solutions.end() && depth>it->second.first)return;
        if(it==solutions.end())it=solutions.emplace(paint,make_pair(depth,set<Seed>())).first;
        if(depth<it->second.first){it->second.first=depth;it->second.second.clear();}

        if(it->second.second.insert(seed).second){
            cout<<"HIT "<<phase<<" "<<depth<<" "<<paint;
            for(auto [u,v,c]:seed)cout<<" "<<u<<","<<v<<","<<c;
            cout<<endl;
        }
    }
    void enumerate(const vector<tuple<int,int,int>>& masks,size_t i,int missing,int depth,Seed& seed){
        if(i==masks.size()){collect_seed(depth,seed);return;}
        auto [x,y,mask]=masks[i];
        missing-=!(mask&1);
        for(int c=0;c<4;c++)if(mask&(1<<c)){
            if(c){
                if((int)seed.size()+1+missing>K)continue;
                seed.emplace_back(x,y,c);
            }
            enumerate(masks,i+1,missing,depth,seed);
            if(c)seed.pop_back();
        }
    }
    void collect(int x,int y,int d,int depth){
        bool relevant=false;
        for(int k=forced;k<=K;k++){
            auto it=solutions.find(k);
            if(it==solutions.end()||depth<=it->second.first)relevant=true;
        }
        if(!relevant)return;
        vector<tuple<int,int,int>> masks;
        for(int p=0;p<S*S;p++)if(interesting(cells[p])){
            int u=p%S-O-x,v=p/S-O-y;
            for(int i=0;i<d;i++){int w=u;u=v;v=-w;}
            masks.emplace_back(u,v,cells[p]);
        }
        sort(masks.begin(),masks.end());
        Seed seed;
        enumerate(masks,0,forced,depth,seed);
    }
    bool impossible(int r0,int d,int budget)const {
        // The first reverse update is one step behind (x,y). Successive updates
        // alternate axes, so each pair of coordinate parities occurs once per four.
        int axis=(d&1)?1:2;
        int order[4]={r0^axis,r0^3,r0^(axis^3),r0};
        int mandatory=0;
        for(int i=0;i<4;i++){
            int left=(budget+3-i)/4;
            int r=order[i];
            for(int c=1;c<=3;c++){
                int n=hist[r][c];
                int erase=min(n,left/c);
                left-=erase*c;
                mandatory+=n-erase;
            }
        }
        return mandatory>K;
    }
    void dfs(int p,int x,int y,int d,int depth) {
        ++nodes;++levels[depth];
        if(forced<=K)collect(x,y,d,depth);
        if(depth==ceiling || impossible(residue(x,y),d,ceiling-depth) || tiles.impossible(p,ceiling-depth,K))return;
        int saved=tiles.usingParts;
        if(tiles.enabled && (depth==6||depth==16))tiles.choose(p,depth==6?9:tiles.table.nParts);
        int q=p-direction[d];
        int u=x-(d==1)+(d==3),v=y+(d==0)-(d==2);
        int before=cells[q],r=residue(u,v);
        int pre=(before>>1)|((before&1)<<3);
        if(depth==0)pre&=~(1<<preceding);
        for(int right=0;right<=1;right++){
            int after=pre&(right?4:11);
            if(!after)continue;
            replace(q,r,before,after);
            dfs(q,u,v,(d+(right?3:1))%4,depth+1);
            replace(q,r,after,before);
        }
        tiles.usingParts=saved;
    }
    void run(istream& in,int first,int last){
        int dx,dy,nr,nc;
        while(in>>phase>>dx>>dy>>preceding>>nr>>nc){
            tiles.enabled=false;
            fill(cells.begin(),cells.end(),15);forced=0;active.clear();fill(index.begin(),index.end(),-1);
            for(auto &row:hist)fill(begin(row),end(row),0);
            for(int i=0;i<nr;i++){
                int x,y;in>>x>>y;
                if(abs(x)>=O||abs(y)>=O)throw runtime_error("outside envelope");
                while(abs(x)<=O&&abs(y)<=O){cells[pack(x,y)]=1;x+=dx;y+=dy;}
            }
            for(int i=0;i<nc;i++){
                int x,y,c;in>>x>>y>>c;int p=pack(x,y);
                assert(cells[p]==1);replace(p,residue(x,y),1,1<<c);
            }
            if(phase<first||phase>last)continue;
            int before=cells[pack(0,1)];
            int pre=(before>>1)|((before&1)<<3);
            if(pre&~(1<<preceding))tiles.init(cells,pack(0,0));
            uint64_t prev=nodes;
            dfs(pack(0,0),0,0,0,0);
            cout<<"PHASE "<<phase<<" "<<nodes-prev<<endl;
        }
        for(auto &[num,result]:solutions){
            cout<<"MIN "<<num<<" "<<result.first<<" "<<result.second.size()<<"\n";
            for(auto &s:result.second){
                cout<<"SEED "<<num<<" "<<result.first;
                for(auto [x,y,c]:s)cout<<" "<<x<<","<<y<<","<<c;
                cout<<"\n";
            }
        }
        cout<<"TOTAL "<<nodes<<"\nLEVEL";
        for(auto n:levels)cout<<" "<<n;
        cout<<"\n";
    }
};
int main(int argc,char**argv){
    if(argc<4){cerr<<"reverse PHASE_FILE DEPTH BUDGET [FIRST LAST]\n";return 1;}
    ifstream in(argv[1]);
    if(!in)throw runtime_error("phase file unavailable");
    int depth=stoi(argv[2]),budget=stoi(argv[3]);
    Search search(depth,budget,argc>6?stoi(argv[6]):5,argc>7?stoi(argv[7]):3);
    search.run(in,argc>4?stoi(argv[4]):0,argc>5?stoi(argv[5]):383);
}
