#include <algorithm>
#include <array>
#include <chrono>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <set>
#include <vector>
using namespace std;
constexpr int V=2048,N=11;
bool origin[V]{},del[V]{},add[V]{};
vector<vector<int>> outer,selected;
vector<int> private_rows[V], owned[V], pool, costs(V);
array<int,V> stamp{};int counter=0,cap;
array<array<int,V>,8> amap;
array<int,V> indexword;
vector<int> which;
bool canonical_prefix(){
    // Every full deletion set has one lexicographically least image. If an
    // image of this sorted prefix is already smaller, every extension loses.
    array<int,10> image{};int k=which.size();
    for(int g=1;g<8;g++){
        for(int j=0;j<k;j++)image[j]=indexword[amap[g][pool[which[j]]]];
        sort(image.begin(),image.begin()+k);
        if(lexicographical_compare(image.begin(),image.begin()+k,which.begin(),which.end()))return false;
    }
    return true;
}
long long visited[10]{},feasible[10]{},total=0;
auto starttime=chrono::steady_clock::now();
void put(vector<int> const& words){
    vector<int>a,b;for(auto x:words)(origin[x]?a:b).push_back(x);
    if(a.empty())abort();
    if(a.size()==1)private_rows[a[0]].push_back(outer.size());
    for(int x:a)owned[x].push_back(outer.size());
    outer.push_back(b);selected.push_back(a);
}
bool cover(vector<int> const& rows,int k,vector<int>& answer){
    if(rows.empty())return true;
    if(!k)return false;
    if(++counter==2000000000){stamp.fill(0);counter=1;}
    int ver=counter,packed=0;
    for(int id:rows){
        auto &r=outer[id];bool hit=false;
        for(int y:r)if(stamp[y]==ver){hit=true;break;}
        if(!hit){
            if(++packed>k)return false;
            for(int y:r)stamp[y]=ver;
        }
    }
    int chosen=rows.front();
    vector<pair<int,int>> cand;
    for(int x:outer[chosen]){
        int score=0;
        for(int id:rows)score+=find(outer[id].begin(),outer[id].end(),x)!=outer[id].end();
        cand.push_back({-score,x});
    }
    sort(cand.begin(),cand.end());
    for(auto [s,x]:cand){
        vector<int> unmet;for(int id:rows)if(find(outer[id].begin(),outer[id].end(),x)==outer[id].end())unmet.push_back(id);
        answer.push_back(x);if(cover(unmet,k-1,answer))return true;answer.pop_back();
    }
    return false;
}
bool recurse(int idx,int depth,vector<int> const& rows){
    if(depth==cap+1){
        vector<int>a;if(!cover(rows,cap,a))return false;
        cout<<"FOUND delete "<<depth<<" add "<<a.size()<<"\n";
        for(auto x:a)add[x]=true;
        for(int x=0;x<V;x++)if((origin[x]&&!del[x])||add[x])cout<<x<<" ";
        cout<<endl;return true;
    }
    for(int c=idx;c<=int(pool.size())-(cap+1-depth);c++){
        which.push_back(c);
        if(!canonical_prefix()){which.pop_back();continue;}
        int x=pool[c];del[x]=true;vector<int> next=rows;
        for(int id:owned[x]){
            bool on=true;for(int y:selected[id])if(!del[y]){on=false;break;}
            if(on)next.push_back(id);
        }
        stable_sort(next.begin(),next.end(),[&](int a,int b){return outer[a].size()<outer[b].size();});
        visited[depth+1]++;
        vector<int> sol;
        if(cover(next,cap,sol)){
            feasible[depth+1]++;
            if(recurse(c+1,depth+1,next))return true;
        }
        del[x]=false;which.pop_back();
    }
    return false;
}
int main(int argc,char**argv){
    cap=atoi(argv[2]);ifstream fin(argv[1]);int x;while(fin>>x)origin[x]=true;
    for(int x=0;x<V;x++){
        vector<int> r={x};for(int i=0;i<N;i++)r.push_back(x^(1<<i));put(r);
        for(int i=0;i<N;i++)if(!(x&(1<<i))){
            r.clear();for(int j=0;j<N;j++)if(i!=j){r.push_back(x^(1<<j));r.push_back(x^(1<<j)^(1<<i));}put(r);
        }
    }
    for(int x=0;x<V;x++)if(origin[x]){
        auto rows=private_rows[x];sort(rows.begin(),rows.end(),[&](int a,int b){return outer[a].size()<outer[b].size();});
        vector<int> sol;int k=1;
        for(;k<=cap;k++)if(cover(rows,k,sol))break;
        if(k<=cap){pool.push_back(x);costs[x]=k;}
    }
    stable_sort(pool.begin(),pool.end(),[](int x,int y){return costs[x]>costs[y];});
    indexword.fill(-1);for(int j=0;j<int(pool.size());j++)indexword[pool[j]]=j;
    for(int g=0;g<8;g++)for(int x=0;x<V;x++){
        int y=(g&4)?1920:0;
        for(int j=0;j<11;j++)if(x>>j&1)y^=1<<(j<7?j:7+((j-7)^(g&3)));
        amap[g][x]=y;
        if(origin[x]!=origin[y]||(indexword[x]<0)!=(indexword[y]<0)||costs[x]!=costs[y])abort();
    }
    bool found=recurse(0,0,{});
    cout<<"budget "<<cap<<" words eligible "<<pool.size()<<" solution "<<found<<endl;
    for(int k=1;k<=cap+1;k++)cout<<"depth "<<k<<" screened "<<visited[k]<<" repairable "<<feasible[k]<<endl;
    cout<<"elapsed seconds "<<chrono::duration_cast<chrono::seconds>(chrono::steady_clock::now()-starttime).count()<<endl;
}
