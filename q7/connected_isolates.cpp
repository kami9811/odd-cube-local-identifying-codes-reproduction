// Fix five even isolates and enumerate the opposite parity. The low bit is
// punctured, so an open neighborhood on either parity projects to a Q6 ball.
// See proof.md for the mathematical completeness of these 28 branches.
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <numeric>
#include <vector>
using namespace std;
using M=uint64_t;
using U=unsigned long long;
int wt(M a){return __builtin_popcountll(a);}
int idx(M a){return __builtin_ctzll(a);}
M bit(int i){return M(1)<<i;}
M ball[64];  // dropping bit zero identifies both parity sides with Q6
U nodes=0,cands=0,passed=0, checked=0,solutions=0;
int shapeid=0,bsize=0,qmin=0;
M core;
int qlb[9];  // Lower bound on the even half, indexed by the allowed odd holes.
void validate(M A,M B){
    for(int x=0;x<64;x++){
        if(!(A&bit(x)) && !(B&ball[x]))abort();
        if(!(B&bit(x)) && !(A&ball[x]))abort();
        for(M v=ball[x];v;v&=v-1){
            int y=idx(v);
            if(!(B&(ball[x]&~bit(y))) && !(A&(ball[y]&~bit(x))))abort();
        }
    }
}
bool findA(vector<M> rows,int budget,M A,M B){
    if(rows.empty()){validate(A,B);cout<<"FOUND "<<shapeid<<" "<<A<<" "<<B<<" size "<<wt(A)+wt(B)<<"\n"<<flush;return true;}
    if(!budget)return false;
    sort(rows.begin(),rows.end(),[](M a,M b){return wt(a)<wt(b);});
    M used=0;int pack=0;
    for(M row:rows)if(!(used&row)){used|=row;if(++pack>budget)return false;}
    M options=rows.front();
    if(!options)return false;
    for(M v=options;v;v&=v-1){
        M z=v&-v;vector<M> rest;
        for(M r:rows)if(!(r&z))rest.push_back(r);
        if(findA(rest,budget-1,A|z,B))return true;
    }
    return false;
}
void candidate(M B){
    cands++;
    // For fixed B, all even holes belong to A. A word with a private neighbor
    // in B cannot be an isolated odd word. Rows below are the original
    // domination and edge-separation conditions after substituting B.
    M H=0,singles=0;int deg[64]{};
    for(int y=0;y<64;y++){
        M t=ball[y]&B;deg[y]=wt(t);
        if(!t)H|=bit(y);
        if(deg[y]==1)singles|=t;
    }
    int p=wt(H),r=wt(B&~singles);
    if(p+qmin>13 || r<qmin || qlb[13-p]>24-bsize)return;
    passed++;
    vector<M> rows;
    for(int x=0;x<64;x++){
        M N=ball[x];
        if(!(B&bit(x)) && !(H&N)) rows.push_back(N);
        for(M z=N;z;z&=z-1){
            int y=idx(z);if(deg[y]>(bool)(B&bit(x)))continue;
            M row=N&~bit(y);
            if(!(H&row))rows.push_back(row);
        }
    }
    checked++;
    if(findA(rows,24-bsize-p,H,B))solutions++;
}
void complete(M avail,int slots,M sel){
    if(!slots){candidate(sel);return;}
    for(M v=avail;v && wt(v)>=slots;v&=v-1){
        M z=v&-v;complete(v^z,slots-1,sel|z);
    }
}
void search_half(M uncovered,M avail,M sel,int slots,int skip){
    nodes++;
    int nu=wt(uncovered);
    if(nu>7*slots+skip || wt(avail)<slots)return;
    if(!slots){if(nu<=skip)candidate(sel);return;}
    if(!uncovered){complete(avail,slots,sel);return;}
    M opts=0; int low=65;
    // account for cells which can no longer be covered
    M fixed=0;
    for(M v=uncovered;v;v&=v-1){
        auto z=v&-v; M op=ball[idx(z)]&avail;
        if(!op){fixed|=z;continue;}
        int k=wt(op);if(k<low){low=k;opts=op;}
    }
    skip-=wt(fixed);if(skip<0)return;
    uncovered&=~fixed;
    if(!uncovered){complete(avail,slots,sel);return;}
    array<int,8> caps{};
    for(M z=avail;z;z&=z-1)caps[wt(ball[idx(z)]&uncovered)]++;
    int maxcov=0,l=slots;
    for(int k=7;k>=1&&l;k--){int t=min(l,caps[k]);maxcov+=k*t;l-=t;}
    if(wt(uncovered)>maxcov+skip)return;
    // Branches fixing the first chosen center meeting the pivot, followed by not covering it.
    for(M v=opts;v;v&=v-1){
        M z=v&-v;avail&=~z;
        search_half(uncovered&~ball[idx(z)],avail,sel|z,slots-1,skip);
    }
    if(skip)search_half(uncovered,avail,sel,slots,skip); // pivot is now forced missed and charged on next call
}
int main(int argc,char** argv){
    assert(argc==2 || argc==3);
    for(int x=0;x<64;x++){ball[x]=bit(x);for(int i=0;i<6;i++)ball[x]|=bit(x^(1<<i));}
    ifstream f(argv[1]);int target=argc>=3?atoi(argv[2]):-1;
    for(int i=0;i<28;i++){
        int num;f>>num;core=0;
        for(int j=0;j<5;j++){int z;f>>z;core|=bit(z>>1);}
        for(int j=0;j<9;j++)f>>qlb[j];
        assert(f && wt(core)==5);
        assert(num==i && is_sorted(qlb,qlb+9,greater<int>()));
        if(target!=-1 && target!=i)continue;
        M allowed=~M(0);for(M v=core;v;v&=v-1)allowed&=~ball[idx(v)];
        shapeid=i;
        for(bsize=7;bsize<=13;bsize++){
            qmin=0;while(qmin<9 && qlb[qmin]>24-bsize)qmin++;
            if(qmin==9)continue;
            nodes=cands=passed=checked=0;
            search_half(~core,allowed,0,bsize,8-qmin);
            cout<<i<<" B="<<bsize<<" q>="<<qmin<<" nodes "<<nodes<<" candidates "<<cands<<" excess "<<passed<<" hits "<<solutions<<"\n"<<flush;
            if(solutions)return 1;
        }
    }
}
