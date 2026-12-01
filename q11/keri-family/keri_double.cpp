// All relative placements of two isometric copies of Keri's parity extension.
// The four Klein permutations on axes 7..10 preserve this particular input.
#include <algorithm>
#include <array>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <numeric>
#include <sstream>
#include <vector>
using namespace std;
constexpr int n=11, V=1<<n;
using P=array<int,n>;
int parity(int x){return __builtin_parity(unsigned(x));}
int H(int i,int h){return i<7?i:7+((i-7)^h);}
int main(int argc,char**argv){
 if(argc!=4)return 1;
 int start=stoi(argv[2]),end=stoi(argv[3]);
 ifstream f(argv[1]);string line;vector<int>E;array<bool,V> e{};
 while(getline(f,line)){
  istringstream ls(line);int b,d=0,k=0;
  while(ls>>b){d=2*d+b;k++;}
  if(k==10){int x=d|(parity(d)<<10);E.push_back(x);e[x]=1;}
 }
 if(E.size()!=120)return 2;
 for(int h=0;h<4;h++)for(int x:E){
  int y=0;for(int i=0;i<n;i++)if(x>>i&1)y|=1<<H(i,h);
  if(!e[y])return 3;
 }
 array<int,V> own;own.fill(-1);
 array<unsigned char,V> deg{};
 vector<int> odd;
 for(int x=0;x<V;x++)if(parity(x)){
  odd.push_back(x);for(int i=0;i<n;i++)if(e[x^(1<<i)]){deg[x]++;own[x]=x^(1<<i);}
  if(!deg[x])return 4;
 }
 vector<int> private_odd;for(int x:odd)if(deg[x]==1)private_odd.push_back(x);
 array<int,V> tr{},ft{},inverse{};array<int,120> F{};
 long long ndouble=0,permcount=0,good=0;P p; iota(p.begin(),p.end(),0);
 // Transform Gray-coded coordinate masks in a single xor per full-space point.
 array<int,V> delta{};for(int x=1;x<V;x++)delta[x]=__builtin_ctz(unsigned(x));
 do{
  if(p[0]<start || p[0]>=end)continue;
  if(p[7]>*min_element(p.begin()+7,p.end()))continue;
  auto z=find_if(p.begin(),p.end(),[](int v){return v>=7;});
  if(*z!=7)continue;
  bool smallest=true;int fixed=0;
  for(int h=0;h<4 && smallest;h++)for(int k=0;k<4 && smallest;k++){
   int v=0;for(;v<n;v++){
    int transformed=H(p[H(v,k)],h);
    if(transformed!=p[v]){if(transformed<p[v])smallest=false;break;}
   }
   if(v==n)fixed++;
  }
  if(!smallest)continue;
  int orbitsz=16/fixed;permcount+=orbitsz;ndouble++;
  int m=0;int bits[n];for(int i=0;i<n;i++)bits[i]=1<<p[i];
  for(int x=1;x<V;x++){m^=bits[delta[x]];tr[x^(x>>1)]=m;}
  for(int j=0;j<120;j++)F[j]=tr[E[j]];
  // Only private odd points can meet a private point of the first half.
  for(int x:odd)ft[tr[x]]=(deg[x]==1);
  int valid=0;
  for(int a:odd){
   bool ok=true;
   for(int v:F){int y=v^a;
    if(deg[y]==1 && ft[own[y]^a]){ok=false;break;}
   }
   if(!ok)continue;
   valid++;cout<<"pass "<<a<<" p";for(int i:p)cout<<" "<<i;cout<<" multiplicity "<<orbitsz<<"\n";
  }
  good+=(long long)valid*orbitsz;
  if(valid)cout.flush();
 }while(next_permutation(p.begin(),p.end()));
 cout<<"done "<<start<<" "<<end<<" perms "<<permcount<<" double_cosets "<<ndouble<<" good_maps "<<good<<endl;
}
