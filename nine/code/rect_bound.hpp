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
    const PartialTable &table;
    int S,O;
    std::vector<int> keys;
    std::vector<uint8_t> parity,group;
    std::vector<std::array<int,12>> candidates;
    int sums[12]{},disc[12][64]{},maxdisc[12]{},selected[12]{};
    bool enabled=false;
    TileBound(const PartialTable&t,int s,int o):table(t),S(s),O(o),keys(s*s),parity(s*s),group(s*s),candidates(s*s) {
        for(int p=0;p<S*S;p++){
            int x=p%S,y=p/S;
            parity[p]=(x+y)%2;
            group[p]=3*(y%4)+(x%3);
            if(x<2||y<3)continue;
            for(int j=0;j<12;j++)candidates[p][group[p-(j/3)*S-j%3]]=j;
        }
    }
    void init(const std::vector<int8_t>& cells,int center) {
        for(int i=0;i<12;i++){sums[i]=maxdisc[i]=0;std::fill(disc[i],disc[i]+64,0);}
        for(int y=0;y<S-3;y++)for(int x=0;x<S-2;x++){
            int p=y*S+x,key=0;
            for(int i=0;i<12;i++)key+=table.power[parity[p]?11-i:i]*PartialTable::symbol(cells[p+(i/3)*S+i%3]);
            keys[p]=key;
            auto w=table.data[key];int g=group[p],v=w.closed-w.start;
            sums[g]+=w.closed;disc[g][v]++;maxdisc[g]=std::max(maxdisc[g],v);
        }
        for(int i=0;i<12;i++)selected[i]=i;
        std::sort(selected,selected+12,[&](int a,int b){return score(center,a)>score(center,b);});
        enabled=true;
    }
    int score(int p,int g)const{
        int k=candidates[p][g];int q=p-(k/3)*S-k%3;
        auto w=table.data[keys[q]];
        return sums[g]-w.closed+w.end-std::max(maxdisc[g],w.end-w.both);
    }
    void change(int p,int before,int after){
        if(!enabled)return;
        int delta=PartialTable::symbol(after)-PartialTable::symbol(before);
        if(!delta)return;
        for(int i=0;i<table.nParts;i++){
            int g=selected[i],k=candidates[p][g],q=p-(k/3)*S-k%3;
            const auto *a=table.data;
            int old=keys[q],next=keys[q]+=delta*table.power[parity[q]?11-k:k];
            auto u=a[old],v=a[next];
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
        for(int i=0;i<table.nParts;i++)if(score(p,selected[i])>rem+table.lambda*K)return true;
        return false;
    }
};
