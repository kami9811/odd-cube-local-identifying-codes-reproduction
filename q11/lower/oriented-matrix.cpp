#include <array>
#include <climits>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <vector>
using E=long long;
int main(int argc,char**argv){
 if(argc!=3)return 2;
 std::ifstream f(argv[1],std::ios::binary),c(argv[2]);E scale;int n;
 c>>n>>scale;std::array<std::array<E,12>,12>w;for(auto& row:w)for(auto& z:row)c>>z;
 std::array<E,8> v;for(auto&z:v)c>>z;
 std::array<E,24> expected,low;for(auto&z:expected)c>>z;low.fill(LLONG_MAX);
 if(!c||!f)return 3;
 std::array<unsigned char,13>a;int rows=0;
 while(f.read(reinterpret_cast<char*>(a.data()),13)){
  rows++;int t=a[0],b=a[9],sel=t>=8;
  for(int odd=0;odd<=1;odd++){
   E s=odd?-1:1;
   E val=s*(v[0]+sel*v[1])+(t==8)*v[2+odd]+(b==1)*v[4+odd]+std::max(b-2,0)*v[6+odd];
   for(int j=0;j<12;j++)val+=s*a[1+j]*(odd?w[j][t]:w[t][j]);
   E slack=scale*((n-1)*sel-1)-val;
   if(slack<0)return 4;
   low[odd*12+t]=std::min(low[odd*12+t],slack);
  }
 }
 if(rows!=435091||low!=expected)return 5;
 std::cout<<rows<<" exact profiles per orientation, scale "<<scale<<" verified\n";
}
