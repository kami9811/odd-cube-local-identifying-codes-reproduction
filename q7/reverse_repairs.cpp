#include <cassert>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <vector>
using namespace std;using M=uint64_t;
M ball[64];
M bit(int i){return M(1)<<i;}
int ix(M a){return __builtin_ctzll(a);}
int wt(M a){return __builtin_popcountll(a);}
struct Partial{M remain, hole;int cut;};
void cuts(M s,M avail,int k,vector<Partial>& out){
    M image=0;for(M g=s;g;g&=g-1)image|=ball[ix(g)];
    out.push_back({s,~image,k});
    if(k<3)for(M g=avail;g;g&=g-1){M z=g&-g;cuts(s&~z,g^z,k+1,out);}
}
bool lid(M a,M b){
    for(int x=0;x<64;x++){
        if(!(a&bit(x))&&!(b&ball[x]))return false;
        if(!(b&bit(x))&&!(a&ball[x]))return false;
        for(M v=ball[x];v;v&=v-1){int y=ix(v);
            if(!(b&(ball[x]&~bit(y)))&&!(a&(ball[y]&~bit(x))))return false;
        }
    }
    return true;
}
int main(int argc,char**argv){
    assert(argc==2);
    for(int x=0;x<64;x++){ball[x]=bit(x);for(int i=0;i<6;i++)ball[x]|=bit(x^(1<<i));}
    ifstream in(argv[1]);vector<M> covers;M m;
    while(in>>m)covers.push_back(m);
    assert(covers.size()==2240);
    // Every optimum parity cover has four private opposite neighbors at each word.
    for(M cover:covers){
        int priv[64]={};
        for(int y=0;y<64;y++){
            M neighbors=ball[y]&cover;
            assert(neighbors);
            if(wt(neighbors)==1)priv[ix(neighbors)]++;
        }
        for(M v=cover;v;v&=v-1)assert(priv[ix(v)]==4);
    }
    vector<Partial> e;cuts(covers[0],covers[0],0,e);
    long long tries=0,grown=0,found=0;
    for(M b:covers){
        vector<Partial> o;cuts(b,b,0,o);
        for(auto x:e)for(auto y:o){
            if(!x.cut&&!y.cut)continue;
            if(x.cut+y.cut>3)continue;
            tries++;M A=x.remain|y.hole,B=y.remain|x.hole;
            if(wt(A)+wt(B)!=24)continue;
            grown++;
            if(lid(A,B)){++found;if(found<6)cout<<"candidate "<<hex<<A<<" "<<B<<dec<<"\n";}
        }
    }
    assert(tries==5205760 && grown==552 && found==0);
    cout<<"repair inversions "<<tries<<" size 24 "<<grown<<" local ID "<<found<<"\n";
}
