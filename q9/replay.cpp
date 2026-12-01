#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <map>
#include <numeric>
#include <set>
#include <unordered_map>
#include <vector>
#ifdef NDEBUG
#error This checker requires runtime assertions.
#endif

using Mask = std::array<uint64_t,4>;
using Map = std::array<uint16_t,512>;
using Words = std::array<int,32>;
struct Hash {
    size_t operator()(const Mask& a) const {
        size_t h=0;
        for(auto x:a) h ^= x + 0x9e3779b97f4a7c15ULL + (h<<6) + (h>>2);
        return h;
    }
};
void add(Mask& m,int x) { int b=x>>1; m[b>>6]|=1ULL<<(b&63); }
bool has(const Mask& m,int x) { int b=x>>1; return (m[b>>6]>>(b&63))&1; }
Words decode(const Mask& m,int parity) {
    Words out{}; int k=0;
    for(int w=0;w<4;w++) for(uint64_t v=m[w];v;v&=v-1) {
        int b=64*w+__builtin_ctzll(v);
        out.at(k++)=(b<<1)|(__builtin_parity((unsigned)b)^parity);
    }
    assert(k==32); return out;
}
Mask encode(const Words& w) { Mask m{}; for(int x:w) add(m,x); return m; }
Mask image(const Words& w,const Map& g) { Mask m{}; for(int x:w) add(m,g[x]); return m; }
struct Node { Mask mask; int parent,gen,type; };
struct State {int type; Mask odd;};
std::array<Map,9> gen;
std::vector<Node> nodes;
std::unordered_map<Mask,int,Hash> index_by_mask;
std::array<Words,4> seeds;
std::array<Mask,4> seed_masks;
std::array<std::vector<Map>,4> stabilizers;
std::array<std::map<Mask,int>,4> compatible;

