#include <array>
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>
#include <vector>
#include <algorithm>
using namespace std;
struct Score {unsigned char c,a,e,f;};
constexpr int COUNT=244140625;
int main(int argc,char**argv){
    assert(argc==2);
    int fd=open(argv[1],O_RDONLY);assert(fd>=0 && lseek(fd,0,SEEK_END)==4LL*COUNT);
    auto *s=(const Score*)mmap(nullptr,4LL*COUNT,PROT_READ,MAP_PRIVATE,fd,0);assert(s!=MAP_FAILED);
    for(int i=0;i<COUNT;++i){
        assert(s[i].a<=s[i].c && s[i].c-s[i].a<64 && s[i].f<=s[i].e);
    }
    auto free=s[COUNT-1];assert(free.c==0 && free.a==0 && free.e==0 && free.f==0);
    int pw[12]={1};for(int j=1;j<12;++j)pw[j]=pw[j-1]*5;
    // Enumerate every partial board by its first wildcard. For each score an
    // partial-board bound must be at most the bound of every child.
    long long wild=0;
    for(int j=0;j<12;++j){
        vector<int> lows={0};
        for(int k=0;k<j;++k){auto prev=lows;for(int c=1;c<4;++c)for(int x:prev)lows.push_back(x+c*pw[k]);}
        for(int hi=0;hi<COUNT;hi+=pw[j]*5)for(int lo:lows){
            int base=hi+lo;Score w=s[base+4*pw[j]];
            for(int c=0;c<4;++c){Score z=s[base+c*pw[j]];
                assert(w.c<=z.c && w.a<=z.a && w.e<=z.e && w.f<=z.f);
            }
            ++wild;
        }
    }
    assert(wild==COUNT-(1<<24));
    vector<Score> concrete(1<<24); int lut[4096]={};
    for(int i=0;i<4096;++i)for(int j=0;j<6;++j)lut[i]+=((i>>(2*j))&3)*pw[j];
    for(int b=0;b<(1<<24);++b)concrete[b]=s[lut[b&4095]+pw[6]*lut[b>>12]];
    int next[12][4];constexpr int dx[]={0,1,0,-1},dy[]={-1,0,1,0};
    for(int i=0;i<12;++i)for(int d=0;d<4;++d){
        int x=i%3+dx[d],y=i/3+dy[d];next[i][d]=(x>=0&&x<3&&y>=0&&y<4)?x+3*y:-1;
    }
    long long transitions=0;
    for(int b=0;b<(1<<24);++b){
        int paint=4*__builtin_popcount((b|(b>>1))&0x555555);
        assert(concrete[b].c<=paint && concrete[b].a<=paint);
        for(int i=0;i<12;++i)for(int d=(i%3+i/3)%2;d<4;d+=2){
            bool incoming=next[i][(d+2)%4]<0;
            int outside=incoming?concrete[b].c:100000;
            int any=min(paint,incoming?(int)concrete[b].a:100000);
            int a=i,h=d,bb=b,t=0;
            while(a>=0){
                const auto z=concrete[bb];assert(z.e<=outside+t && z.f<=any+t);
                int sh=a*2,c=(bb>>sh)&3;bb^=(c^((c+1)&3))<<sh;
                h=(h+(c==2?1:3))&3;a=next[a][h];++t;
                // Once all remaining upper bounds exceed the maximum byte
                // used by this score table, traversing a cycle is irrelevant.
                if(t>=255)break;
            }
            if(a<0){auto z=concrete[bb];assert(z.c<=outside+t && z.a<=any+t);}
            transitions+=t;
        }
    }
    printf("admissible wildcard records %lld concrete boards %d inside poses %d transition steps %lld\n",wild,1<<24,24*(1<<24),transitions);
}
