#include <algorithm>
#include <iostream>
#include <vector>
#include <map>
#include <unordered_map>
#include <string>
#include <cstdint>
using namespace std;
using Num=__uint128_t;
string decimal(Num v){string s;do{s=char('0'+v%10)+s;v/=10;}while(v);return s;}
int main(int argc,char**argv){
 for(int n=argc>2?atoi(argv[2]):2;n<=atoi(argv[1]);n++){
    int M=(1<<n)-1;
    auto rotate=[&](int x){return ((x<<1)&M)|(x>>(n-1));};
    auto reflect=[&](int x){int y=0;for(int j=0;j<n;j++)y=(y<<1)|((x>>j)&1);return y;};
    vector<int> row,D(M+1);
    for(int x=0;x<=M;x++)if(!(x&rotate(x))){row.push_back(x);D[x]=M&~(x|rotate(x)|(x>>1)|((x&1)<<(n-1)));}
    // A state stores the occupied row and the sites that still need a vertical neighbor.
    using Key=uint64_t;
    auto key=[&](int x,int y){return (Key(x)<<n)|y;};
    unordered_map<Key,int> id;vector<pair<int,int>> states;
    for(int x:row)for(int y:row)if((y&D[x])==y && !((D[x]^y)&rotate(D[x]^y))){id[key(x,y)]=states.size();states.emplace_back(x,y);}
    vector<vector<int>> adj(states.size());
    for(int i=0;i<(int)states.size();i++){
        auto [x,y]=states[i];for(int z:row)if(!(z&x)&&(z&y)==y){
            auto it=id.find(key(z,D[z]&~x));if(it!=id.end())adj[i].push_back(it->second);
        }
    }
    vector<bool> visited(states.size());Num total=0;
    for(int i=0;i<(int)states.size();i++)if(!visited[i]){
        auto [x,y]=states[i];int orbit=0;
        for(int h=0;h<2;h++){for(int t=0;t<n;t++){
            int j=id.at(key(x,y));if(!visited[j]){visited[j]=true;orbit++;}
            x=rotate(x);y=rotate(y);
        } x=reflect(x);y=reflect(y);}
        // Split each closed walk at its midpoint and match endpoints.
        vector<Num> f(states.size()),b(states.size()),tmp(states.size()); f[i]=b[i]=1;
        for(int step=0;step<n/2;step++){
            fill(tmp.begin(),tmp.end(),0);
            for(size_t a=0;a<f.size();a++)if(f[a])for(int z:adj[a])tmp[z]+=f[a];f.swap(tmp);
        }
        for(int step=0;step<n-n/2;step++){
            for(size_t a=0;a<b.size();a++){Num s=0;for(int z:adj[a])s+=b[z];tmp[a]=s;}b.swap(tmp);
        }
        for(size_t j=0;j<f.size();j++)total+=orbit*f[j]*b[j];
    }
    cout<<n<<" "<<decimal(total)<<endl;
 }
}