Words normalise(int even_node,Words odd_words) {
    while(nodes[even_node].parent>=0) {
        const auto& node=nodes[even_node];
        for(int& x:odd_words) x=gen[node.gen][x];
        even_node=node.parent;
    }
    return odd_words;
}
State reverse_parity(const State& s) {
    int even_node=index_by_mask.at(s.odd); // xor 1 exchanges parity, preserving the projected index
    Words odd_words=seeds[s.type];
    for(int& x:odd_words) x^=1;
    return {nodes[even_node].type,encode(normalise(even_node,odd_words))};
}
void enumerate_half_orbits() {
    for(int x=0;x<512;x++) {
        for(int j=0;j<8;j++) {
            int d=((x>>j)^(x>>(j+1)))&1; gen[j][x]=x^(d*(3<<j));
        }
        gen[8][x]=x^3;
    }
    for(int i=0;i<4;i++) {
        int start=nodes.size();
        assert(index_by_mask.emplace(seed_masks[i],start).second);
        nodes.push_back({seed_masks[i],-1,-1,i});
        for(size_t k=start;k<nodes.size();k++) {
            Words words=decode(nodes[k].mask,0);
            for(int j=0;j<9;j++) {
                Mask m=image(words,gen[j]);
                int next=nodes.size();
                auto r=index_by_mask.emplace(m,next);
                if(r.second) nodes.push_back({m,(int)k,j,i});
                else assert(nodes.at(r.first->second).type==i);
            }
        }
        std::cout<<"half-orbit "<<i<<" "<<nodes.size()-start<<"\n";
    }
}
void check_half(const Words& seed) {
    assert(std::set<int>(seed.begin(),seed.end()).size()==32);
    Mask m=encode(seed);
    for(int coord=0;coord<9;coord++) {
        std::array<int,256> cover{};
        int below=(1<<coord)-1;
        for(int x:seed) {
            int y=(x&below)|((x>>(coord+1))<<coord);
            ++cover[y];
            for(int j=0;j<8;j++) ++cover[y^(1<<j)];
        }
        assert(*std::min_element(cover.begin(),cover.end())>=1);
    }
    for(int y=0;y<512;y++) if(__builtin_parity((unsigned)y)) {
        bool covered=false;
        for(int j=0;j<9;j++) covered|=has(m,y^(1<<j));
        assert(covered);
    }
}
void find_stabilizers() {
    std::array<std::array<std::set<int>,9>,4> coordinate_orbits{};
    std::array<int,9> p{};
    std::iota(p.begin(),p.end(),0);
    do {
        Map perm{}; for(int x=1;x<512;x++) perm[x]=perm[x&(x-1)] | (1<<p[__builtin_ctz((unsigned)x)]);
        for(int i=0;i<4;i++) {
            Words im; for(int j=0;j<32;j++) im[j]=perm[seeds[i][j]];
            for(int dst:seeds[i]) {
                int t=dst^im[0]; bool yes=true;
                for(int v:im) if(!has(seed_masks[i],t^v)) {yes=false;break;}
                if(!yes) continue;
                Map g; for(int x=0;x<512;x++) g[x]=t^perm[x];
                stabilizers[i].push_back(g);
                for(int j=0;j<9;j++) coordinate_orbits[i][j].insert(p[j]);
            }
        }
    } while(std::next_permutation(p.begin(),p.end()));
    for(int i=0;i<4;i++) {
        std::cout<<"stabilizer and puncture coordinate-orbit sizes "<<i<<" "<<stabilizers[i].size()<<" :";
        for(int j=0;j<9;j++) if(*coordinate_orbits[i][j].begin()==j) std::cout<<" "<<coordinate_orbits[i][j].size();
        std::cout<<"\n";
    }
}
// Literal closed-neighborhood identifying sets for every cube edge.
void verify_literal(int i,const Mask& odd) {
    bool selected[512]{}; for(int x:seeds[i]) selected[x]=true;
    for(int x:decode(odd,1)) selected[x]=true;
    std::array<std::array<uint64_t,8>,512> signatures{};
    for(int x=0;x<512;x++) {
        auto mark=[&](int y){if(selected[y]) signatures[x][y>>6]|=1ULL<<(y&63);};
        mark(x); for(int j=0;j<9;j++) mark(x^(1<<j));
        bool nonempty=false;for(auto b:signatures[x]) nonempty|=(b!=0);
        assert(nonempty);
    }
    for(int x=0;x<512;x++) for(int j=0;j<9;j++)
        if((x&(1<<j))==0) assert(signatures[x]!=signatures[x^(1<<j)]);
}
// Encode (N[x] symmetric_difference N[y]) intersect C != empty for every edge.
// E is fixed, so discard any edge already separated by an even codeword.
std::vector<Mask> edge_clauses(int i) {
    std::set<Mask> clauses;
    for(int x=0;x<512;x++) if(!__builtin_parity((unsigned)x)) {
        for(int j=0;j<9;j++) {
            int y=x^(1<<j); bool even_witness=false; Mask odd_options{};
            for(int z=0;z<512;z++) {
                bool nx=__builtin_popcount((unsigned)(x^z))<=1;
                bool ny=__builtin_popcount((unsigned)(y^z))<=1;
                if(nx==ny) continue;
                if(__builtin_parity((unsigned)z)) add(odd_options,z);
                else if(has(seed_masks[i],z)) even_witness=true;
            }
            if(!even_witness) clauses.insert(odd_options);
        }
    }
    return {clauses.begin(),clauses.end()};
}
std::array<std::array<int,4>,4> counts{};
void find_compatible() {
    for(int i=0;i<4;i++) {
        std::array<uint32_t,512> neighbours{};
        for(int a=0;a<32;a++) for(int j=0;j<9;j++) neighbours[seeds[i][a]^(1<<j)] |= 1U<<a;
        auto clauses=edge_clauses(i);
        for(const Node& node:nodes) {
            uint32_t one_or_more=0,two_or_more=0,needs_two=0;
            for(int y:decode(node.mask,1)) {
                uint32_t n=neighbours[y];
                assert(n);
                if((n&(n-1))==0) needs_two|=n;
                two_or_more |= one_or_more & n;
                one_or_more |= n;
            }
            assert(one_or_more==UINT32_MAX);
            bool all_edges=true;
            for(const Mask& clause:clauses) {
                uint64_t hit=0;
                for(int k=0;k<4;k++) hit|=clause[k]&node.mask[k];
                if(!hit) {all_edges=false;break;}
            }
            assert(all_edges==!(needs_two&~two_or_more));
            if(!all_edges) continue;
            verify_literal(i,node.mask);
            compatible[i][node.mask]=-1; counts[i][node.type]++;
        }
        std::cout<<"compatibility row "<<i<<" ("<<clauses.size()<<" distinct unresolved edge clauses) :";
        for(int x:counts[i]) std::cout<<" "<<x;
        std::cout<<"\n";
    }
}
struct Class {int aut,p4,c4,type1,type2; bool reversible;};
std::vector<Class> classes;
int mark_orbit(const State& s,int id) {
    int stab=0; Words w=decode(s.odd,1);
    for(const Map& g:stabilizers[s.type]) {
        Mask m=image(w,g);
        int& label=compatible[s.type].at(m);
        assert(label==-1 || label==id);
        label=id;
        stab+=m==s.odd;
    }
    return stab;
}
std::pair<int,int> components(int i,const Mask& odd) {
    std::set<int> remaining;
    for(int x:seeds[i]) remaining.insert(x);
    for(int x:decode(odd,1)) remaining.insert(x);
    int p4=0,c4=0;
    while(!remaining.empty()) {
        std::vector<int> q{*remaining.begin()}; remaining.erase(q[0]);
        for(size_t k=0;k<q.size();k++) for(int j=0;j<9;j++) {
            int y=q[k]^(1<<j); if(remaining.erase(y)) q.push_back(y);
        }
        assert(q.size()==4);
        int edges=0;
        for(int x:q) for(int y:q) if(__builtin_popcount((unsigned)(x^y))==1 && x<y) edges++;
        if(edges==3) {
            for(int x:q) {int degree=0;for(int y:q)degree+=(__builtin_popcount((unsigned)(x^y))==1);assert(degree<=2);}
            p4++;
        } else {assert(edges==4);c4++;}
    }
    return {p4,c4};
}
void quotient() {
    for(int i=0;i<4;i++) for(const auto& entry:compatible[i]) if(entry.second==-1) {
        int id=classes.size(); State s{i,entry.first},rev=reverse_parity(s);
        int same=mark_orbit(s,id);
        bool reversible=compatible[rev.type].at(rev.odd)==id;
        int same_rev=mark_orbit(rev,id); assert(same==same_rev);
        auto pq=components(i,s.odd);
        classes.push_back({same*(1+reversible),pq.first,pq.second,i,rev.type,reversible});
    }
    long long mass=0,half_mass=0;
    std::map<std::pair<int,int>,int> shape,pair_types;
    std::map<int,int> aut;
    for(auto c:classes) {
        assert(185794560 % c.aut == 0);
        mass+=185794560/c.aut; shape[{c.p4,c.c4}]++; aut[c.aut]++;
        pair_types[std::minmax(c.type1,c.type2)]++;
    }
    for(int i=0;i<4;i++) for(int j=0;j<4;j++) {
        assert(92897280 % stabilizers[i].size() == 0);
        long long orbit_size=std::count_if(nodes.begin(),nodes.end(),[&](const Node& n){return n.type==i;});
        assert(orbit_size*static_cast<long long>(stabilizers[i].size())==92897280LL);
        long long hij=92897280LL/stabilizers[i].size()*counts[i][j];
        long long hji=92897280LL/stabilizers[j].size()*counts[j][i];
        assert(hij==hji); half_mass+=hij;
    }
    assert(half_mass==mass);
    std::cout<<"classes "<<classes.size()<<" labelled "<<mass<<"\n";
    int reversible=0; for(auto c:classes) reversible+=c.reversible;
    std::cout<<"classes admitting a parity-exchanging automorphism "<<reversible<<"\n";
    for(auto kv:pair_types)std::cout<<"unordered pair of half types "<<kv.first.first<<" "<<kv.first.second<<" "<<kv.second<<"\n";
    for(auto kv:shape)std::cout<<"shape "<<kv.first.first<<" "<<kv.first.second<<" "<<kv.second<<"\n";
    for(auto kv:aut)std::cout<<"aut histogram "<<kv.first<<" "<<kv.second<<"\n";
}
int main() {
    for(int i=0;i<4;i++) {
        for(int& x:seeds[i]) {std::cin>>x;assert(x>=0&&x<512&&!__builtin_parity((unsigned)x));}
        seed_masks[i]=encode(seeds[i]); check_half(seeds[i]);
    }
    enumerate_half_orbits();
    find_stabilizers();
    find_compatible();
    quotient();
    int num_archive; std::cin>>num_archive; std::set<int> used;
    for(int k=0;k<num_archive;k++) {
        Words even,odd;int e=0,o=0;
        for(int j=0;j<64;j++) {int x;std::cin>>x;if(__builtin_parity((unsigned)x))odd.at(o++)=x;else even.at(e++)=x;}
        assert(e==32 && o==32);
        int node=index_by_mask.at(encode(even)),i=nodes[node].type;
        int id=compatible[i].at(encode(normalise(node,odd)));
        int a,p,c;std::cin>>a>>p>>c;
        assert(a==classes.at(id).aut && p==classes[id].p4 && c==classes[id].c4);
        assert(used.insert(id).second);
    }
    assert(used.size()==classes.size() && !std::cin.fail());
    std::cout<<"archive representatives and individual invariants verified "<<num_archive<<"\n";
}
