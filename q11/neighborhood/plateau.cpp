#include <algorithm>
#include <array>
#include <chrono>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <set>
#include <unordered_set>
#include <vector>
using namespace std;
using State=array<uint64_t,32>;
struct Hash{size_t operator()(State const& x)const{uint64_t h=0x517cc1b727220a95ULL;for(auto a:x)h=(h^a)*0x9e3779b97f4a7c15ULL+(h>>21);return h;}};
int const n=11,V=2048;
vector<vector<int>> rows,incident(V);
vector<int> countrow;State root{};int depth_nodes[64]{};
auto start=chrono::steady_clock::now();
int elapsed(){return chrono::duration_cast<chrono::seconds>(chrono::steady_clock::now()-start).count();}
bool has(State const&s,int x){return (s[x/64]>>(x%64))&1;}
void flip(State&s,int x){s[x/64]^=1ULL<<(x%64);}
void row(vector<int> v){sort(v.begin(),v.end());for(int x:v)incident[x].push_back(rows.size());rows.push_back(v);}
void output(State const&s,int removed){
    for(int x=0;x<V;x++)if(x!=removed && has(s,x))cout<<x<<" ";cout<<"\n";
}
void initialize(){
 for(int x=0;x<V;x++){
    vector<int> b={x};for(int i=0;i<n;i++)b.push_back(x^(1<<i));row(b);
    for(int i=0;i<n;i++)if(!(x&(1<<i))){
        vector<int> b;for(int j=0;j<n;j++)if(i!=j){b.push_back(x^(1<<j));b.push_back(x^(1<<i)^(1<<j));}row(b);
    }
 }
}
int main(int ac,char**av){
    ifstream fin(av[1]);int z,D=stoi(av[2]),cap=stoi(av[3]);
    while(fin>>z)flip(root,z);
    initialize();
    unordered_set<State,Hash> seen;seen.insert(root);
    vector<State> layer={root};long long edges=0,states=0;
    for(int dist=0;dist<=D&&!layer.empty();dist++){
       vector<State> next;
       for(auto &s:layer){
         vector<int> deg(rows.size()); vector<int> words;
         for(int i=0;i<V;i++)if(has(s,i)){words.push_back(i);for(auto r:incident[i])deg[r]++;}
         for(int w:words){
             vector<int> poss;bool first=true;
             for(int r:incident[w])if(deg[r]==1){
                 if(first){poss=rows[r];first=false;}
                 else{vector<int> temp;set_intersection(poss.begin(),poss.end(),rows[r].begin(),rows[r].end(),back_inserter(temp));poss.swap(temp);}
                 if(poss.size()==1)break;
             }
             if(first){cout<<"size239 via swaps "<<dist<<" states "<<states<<" seconds "<<elapsed()<<"\n";output(s,w);return 0;}
             for(int y:poss)if(y!=w){
                 edges++;
                 if(dist==D||seen.size()>=cap)continue;
                 auto t=s;flip(t,w);flip(t,y);
                 if(seen.insert(t).second)next.push_back(t);
             }
         }
         states++;
       }
       cout<<"distance "<<dist<<" states "<<layer.size()<<" seen "<<seen.size()<<" edges "<<edges<<" seconds "<<elapsed()<<endl;
       if(ac>4){
           ofstream states_file(av[4], ios::app);
           for(const auto& s:layer){for(int x=0;x<V;x++)if(has(s,x))states_file<<x<<" ";states_file<<"\n";}
       }
       layer.swap(next);
    }
}
