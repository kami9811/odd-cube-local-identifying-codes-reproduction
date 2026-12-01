// Enumerate all binary radius-one coverings of Q6 using at most twelve words.
// Fix one selected position at zero, then restore all translations at the end.
#include <algorithm>
#include <array>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <set>
#include <stdexcept>
#include <vector>

using Mask = std::uint64_t;
static std::array<Mask,64> balls;
static std::set<Mask> anchored, all;
static std::uint64_t nodes=0;
static int minimum=13;
static int pop(Mask x) {return __builtin_popcountll(x);}
static int first(Mask x) {return __builtin_ctzll(x);}
static Mask bit(int x) {return Mask(1)<<x;}

static void search(Mask uncovered, Mask available, Mask selected, int slots) {
    ++nodes;
    if (!uncovered) {
        minimum=std::min(minimum,pop(selected));anchored.insert(selected);
        return;
    }
    int n=pop(uncovered);
    if (!slots || n>7*slots) return;
    int min_options=8; Mask row=0;
    // A row represents one uncovered cube point. It must acquire a center
    // in its available radius-one ball, and disjoint rows need distinct centers.
    Mask used=0; int disjoint=0;
    for (Mask u=uncovered;u;u&=u-1) {
        int x=first(u); Mask r=balls[x]&available;int m=pop(r);
        if (!m) return;
        if (m<min_options) {min_options=m;row=r;}
        if (!(used&r)) {used|=r;if (++disjoint>slots) return;}
    }
    std::array<int,8> count{}; // Gains bound how many uncovered words slots can reach.
    for (Mask a=available;a;a&=a-1) ++count[pop(balls[first(a)]&uncovered)];
    int capacity=0, left=slots;
    for (int gain=7;gain>0 && left;--gain) {
        int take=std::min(left,count[gain]);left-=take;capacity+=gain*take;
    }
    if (capacity<n) return;
    // Branch on the first selected member of this row. At the next alternative
    // earlier alternatives stay excluded; this partitions possible completions.
    for (;row;row &= row-1) {
        int x=first(row);
        available &= ~bit(x);
        search(uncovered&~balls[x],available,selected|bit(x),slots-1);
    }
}

static Mask translate(Mask set,int t) {
    Mask out=0;
    for (;set;set&=set-1) out|=bit(first(set)^t);
    return out;
}

int main(int argc, char** argv) {
    for (int x=0;x<64;++x) {
        balls[x]=bit(x);
        for (int i=0;i<6;++i) balls[x]|=bit(x^(1<<i));
    }
    search(~balls[0],~bit(0),bit(0),11);
    for (Mask c:anchored) for (int t=0;t<64;++t) all.insert(translate(c,t));
    std::cout << "search nodes " << nodes << " minimum " << minimum
              << " anchored optimal covers " << anchored.size()
              << " all optimal covers " << all.size() << "\n";
    if (argc>1) {
        std::ofstream file(argv[1]);
        for (Mask c:all) file << c << "\n";
    }
    if (minimum != 12 || all.size()!=2240 || 64*anchored.size()!=12*all.size())
        throw std::runtime_error("unexpected enumeration");
}
