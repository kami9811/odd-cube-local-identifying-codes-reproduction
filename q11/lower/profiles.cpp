#include <algorithm>
#include <array>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <vector>

struct Type { int selected, degree, isolates; };
constexpr Type types[] = {{0,1,0},{0,2,0},{0,2,1},{0,2,2}, {0,3,0},{0,3,1},{0,3,2},{0,3,3}, {1,0,0},{1,1,0},{1,2,0},{1,3,0}};
constexpr int count_types = sizeof(types)/sizeof(Type);
struct Interval {int lo, hi;};
using Histogram = std::array<uint8_t, count_types>;
int n = 11;
std::ofstream compressed;
long long accepted = 0, proposed = 0;

// Each distance-two word corresponds to one edge on the coordinate indices.
// For degree lower and upper bounds, the simple graph's degree sum in any
// k-subset is at most k(k-1)+sum_outside min(degree_bound,k).
bool possible_graph(std::vector<Interval> v) {
    bool fixed = true;
    int total = 0;
    for (const auto& d : v) {
        if (d.lo > d.hi) return false;
        fixed &= d.lo == d.hi;
        total += d.lo;
    }
    if (fixed && total % 2) return false;
    for (int k = 1; k <= n; ++k) {
        std::array<int, 20> coeff{};
        int budget = k*(k-1);
        for (int j = 0; j < n; ++j) {
            int term = std::min(v[j].hi, k);
            budget += term;
            coeff[j] = v[j].lo + term;
        }
        std::sort(coeff.begin(), coeff.begin()+n, std::greater<int>());
        for (int i = 0; i < k; ++i) budget -= coeff[i];
        if (budget < 0) return false;
    }
    return true;
}

void accept(const Histogram& c) {
    int degree = c[8]+c[9]+c[10]+c[11], icount = c[8];
    for (int selected=0; selected<=1; ++selected) {
        proposed++;
        int isolate = selected && degree == 0;
        int typ = -1;
        for (int j = 0; j < count_types; ++j) {
            if (types[j].selected == selected && types[j].degree == std::min(3,degree)
                && types[j].isolates == std::min(3,icount)) typ = j;
        }
        if (typ < 0) continue;
        bool legal = true;
        std::vector<Interval> all, isolated, other;
        for (int j = 0; j < count_types && legal; ++j) {
            if (!c[j]) continue;
            const auto t = types[j];
            if (degree == t.selected && t.degree == selected) { legal=false; break; }
            int r0 = t.degree, r1 = t.degree == 3 ? n : t.degree;
            int b0 = t.isolates, b1 = t.isolates == 3 ? r1 : t.isolates;
            if (r1 < selected || b1 < isolate || r1-b0 < selected-isolate) {legal=false;break;}
            int low_noniso = std::max(0,r0-b1-selected+isolate);
            int hi_noniso = std::min(n-1,r1-b0-selected+isolate);
            Interval d{std::max(0,r0-selected),std::min(n-1,r1-selected)};
            Interval b{std::max(0,b0-isolate),std::min(n-1,b1-isolate)};
            Interval u{low_noniso,hi_noniso};
            for (int k=0;k<c[j];++k) {all.push_back(d);isolated.push_back(b);other.push_back(u);}
        }
        if (!legal || !possible_graph(isolated) || !possible_graph(all) || !possible_graph(other)) continue;
        uint8_t profile = typ;
        compressed.write(reinterpret_cast<const char*>(&profile),1);
        compressed.write(reinterpret_cast<const char*>(c.data()),count_types);
        ++accepted;
    }
}
void compose(Histogram& c,int remaining,int pos) {
    if(pos == count_types-1) {c[pos]=remaining;accept(c);return;}
    for (int v=0;v<=remaining;++v){c[pos]=v;compose(c,remaining-v,pos+1);}
}
int main(int argc,char**argv) {
    if(argc!=3)throw std::runtime_error("usage: profiles <cube dimension 3..19> <binary output>");
    n=std::stoi(argv[1]);if(n<3||n>19)throw std::runtime_error("dimension");
    compressed.open(argv[2],std::ios::binary); if(!compressed)throw std::runtime_error("output");
    Histogram c{};compose(c,n,0);std::cout<<"dimension "<<n<<" candidate "<<proposed<<" feasible superset "<<accepted<<"\n";
}
