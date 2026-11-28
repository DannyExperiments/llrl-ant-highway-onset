#include "tile34_cost.hpp"
#include <cstdio>
#include <cstdlib>
#include <sys/mman.h>
#include <unistd.h>
#include <fcntl.h>
struct Weight {uint8_t closed,start,end,both;};
int main(int argc,char**argv){
    if(argc!=3)return 2;
    constexpr int T=244140625;
    int fd=open(argv[1],O_RDWR|O_CREAT|O_TRUNC,0600);
    if(fd<0||ftruncate(fd,(long)T*sizeof(Weight)))return 3;
    Weight *a=static_cast<Weight*>(mmap(nullptr,(long)T*sizeof(Weight),PROT_READ|PROT_WRITE,MAP_SHARED,fd,0));
    if(a==MAP_FAILED)return 4;
    TileCost tc(0,atoi(argv[2]));
    fprintf(stderr,"concrete distances computed, discount %d\n",tc.discount);
    int pow[12]={1};for(int i=1;i<12;i++)pow[i]=pow[i-1]*5;
    for(int board=0;board<TileCost::Boards;board++){
        int idx=0;for(int i=0;i<12;i++)idx+=((board>>(2*i))&3)*pow[i];
        auto c=tc.closed.data()+board*TileCost::Poses,o=tc.open.data()+board*TileCost::Poses;
        a[idx]={c[0],o[0],*std::min_element(c+1,c+TileCost::Poses),*std::min_element(o+1,o+TileCost::Poses)};
    }
    for(int i=0;i<12;i++){
        int s=pow[i];for(int b=0;b<T;b+=5*s){
            for(int k=b;k<b+s;k++){
                auto m=[](Weight x,Weight y)->Weight{return {std::min(x.closed,y.closed),std::min(x.start,y.start),std::min(x.end,y.end),std::min(x.both,y.both)};};
                a[k+4*s]=m(m(a[k],a[k+s]),m(a[k+2*s],a[k+3*s]));
            }
        }
    }
    munmap(a,(long)T*sizeof(Weight));close(fd);
    fprintf(stderr,"finished %d wildcard records\n",T);
}
