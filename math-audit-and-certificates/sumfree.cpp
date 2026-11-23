#include <cstdint>
#include <cstdio>
#include <algorithm>
using Mask=uint64_t;
int n, target;
Mask universe, blockPair[50][50], blockOne[50];
int count(Mask x){return __builtin_popcountll(x);}
Mask forbidden(int x, Mask chosen){
    Mask result=blockOne[x];
    while(chosen){int y=__builtin_ctzll(chosen);chosen&=chosen-1;result|=blockPair[x][y];}
    return result;
}
bool second(Mask chosen,Mask available,int need){
    if(!need)return true;
    while(count(available)>=need){
        int x=__builtin_ctzll(available); Mask bit=Mask(1)<<x;
        available^=bit;
        if(second(chosen|bit,available&~forbidden(x,chosen),need-1))return true;
    }
    return false;
}
bool first(Mask chosen,Mask available,Mask allAllowed,int size){
    if(size+count(available)<(target+1)/2)return false;
    if(!allAllowed)return second(0,universe^chosen,target-size);
    while(available){
        int x=__builtin_ctzll(available); Mask bit=Mask(1)<<x;
        available^=bit;Mask remove=bit|forbidden(x,chosen);
        if(first(chosen|bit,available&~remove,allAllowed&~remove,size+1))return true;
    }
    return false;
}
void test(int order,int claimed){
    n=order;target=claimed+1;universe=(Mask(1)<<n)-2;
    for(int x=1;x<n;++x){
        blockOne[x]=Mask(1)<<((2*x)%n);
        for(int y=1;y<n;++y){
            if(2*y%n==x) blockOne[x]|=Mask(1)<<y;
            blockPair[x][y]=(Mask(1)<<((x+y)%n))|(Mask(1)<<((x-y+n)%n))|(Mask(1)<<((y-x+n)%n));
        }
    }
    std::printf("Z_%d union >= %d exists %d\n",n,target,first(0,universe,universe,0));std::fflush(stdout);
}
int main(){test(42,28);test(44,33);test(46,32);test(48,36);}
