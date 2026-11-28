#pragma once
#include "tile34_cost.hpp"
#include <cstdlib>
struct Weight {uint8_t closed,start,end,both;};
#include <sys/mman.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdexcept>
struct PartialTable {
    static constexpr int W=3,H=4,N=12,FULL=244140625;
    int power[12]={1};
    Weight* data;
    int lambda,nParts;
    static int symbol(int mask){
        if((mask&(mask-1))==0)return __builtin_ctz(mask);
        return 4;
    }
    PartialTable(int lam,int parts):lambda(lam),nParts(parts){
        for(int i=1;i<12;i++)power[i]=5*power[i-1];
        const char *f=getenv("RECT_TABLE");
        int fd=open(f?f:"cache/rect5.bin",O_RDONLY);
        if(fd<0)throw std::runtime_error("rectangle table unavailable");
        if(lseek(fd,0,SEEK_END)!=(long)FULL*sizeof(Weight))throw std::runtime_error("rectangle table size");
        data=static_cast<Weight*>(mmap(nullptr,(long)FULL*sizeof(Weight),PROT_READ,MAP_SHARED,fd,0));
        if(data==MAP_FAILED)throw std::runtime_error("rectangle mmap");
        close(fd);
    }
};
struct TileBound {
    const PartialTable& table;int S;
    struct Link {int tile,power;};
    std::vector<std::array<Link,24>> links;
    std::vector<int> keys;
    std::vector<Weight> weights;
    int sums[24]{},disc[24][64]{},maxdisc[24]{},selected[24]{},usingParts=24;
    bool enabled=false;
    TileBound(const PartialTable& t,int side,int):table(t),S(side),links(S*S),keys(2*S*S),weights(2*S*S){
        for(int o=0;o<2;o++){
            int w=o?4:3,h=o?3:4;
            for(int y=0;y<=S-h;y++)for(int x=0;x<=S-w;x++){
                int q=o*S*S+y*S+x,g=12*o+(y%h)*w+(x%w);
                for(int v=0;v<h;v++)for(int u=0;u<w;u++){
                    int j=o?(3-u)*3+v:v*3+u;
                    if((x+y)&1)j=11-j;
                    links[(y+v)*S+x+u][g]={q,table.power[j]};
                }
            }
        }
    }
    void init(const std::vector<int8_t>& cells,int){
        for(int i=0;i<24;i++){sums[i]=maxdisc[i]=0;std::fill(disc[i],disc[i]+64,0);selected[i]=i;}
        for(int o=0;o<2;o++){
            int w=o?4:3,h=o?3:4;
            for(int y=0;y<=S-h;y++)for(int x=0;x<=S-w;x++){
                int q=o*S*S+y*S+x,g=12*o+(y%h)*w+(x%w),key=0;
                for(int v=0;v<h;v++)for(int u=0;u<w;u++)
                    key+=links[(y+v)*S+x+u][g].power*PartialTable::symbol(cells[(y+v)*S+x+u]);
                keys[q]=key;auto b=weights[q]=table.data[key];
                int d=b.closed-b.start;
                sums[g]+=b.closed;++disc[g][d];maxdisc[g]=std::max(maxdisc[g],d);
            }
        }
        enabled=true;usingParts=24;
    }
    int score(int p,int g)const{
        auto w=weights[links[p][g].tile];
        return sums[g]-w.closed+w.end-std::max(maxdisc[g],w.end-w.both);
    }
    void choose(int p,int active){
        std::sort(selected,selected+usingParts,[&](int a,int b){return score(p,a)>score(p,b);});
        usingParts=std::min(active,usingParts);
    }
    void change(int p,int before,int after){
        if(!enabled)return;
        int delta=PartialTable::symbol(after)-PartialTable::symbol(before);
        if(!delta)return;
        for(int i=0;i<usingParts;i++){
            int g=selected[i];const auto &link=links[p][g];
            int q=link.tile,next=keys[q]+=delta*link.power;
            auto u=weights[q],v=weights[q]=table.data[next];
            sums[g]+=v.closed-u.closed;
            int od=u.closed-u.start,nd=v.closed-v.start;
            if(od!=nd){
                --disc[g][od];++disc[g][nd];
                maxdisc[g]=std::max(maxdisc[g],nd);
                while(disc[g][maxdisc[g]]==0)--maxdisc[g];
            }
        }
    }
    bool impossible(int p,int rem,int K)const{
        if(!enabled)return false;
        for(int i=0;i<usingParts;i++)if(score(p,selected[i])>rem+table.lambda*K)return true;
        return false;
    }
};
