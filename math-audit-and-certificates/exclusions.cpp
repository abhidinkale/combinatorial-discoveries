#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <algorithm>
#include <cstdint>
using Bits=uint64_t;
using Wide=__uint128_t;
int n,goal,gap,capacity[40],levels;
Bits plusMask[40][40],minusMask[40][40],full;
int count(Bits x){return __builtin_popcountll(x);}
bool exposure(int level,Bits used,Bits rp,Bits rm){
    if(count(rp)>capacity[level] || count(rm)>capacity[level]) return false;
    if(level==levels) return true;
    for(int i=0;i<(level==0?1:n);++i){
        Bits b=Bits(1)<<i;
        if(!(used&b) && exposure(level+1,used|b,rp&~plusMask[level][i],rm&~minusMask[level][i])) return true;
    }
    return false;
}
void dihedral(int order){
    n=order; int k=(1+int(std::sqrt(4*n+1)))/2; levels=2*k;
    full=(Bits(1)<<n)-1;capacity[levels]=0;
    for(int l=levels-1;l>=0;--l){
        int a=l%2?n-1-l/2:l/2;
        for(int i=0;i<n;++i){
            Bits P=0,M=0;
            for(int t=0;t<n;++t){
                if(std::abs(a-(t+i)%n)>=n-k) P|=Bits(1)<<t;
                if(std::abs(a-(t-i+n)%n)>=n-k) M|=Bits(1)<<t;
            }
            plusMask[l][i]=P; minusMask[l][i]=M;
        }
        capacity[l]=capacity[l+1]+count(plusMask[l][0]);
    }
    std::printf("D %d upper-radius witness exists %d\n",n,exposure(0,0,full,full));std::fflush(stdout);
}
Wide ring;
bool sidon(int size,int last,Wide S,Wide sums){
    if(size==goal)return true;
    for(int x=last+gap;x<=n-(goal-size)*gap;++x){
        Wide newSums=((S<<x)&ring)|(S>>(n-x));
        if(!(newSums&sums) && sidon(size+1,x,S|(Wide(1)<<x),sums|newSums))return true;
    }
    return false;
}
void weak(int modulus,int size){
    n=modulus; goal=size; ring=(Wide(1)<<n)-1;
    bool found=false;
    for(gap=1;gap<=n/goal && !found;++gap)
        found=sidon(2,gap,1|(Wide(1)<<gap),Wide(1)<<gap);
    std::printf("Sidon %d %d exists %d\n",n,goal,found);std::fflush(stdout);
}
int main(int argc,char**argv){
 if(argc==1){for(int x:{3,4,5,9,10,11,17,18,19,25,26,27,28,29,36}) dihedral(x);}
 else {int m[]={2,5,10,18,27,41,55,75,95}; for(int i=0;i<9;++i)weak(m[i],i+3);}
}
