// Abstract a rectangular tile by allowing arbitrary boundary entrances.
// Leaving the tile costs no extra updates. A multi-source shortest path gives
// the least (#updates + lambda * #initial nonzero) compatible with an end tile.
#pragma once
#include <algorithm>
#include <array>
#include <vector>
#include <cstdint>
#include <cassert>
struct TileCost {
    static constexpr int W=3,H=4,N=W*H, Boards=1<<(2*N), Poses=1+2*N;
    static constexpr int DX[4]={0,1,0,-1},DY[4]={-1,0,1,0};
    int color_axis,lambda,discount=0;
    std::vector<uint8_t> closed,open;
    TileCost(int parity,int lam):color_axis(parity),lambda(lam){
        closed=compute(false);
        open=compute(true);
        for(int b=0;b<Boards;b++)discount=std::max(discount,closed[b*Poses]-open[b*Poses]);
    }
    std::vector<uint8_t> compute(bool start_inside)const{
        std::vector<int> ports;
        std::vector<uint8_t> D(Boards*Poses,255);
        std::array<std::vector<int>,255> bucket;
        for(int u=0;u<N;u++){
            int x=u%W,y=u/W,axis=(x+y+color_axis)%2;
            for(int d=axis;d<4;d+=2){
                int a=x-DX[d],b=y-DY[d];
                if(a<0||a>=W||b<0||b>=H)ports.push_back(1+2*u+d/2);
            }
        }
        for(int b=0;b<Boards;b++){
            int w=lambda*__builtin_popcount((b|(b>>1))&0x55555555);
            for(int pose=0;pose<(start_inside?Poses:1);pose++){
                D[b*Poses+pose]=w;
                bucket[w].push_back(b*Poses+pose);
            }
        }
        for(int k=0;k<255;k++){
            for(size_t i=0;i<bucket[k].size();i++){
                int state=bucket[k][i];
                if(D[state]!=k)continue;
                int pose=state%Poses,b=state/Poses;
                auto relax=[&](int nb,int np,int nk){
                    int j=nb*Poses+np;
                    if(nk<D[j]){D[j]=nk;bucket[nk].push_back(j);}
                };
                if(!pose){
                    for(int in:ports)relax(b,in,k);
                    continue;
                }
                int u=(pose-1)/2,x=u%W,y=u/W;
                int d=(x+y+color_axis)%2+2*((pose-1)%2);
                int c=(b>>(2*u))&3;
                b^=(c^((c+1)&3))<<(2*u);
                d=(d+(c==2?1:3))%4;x+=DX[d];y+=DY[d];
                int np=(x<0||x>=W||y<0||y>=H)?0:1+2*(y*W+x)+d/2;
                relax(b,np,k+1);
            }
            std::vector<int>().swap(bucket[k]);
        }
        return D;
    }
};
