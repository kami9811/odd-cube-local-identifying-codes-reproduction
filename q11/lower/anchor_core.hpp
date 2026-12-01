#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdlib>
#include <functional>
#include <iostream>
#include <set>
#include <stdexcept>
#include <unordered_map>
#include <unordered_set>
#include <vector>
using U=uint64_t;
int pc(U x){return __builtin_popcountll(x);}
int bt(U x){return __builtin_ctzll(x);}
struct Case {
 std::vector<int> verts;std::vector<U> nonadj;std::vector<U> stars,all_stars;std::vector<std::vector<U>> by;
 U fix=0,all;int alpha=3, beta=3, cover=5;std::unordered_map<U,bool> valid;
 std::unordered_map<U,int> lower;unsigned long long nodes=0;std::vector<int> example;
 Case(const std::vector<int>& anchors,const std::vector<int>& private_points,int n){
  alpha=anchors.size(); cover=alpha+2;std::set<int> pool(anchors.begin(),anchors.end());
  for(int x:private_points)pool.insert(x);
  for(int x=0;x<(1<<n);++x){int k=0;for(int a:anchors)k+=pc(a^x)==2;if(k>=2)pool.insert(x);}
  verts.assign(pool.begin(),pool.end());if(verts.size()>62)throw std::runtime_error("bits");
  all=(1ULL<<verts.size())-1;by.resize(verts.size());nonadj.resize(verts.size());
  for(int a:anchors)fix|=1ULL<<(std::lower_bound(verts.begin(),verts.end(),a)-verts.begin());
  for(int x=0;x<verts.size();++x)for(int y=0;y<verts.size();++y)if(x!=y&&pc(verts[x]^verts[y])!=2)nonadj[x]|=1ULL<<y;
  std::set<U> perms;
  for(int v=0;v<(1<<n);v++)if(pc(v)%2){U u=0;for(int k=0;k<verts.size();++k)if(pc(verts[k]^v)==1)u|=1ULL<<k;if(u)perms.insert(u);}
  all_stars.assign(perms.begin(),perms.end());std::vector<U> v(perms.begin(),perms.end());std::sort(v.begin(),v.end(),[](U a,U b){return pc(a)>pc(b);});
  for(U s:v){bool dominated=false;for(U h:stars)if(!(s&~h)){dominated=true;break;}if(!dominated)stars.push_back(s);}
  for(U s:stars)for(U t=s;t;t&=t-1)by[bt(t)].push_back(s);
 }
 bool cancover(U set,int k){
  if(!set)return true;if(!k)return false;
  if(pc(set)<=k)return true;
  auto it=lower.find(set);if(it!=lower.end()&&it->second>k)return false;
  // Any exact cover can use a maximal star through a least-supported point.
  int best=-1,sz=100;std::vector<U> opts;
  for(U s=set;s;s&=s-1){int i=bt(s);if(by[i].size()<sz){sz=by[i].size();best=i;}}
  int most=0;
  for(U s:stars)most=std::max(most,pc(set&s));
  if(most*k<pc(set)) {lower[set]=std::max(lower[set],k+1);return false;}
  for(U s:by[best])opts.push_back(s&set);
  std::sort(opts.begin(),opts.end(),[](U a,U b){return pc(a)>pc(b);});
  for(U o:opts)if(cancover(set&~o,k-1))return true;
  lower[set]=std::max(lower[set],k+1);return false;
 }
 // Search for a forbidden independent set, preferring a witness with many fixed anchors.
 U pack(U set,int need){
  if(!need)return ~0ULL;
  if(pc(set)<need)return 0;
  for(int pass=0;pass<2;++pass){U rest=set&(pass?~fix:fix);
   while(rest){int i=bt(rest);U u=1ULL<<i;rest^=u;set^=u;
    U sub=pack(set&nonadj[i],need-1);if(sub)return (sub==~0ULL?0:sub)|u;
   }
  }
  return 0;
 }
 U witness(U set,U remaining,U chosen,int need){
  if(!need){
   U out=chosen;
   for(auto b:all_stars){if(pc(b&chosen)<2)continue;U reserve=b&set&~chosen;if(!reserve)return 0;
    if(!(reserve&out)){U preferred=reserve&fix;if(!preferred)preferred=reserve;out|=preferred&-preferred;}}
   return out;
  }
  while(pc(remaining)>=need){U x=remaining&-remaining;remaining^=x;U ans=witness(set,remaining,chosen|x,need-1);if(ans)return ans;}
  return 0;
 }
 bool inspect(U set){
  nodes++;
  auto it=valid.find(set);if(it!=valid.end())return it->second;
  if(cancover(set,cover)){valid[set]=true;return true;}
  U fail=pack(set,alpha+1);
  if(!fail)fail=witness(set,set,0,beta+1);
  if(!fail){for(int i=0;i<verts.size();++i)if(set&(1ULL<<i))example.push_back(verts[i]);return false;}
  // All feasible sets contain the anchor list and omit a member of every forbidden pack.
  for(U free=fail&~fix;free;free&=free-1)if(!inspect(set^(free&-free)))return false;
  valid[set]=true;return true;
 }
};
