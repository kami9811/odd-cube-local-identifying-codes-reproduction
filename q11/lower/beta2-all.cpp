#include <algorithm>
#include <array>
#include <cstdlib>
#include <iostream>
#include <map>
#include <set>
#include <tuple>
#include <vector>
using namespace std;
using M=unsigned;
int wt(M a){return __builtin_popcount(a);}
int first(M a){return __builtin_ctz(a);}
struct Count { int n=0, low=10000, high=0; };
map<int,Count> stats;
int tested=0,small=0,bad=0; std::set<std::tuple<int,int,int,int>> signatures;
bool cover(M remaining,int cap, const vector<array<M,11>>& star){
    if(!remaining)return true;
    if(!cap||wt(remaining)>cap*11)return false;
    int i=first(remaining);
    for(auto s:star[i]){
        if(cover(remaining&~s,cap-1,star))return true;
    }
    return false;
}
void check(vector<int> P){
    int n=P.size();
    if(n<5 || n>27)return;
    vector<M> far(n);
    for(int i=0;i<n;i++)for(int j=0;j<i;j++){
        int d=wt(P[i]^P[j]);
        if(d>4)return;
        if(d==4){far[i]|=1u<<j;far[j]|=1u<<i;}
    }
    for(int i=0;i<n;i++)for(M v=far[i];v;v&=v-1)if(far[i]&far[first(v)])return;
    tested++;
    array<M,2048> S{};
    vector<array<M,11>> star(n);
    for(int i=0;i<n;i++)for(int t=0;t<11;t++)S[P[i]^(1<<t)]|=1u<<i;
    for(int i=0;i<n;i++)for(int t=0;t<11;t++)star[i][t]=S[P[i]^(1<<t)];
    M all=(1u<<n)-1;
    if(cover(all,3,star))return;
    for(int i=0;i<n;i++)for(int j=0;j<i;j++)for(int k=0;k<j;k++){
        M R=(1u<<i)|(1u<<j)|(1u<<k);
        bool allowed=true;
        for(int v:{i,j,k})for(M a:star[v])if(wt(a)>=2 && !(a&~R))allowed=false;
        if(allowed)return;
    }
    int n1=0,x=0;
    for(M a:S){n1+=wt(a)==1;x+=max(0,wt(a)-2);}
    int u=0;for(auto a:S)u+=wt(a)%2;signatures.emplace(n,n1,x,u);auto &res=stats[n];res.n++;res.low=min(res.low,n1);res.high=max(res.high,n1);
    if(bad<10){cout<<"exception";for(int a:P)cout<<" "<<a;cout<<" m1="<<n1<<" x="<<x<<"\n";}
    bad++;
}
int main(){
    vector<pair<int,int>> pivots={{0,0},{0,1},{0,4},{4,4},{4,5}};
    for(auto [h,k]:pivots){
        vector<int> mids,ax,by;
        for(int i=0;i<4;i++)for(int j=0;j<i;j++)mids.push_back((1<<i)|(1<<j));
        int start=max({3,h,k})+1;
        for(int j=0;j<start;j++){
            if(j!=h && ((h<4)!=(j<4)))ax.push_back((1<<h)|(1<<j));
            if(j!=k && ((k<4)!=(j<4)))by.push_back(15^(1<<k)^(1<<j));
        }
        for(int u=0;u<=11-start;u++)for(int v=0;v<=11-start-u;v++)for(int w=0;w<=11-start-u-v;w++){
            if((u+w && h>=4)||(v+w && k>=4))continue;
            vector<int> core={0,15};
            for(int j=start;j<start+u+v+w;j++){
                if(j<start+u || j>=start+u+v)core.push_back((1<<h)^(1<<j));
                if(j>=start+u)core.push_back(15^(1<<k)^(1<<j));
            }
            vector<int> optional=mids;
            optional.insert(optional.end(),ax.begin(),ax.end());optional.insert(optional.end(),by.begin(),by.end());
            for(M m=0;m<(1u<<optional.size());m++){
                auto P=core;
                for(M g=m;g;g&=g-1)P.push_back(optional[first(g)]);
                check(P);
            }
        }
    }
    cout<<"diameter four alpha at most two sets screened "<<tested<<" exceptions "<<bad<<"\n";
    for(auto [n,m,x,u]:signatures)std::cout<<"side "<<n<<" "<<m<<" "<<x<<" "<<u<<std::endl;for(auto [n,c]:stats)cout<<"p "<<n<<" count "<<c.n<<" m1 "<<c.low<<".."<<c.high<<"\n";
}
