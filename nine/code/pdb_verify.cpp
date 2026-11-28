// Verify the lower-bound inequalities of a generated 3-by-4 pattern database.
// This checks admissibility directly by every possible boundary excursion,
// arbitrary initial interior pose, and wildcard refinement.
#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdlib>
#include <cstdio>
#include <vector>
#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>
struct Scores{uint8_t C,A,E,F;};
static_assert(sizeof(Scores)==4);
static bool below(Scores a,Scores b){return a.C<=b.C&&a.A<=b.A&&a.E<=b.E&&a.F<=b.F;}
int main(int argc,char**argv){
    if(argc!=3)return 2;
    const int lambda=atoi(argv[2]),n=1<<24,count=244140625;
    int fd=open(argv[1],O_RDONLY);if(fd<0||lseek(fd,0,SEEK_END)!=4L*count)return 3;
    auto data=static_cast<Scores*>(mmap(nullptr,4L*count,PROT_READ,MAP_SHARED,fd,0));close(fd);
    if(data==MAP_FAILED)return 4;
    std::vector<Scores> concrete(n);
    int pow5[12]={1};for(int j=1;j<12;j++)pow5[j]=5*pow5[j-1];
    uint64_t wildcard=0;
    // Check one wildcard digit per mixed key; induction on the number of
    // wildcards then handles every compatible concrete completion.
    for(int k=0;k<count;k++){
        int digits=k,board=0,j=0;
        for(;j<12;j++){
            int c=digits%5;digits/=5;
            if(c==4)break;
            board+=c<<(2*j);
        }
        if(j==12){concrete[board]=data[k];continue;}
        for(int c=0;c<4;c++)if(!below(data[k],data[k-(4-c)*pow5[j]]))return 5;
        ++wildcard;
    }
    constexpr int dx[4]={0,1,0,-1},dy[4]={-1,0,1,0};
    struct Move{int idx,dir;};
    const auto max=[](int x,int y){return x>y?x:y;};
    std::array<std::array<Move,4>,12> nxt{};
    for(int p=0;p<12;p++)for(int d=0;d<4;d++){
        int x=p%3+dx[d],y=p/3+dy[d];
        nxt[p][d]={x<0||x>=3||y<0||y>=4?-1:y*3+x,d};
    }
    int top=0;for(auto w:concrete)top=max(top,max(max(w.C,w.A),max(w.E,w.F)));
    uint64_t trajectories=0,updates=0;
    for(int b=0;b<n;b++){
        int toll=lambda*__builtin_popcount((b|(b>>1))&0x55555555);
        auto base=concrete[b];
        if(base.C>toll||base.A>toll)return 6;
        for(int p=0;p<12;p++){
            int axis=((p%3)+(p/3))%2;
            for(int initial=axis;initial<4;initial+=2){
                bool from_outside=nxt[p][initial^2].idx<0;
                int cells=b,q=p,d=initial,steps=0;
                int lower=from_outside?std::min<int>({base.C,base.A,toll}):toll;
                while(q>=0 && steps+lower<top){
                    auto w=concrete[cells];
                    if(w.F>toll+steps)return 7;
                    if(from_outside&&(w.E>base.C+steps||w.F>base.A+steps))return 8;
                    int shift=2*q,c=(cells>>shift)&3;
                    cells^=(c^((c+1)&3))<<shift;
                    d=(d+(c==2?1:3))&3;q=nxt[q][d].idx;++steps;
                }
                if(q<0){
                    auto w=concrete[cells];
                    if(w.A>toll+steps)return 9;
                    if(from_outside&&(w.C>base.C+steps||w.A>base.A+steps))return 10;
                }
                updates+=steps;++trajectories;
            }
        }
    }
    printf("verified lambda %d wildcard_states %llu concrete_states %d poses %llu updates %llu maximum_score %d\n",lambda,(unsigned long long)wildcard,n,(unsigned long long)trajectories,(unsigned long long)updates,top);
}
