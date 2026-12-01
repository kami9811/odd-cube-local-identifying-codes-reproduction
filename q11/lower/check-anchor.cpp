#include <algorithm>
#include <array>
#include <cstdint>
#include <iostream>
#include <set>
#include <stdexcept>
#include <utility>
#include <vector>
using Mask=uint64_t;
int cnt(Mask m){return __builtin_popcountll(m);}
int bit(Mask m){return __builtin_ctzll(m);}
void require(bool ok,const char* message){if(!ok)throw std::runtime_error(message);}
struct Clause{Mask p,n; int a=0,b=0;};
struct Rup{
 std::vector<Clause> db;
 std::vector<int> units;
 std::array<std::vector<int>,128> watches;
 bool contradictory=false;
 static int idx(int l){return 2*(abs(l)-1)+(l<0);}
 static Mask flag(int l){return Mask(1)<<(abs(l)-1);}
 static int literal(Mask p,Mask n){return p?bit(p)+1:-bit(n)-1;}
 void add(Mask p,Mask n){
  if(p&n)return;
  if(!(p|n)){contradictory=true;return;}
  int a=literal(p,n);
  if(cnt(p|n)==1){units.push_back(a);return;}
  int b=literal(p&~flag(a),n&~flag(a));int id=db.size();db.push_back({p,n,a,b});
  watches[idx(a)].push_back(id);watches[idx(b)].push_back(id);
 }
 bool check(Mask claimP,Mask claimN){
  if(contradictory)return true;
  Mask t=0,f=0;
  int queue[64],head=0,end=0;
  auto push=[&](int l){Mask v=flag(l);if((l>0?f:t)&v)return false;if(!((t|f)&v)){(l>0?t:f)|=v;queue[end++]=l;}return true;};
  for(int l:units)if(!push(l))return true;
  for(Mask z=claimP;z;z&=z-1)if(!push(-bit(z)-1))return true;
  for(Mask z=claimN;z;z&=z-1)if(!push(bit(z)+1))return true;
  while(head<end){
   int bad=-queue[head++];auto& ids=watches[idx(bad)];size_t k=0;
   while(k<ids.size()){
    auto& c=db[ids[k]];bool first=c.a==bad;int other=first?c.b:c.a;
    if((other>0?t:f)&flag(other)){++k;continue;}
    Mask p=c.p&~f&~flag(other),n=c.n&~t&~flag(other);
    if(p|n){
     int fresh=literal(p,n);(first?c.a:c.b)=fresh;watches[idx(fresh)].push_back(ids[k]);
     ids[k]=ids.back();ids.pop_back();
    }else{
     if(!push(other))return true;
     ++k;
    }
   }
  }
  return false;
 }
};
struct Cube{
 std::vector<int> pool;
 std::vector<Mask> all,stars;
 std::vector<std::vector<Mask>> through;
 std::vector<Mask> near;
 Mask full,fix=0;
 Cube(int A,int B,int i,int j,int k){
  std::set<int> u={0,A,B};
  for(int center:{1<<i,A^(1<<j),B^(1<<k)})for(int q=0;q<11;q++)u.insert(center^(1<<q));
  for(int v=0;v<2048;v++)if((cnt(v)==2)+(cnt(v^A)==2)+(cnt(v^B)==2)>=2)u.insert(v);
  pool.assign(u.begin(),u.end());int n=pool.size();require(n<63,"mask capacity");full=(Mask(1)<<n)-1;
  std::array<Mask,2048> masks{};near.assign(n,0);
  for(int z=0;z<n;z++){
   if(pool[z]==0||pool[z]==A||pool[z]==B)fix|=Mask(1)<<z;
   for(int t=0;t<11;t++)masks[pool[z]^(1<<t)]|=Mask(1)<<z;
   for(int w=0;w<n;w++)if(cnt(pool[z]^pool[w])==2)near[z]|=Mask(1)<<w;
  }
  std::set<Mask> unique(masks.begin(),masks.end());unique.erase(0);all.assign(unique.begin(),unique.end());stars=all;
  std::sort(stars.begin(),stars.end(),[](Mask a,Mask b){return cnt(a)>cnt(b);});
  std::vector<Mask> maximal;for(auto s:stars)if(std::none_of(maximal.begin(),maximal.end(),[&](Mask v){return !(s&~v);}))maximal.push_back(s);
  stars=std::move(maximal);through.resize(n);
  for(auto s:stars)for(auto v=s;v;v&=v-1)through[bit(v)].push_back(s);
 }
 bool cover(Mask u,int c){
  if(!u)return true;if(!c)return false;
  int root=-1;for(Mask a=u;a;a&=a-1){int z=bit(a);if(root<0||through[z].size()<through[root].size())root=z;}
  for(auto s:through[root])if(cover(u&~s,c-1))return true;return false;
 }
 bool safe4(Mask w){
  for(Mask a=w;a;a&=a-1)for(Mask b=a&(a-1);b;b&=b-1)for(Mask c=b&(b-1);c;c&=c-1)for(Mask d=c&(c-1);d;d&=d-1){
   Mask r=(a&-a)|(b&-b)|(c&-c)|(d&-d);bool safe=true;
   for(Mask s:all)if(cnt(s&r)>=2&&!(s&w&~r)){safe=false;break;}
   if(safe)return true;
  }
  return false;
 }
 void init(Rup& solver){
  for(Mask s=fix;s;s&=s-1)solver.add(s&-s,0);
  for(Mask a=full;a;a&=a-1){
   Mask qa=Mask(1)<<bit(a);Mask remaining=(a&(a-1))&~near[bit(a)];
   for(Mask b=remaining;b;b&=b-1){
    Mask qb=Mask(1)<<bit(b);Mask next=(b&(b-1))&~near[bit(b)];
    for(Mask c=next;c;c&=c-1){
     Mask qc=Mask(1)<<bit(c);Mask residual=(c&(c-1))&~near[bit(c)];
     for(Mask d=residual;d;d&=d-1)solver.add(0,qa|qb|qc|(d&-d));
    }
   }
  }
 }
};
int main(){
 unsigned long long ntraces=0,nrup=0;
 for(int q=0;q<=2;q++){
  int A=15,B=((1<<q)-1)|(((1<<(4-q))-1)<<4);std::set<std::array<int,32>> seen;int num=0;
  for(int i=0;i<11;i++)for(int j=0;j<11;j++)for(int k=0;k<11;k++){
   std::array<int,32> role{};for(int t=0;t<11;t++)role[((A>>t)&1)|(((B>>t)&1)<<1)|((t==i)<<2)|((t==j)<<3)|((t==k)<<4)]++;
   if(!seen.insert(role).second)continue;
   Cube geometry(A,B,i,j,k);Rup solver;geometry.init(solver);
   int fileq,jj,n;std::cin>>fileq>>jj>>n;require(fileq==q&&jj==num++&&n==geometry.pool.size(),"wrong case header");
   for(int pv:geometry.pool){int v;std::cin>>v;require(v==pv,"wrong cube vertex");}
   int nt;std::cin>>nt;ntraces+=nt;
   for(int z=0;z<nt;z++){
    int kind;Mask m;std::cin>>kind>>m;require(!(m&~geometry.full),"extra geometric bit");
    if(kind==1){require(geometry.cover(m,4),"bad cover");solver.add(geometry.full^m,0);}
    else{require(kind==-1&&geometry.safe4(m),"bad safe set");solver.add(0,m);}
   }
   int np;std::cin>>np;nrup+=np;
   for(int z=0;z<np;z++){
    Mask pos,neg;std::cin>>pos>>neg;require(!((pos|neg)&~geometry.full),"extra RUP bit");
    if(!solver.check(pos,neg)){std::cerr<<"q,index,step "<<q<<" "<<jj<<" "<<z<<"\n";throw std::runtime_error("failed RUP");}
    solver.add(pos,neg);
   }
   require(solver.check(0,0),"empty clause unproved");require(bool(std::cin),"truncated packet");
  }
  std::cout<<"overlap "<<q<<" verified "<<num<<" anchor orbits\n"<<std::flush;
 }
 int trailing;require(!(std::cin>>trailing),"trailing record");
 std::cout<<"geometric clauses "<<ntraces<<", independently verified RUP additions "<<nrup<<"\n";
}
