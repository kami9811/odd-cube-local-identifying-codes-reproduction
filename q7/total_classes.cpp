// Classify total-dominating local identifying codes of size 24 in Q7.
// Build with a C++17 compiler supporting unsigned __int128 (Clang or GCC).
#include <algorithm>
#include <array>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <limits>
#include <map>
#include <set>
#include <sstream>
#include <stdexcept>
#include <vector>

using Mask = unsigned __int128;
using AxisPermutation = std::array<int, 128>;
static std::array<Mask, 7> zero_bits;
static std::array<Mask, 128> ball;
static std::vector<AxisPermutation> permutations;
static Mask bit(int v) {return Mask(1) << v;}
static int parity(int v) {return __builtin_parity(static_cast<unsigned>(v));}
static void require(bool yes) {if (!yes) throw std::runtime_error("verification failed");}

static void setup() {
    for (int v = 0; v < 128; ++v) {
        ball[v] = bit(v);
        for (int i = 0; i < 7; ++i) {
            ball[v] |= bit(v ^ (1 << i));
            if (!(v & (1 << i))) zero_bits[i] |= bit(v);
        }
    }
    std::array<int,7> axes{0,1,2,3,4,5,6};
    do {
        AxisPermutation range{};
        for (int v = 1; v < 128; ++v) {
            int i = __builtin_ctz(static_cast<unsigned>(v));
            range[v] = range[v ^ (1 << i)] ^ (1 << axes[i]);
        }
        permutations.push_back(range);
    } while (std::next_permutation(axes.begin(), axes.end()));
}

static std::vector<int> words(Mask v) {
    std::vector<int> answer;
    for (int x = 0; x < 128; ++x) if (v & bit(x)) answer.push_back(x);
    return answer;
}

static Mask permute(const std::vector<int>& list, const AxisPermutation& p) {
    Mask v = 0;
    for (int x : list) v |= bit(p[x]);
    return v;
}

static std::array<Mask, 128> translations(Mask a) {
    std::array<Mask, 128> result;
    result[0] = a;
    for (int t = 1; t < 128; ++t) {
        int i = __builtin_ctz(static_cast<unsigned>(t));
        int shift = 1 << i;
        Mask prev = result[t ^ shift];
        result[t] = ((prev & zero_bits[i]) << shift) | ((prev & ~zero_bits[i]) >> shift);
    }
    return result;
}

static std::vector<Mask> read_seeds(const char* name) {
    std::ifstream file(name); std::vector<Mask> result; Mask current = 0;
    std::string line;
    while (std::getline(file, line)) {
        std::istringstream in(line); int k = 0, a, x = 0;
        while (in >> a) {require(a==0 || a==1); x = 2*x + a; ++k;}
        if (!k) {if (current) result.push_back(current); current=0; continue;}
        require(k==6); current |= bit(x | (parity(x) << 6));
    }
    if (current) result.push_back(current);
    require(result.size()==2);
    for (Mask m : result) require(words(m).size()==12);
    return result;
}

static bool valid(Mask c) {
    std::array<Mask,128> signatures;
    for (int x = 0; x < 128; ++x) {
        signatures[x] = ball[x] & c;
        if (!(signatures[x] & ~bit(x))) return false;
    }
    for (int x = 0; x < 128; ++x) {
        for (int i = 0; i < 7; ++i) {
            if (x & (1 << i)) continue;
            if (signatures[x] == signatures[x ^ (1 << i)]) return false;
        }
    }
    return true;
}

struct Orbit {
    Mask key_full = ~Mask(0), key_even = ~Mask(0);
    unsigned stab_full = 0, stab_even = 0;
};

static Orbit orbit(Mask c) {
    Orbit res; auto list = words(c);
    for (const auto& p : permutations) {
        auto moved = translations(permute(list,p));
        for (int t = 0; t < 128; ++t) {
            Mask d = moved[t]; res.key_full = std::min(res.key_full,d);
            if (d == c) ++res.stab_full;
            if (parity(t)) continue;
            res.key_even = std::min(res.key_even,d);
            if (d == c) ++res.stab_even;
        }
    }
    return res;
}

int main(int argc, char** argv) {
    setup();
    std::vector<Mask> seeds;
    std::set<Mask> halves, enumerated;
    if (argc==3 && std::string(argv[1])=="--masks") {
        std::ifstream in(argv[2]); std::uint64_t m;
        while (in>>m) {
            Mask h=0;
            for (int x=0;x<64;++x) if (m&(std::uint64_t(1)<<x)) h |= bit(x|(parity(x)<<6));
            require(words(h).size()==12);enumerated.insert(h);
        }
        require(enumerated.size()==2240);seeds.push_back(*enumerated.begin());
    } else {
        seeds = read_seeds(argc > 1 ? argv[1] : "K_6_1_classif.txt");
    }
    for (Mask s : seeds) {
        auto list=words(s); std::set<Mask> single;
        for (const auto& p : permutations) {
            auto moved = translations(permute(list,p));
            for (int t = 0; t < 128; ++t) if (!parity(t)) single.insert(moved[t]);
        }
        if (halves.empty()) halves=single;
        else require(halves==single);
    }
    if (!enumerated.empty()) require(enumerated==halves);
    // Equal parity halves of a total-dominating 24-word code both have size
    // 12 by K(6,1)=12. Puncturing bijects each onto an optimal Q6 cover.
    auto e = seeds.front();
    std::map<Mask,Orbit> even_classes, full_classes;
    unsigned admissible=0;
    for (Mask f : halves) {
        auto o=translations(f)[64];
        Mask c=e|o;
        if (!valid(c)) continue;
        ++admissible; auto info=orbit(c);
        even_classes[info.key_even]=info; full_classes[info.key_full]=info;
    }
    std::uint64_t total=0;
    for (const auto& [rep, info] : full_classes) {
        std::cout << "full orbit " << 645120/info.stab_full << " stabilizers full/even "
                  << info.stab_full << "/" << info.stab_even << " words";
        for (int x : words(rep)) std::cout << " " << x;
        std::cout << "\n";
        total+=645120/info.stab_full;
    }
    std::cout << "distinct even halves " << halves.size() << " admissible odd halves " << admissible
              << " parity-preserving classes " << even_classes.size() << " full classes " << full_classes.size()
              << " labelled " << total << "\n";
    require(total == halves.size()*admissible);
}
