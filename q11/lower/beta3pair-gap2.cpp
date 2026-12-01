#include "anchor_core.hpp"
int main(){
 int n=11, A=15, configs=0;
 unsigned long long nodes=0;
 std::set<std::array<int,8>> seen;
 for(int i=0;i<2048;i++)if(pc(i)==1||pc(i)==3)for(int j=0;j<2048;j++)if(pc(j)==1||pc(j)==3){
  std::array<int,8> role{};
  for(int k=0;k<n;k++)role[((A>>k)&1)|(((i>>k)&1)<<1)|(((j>>k)&1)<<2)]++;
  if(!seen.insert(role).second)continue;
  std::vector<int> private_points;
  for(int k=0;k<n;k++){if(pc(i)==1||(i>>k&1))private_points.push_back(i^(1<<k));
                       if(pc(j)==1||(j>>k&1))private_points.push_back(A^j^(1<<k));}
  Case c({0,A},private_points,n);c.alpha=2;c.beta=3;c.cover=4;
  if(!c.inspect(c.all)){std::cout<<"unresolved ";for(int k:c.example)std::cout<<k<<",";std::cout<<std::endl;return 1;}
  configs++;nodes+=c.nodes;
 }
 std::cout<<"pair tetra orbits "<<configs<<" failed 0 nodes "<<nodes<<"\n";
}
