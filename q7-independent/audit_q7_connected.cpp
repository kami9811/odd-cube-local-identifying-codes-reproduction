// Independent fixed-order subset enumeration with actual Q7 ball/edge constraints.
#include <algorithm>
#include <array>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <vector>

using M=std::uint64_t;
struct Row{M e=0,o=0;};
static std::vector<Row> rows;
static std::array<M,64> ball;
static M bit(int p){return M(1)<<p;}
static int pc(M a){return __builtin_popcountll(a);}
static int index(M a){return __builtin_ctzll(a);}

static void build_rows(){
    for(int y=0;y<64;++y){ball[y]=bit(y);for(int j=0;j<6;++j)ball[y]|=bit(y^(1<<j));}
    std::array<Row,128> nb{};
    for(int x=0;x<128;++x){
        for(int v=0;v<128;++v)if(pc(unsigned(x^v))<=1){
            auto& side=__builtin_parity(unsigned(v))?nb[x].o:nb[x].e;
            side|=bit(v%64);
        }
        rows.push_back(nb[x]);
    }
    for(int x=0;x<128;++x)for(int i=0;i<7;++i)if(!(x&(1<<i))){
        auto a=nb[x],b=nb[x^(1<<i)];rows.push_back({a.e^b.e,a.o^b.o});
    }
}

static bool hit(const std::vector<M>& clauses,int allowed){
    if(clauses.empty())return true;
    if(allowed<1)return false;
    M first=clauses.front(),used=0;int disjoint=0;
    for(M row:clauses){
        if(!row)return false;
        if(pc(row)<pc(first))first=row;
        if(!(row&used)){used|=row;if(++disjoint>allowed)return false;}
    }
    for(M u=first;u;u&=u-1){
        M x=u&-u;std::vector<M> rest;rest.reserve(clauses.size());
        for(M row:clauses)if(!(row&x))rest.push_back(row);
        if(hit(rest,allowed-1))return true;
    }
    return false;
}

struct Search{
    std::vector<int> opts;std::vector<M> suffix;M core=0;
    int b=0,skip=0;std::uint64_t nodes=0,ncandidate=0,nsolutions=0;
    Search(M S,int k,int miss):core(S),b(k),skip(miss){
        for(int y=0;y<64;++y)if(!(ball[y]&S))opts.push_back(y);
        // This order is fixed throughout each search, independent of uncovered pivots.
        std::array<int,64> supports{};
        for(int x:opts)for(M u=ball[x];u;u&=u-1)++supports[index(u)];
        std::sort(opts.begin(),opts.end(),[&](int u,int v){
            int p=0,q=0;
            for(M x=ball[u];x;x&=x-1)p+=64/(supports[index(x)]+1);
            for(M x=ball[v];x;x&=x-1)q+=64/(supports[index(x)]+1);
            return p>q || (p==q && u<v);
        });
        suffix.assign(opts.size()+1,0);
        for(int j=int(opts.size())-1;j>=0;--j)suffix[j]=suffix[j+1]|ball[opts[j]];
    }
    void examine(M B,M holes){
        ++ncandidate;
        if((holes&core)!=core)throw std::runtime_error("selected cores were not isolated");
        int budget=24-b-pc(holes);
        if(budget<0)return;
        std::vector<M> unmet;
        for(auto rr:rows){
            if((B&rr.o)||(holes&rr.e))continue;
            if(!rr.e)return;
            unmet.push_back(rr.e);
        }
        std::sort(unmet.begin(),unmet.end());unmet.erase(std::unique(unmet.begin(),unmet.end()),unmet.end());
        if(hit(unmet,budget))++nsolutions;
    }
    void walk(int pos,int left,M B,M unc){
        ++nodes;
        if(!left){if(pc(unc)<=skip)examine(B,unc|core);return;}
        int available=opts.size()-pos;
        if(available<left || pc(unc)>7*left+skip || pc(unc&~suffix[pos])>skip)return;
        if(pc(unc)>skip){
            std::array<int,8> hist{};
            for(int j=pos;j<(int)opts.size();++j)++hist[pc(ball[opts[j]]&unc)];
            int reach=0,rest=left;
            for(int k=7;k>0&&rest;--k){int take=std::min(hist[k],rest);rest-=take;reach+=take*k;}
            if(pc(unc)>reach+skip)return;
        }
        int x=opts[pos];
        walk(pos+1,left-1,B|bit(x),unc&~ball[x]);
        walk(pos+1,left,B,unc);
    }
};

int main(int argc,char** argv){
    if(argc<2)return 1;
    build_rows();
    std::ifstream in(argv[1]);int k;std::uint64_t all=0;
    while(in>>k){
        M S=0;int x,qb[8];
        for(int j=0;j<5;++j){in>>x;S|=bit(x%64);}
        for(int& v:qb)in>>v;
        for(int b=7;b<=13;++b){
            int qmin=0;while(qmin<8&&qb[qmin]>24-b)++qmin;
            if(qmin==8)continue;
            Search search(S,b,7-qmin);search.walk(0,b,0,~S);
            if(search.nsolutions)throw std::runtime_error("unexpected feasible completion");
            std::cout<<k<<" B="<<b<<" candidates "<<search.ncandidate<<" valid "<<search.nsolutions
                     <<" DFS nodes "<<search.nodes<<std::endl;
            all+=search.ncandidate;
        }
    }
    std::cout<<"candidates from all fixed-order searches "<<all<<std::endl;
}
