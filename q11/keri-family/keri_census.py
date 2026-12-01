"""Classify all 240-codes whose two halves are isometric to the stated seed."""
from itertools import permutations,product
from collections import Counter,defaultdict
from math import factorial
from pathlib import Path

ROOT=Path(__file__).resolve().parent
ID=tuple(range(11))

def act(p,x):return sum(1<<i for j,i in enumerate(p) if x>>j&1)
def comp(a,b):
    p,t=a;q,u=b
    return tuple(p[i] for i in q),t^act(p,u)
def inv(a):
    p,t=a;r=tuple(p.index(i) for i in ID);return r,act(r,t)
def key(T):return min(comp(a,comp(T,b)) for a in A for b in A)
def file_words(path,Z):path.write_text(' '.join(map(str,sorted(Z)))+'\n')

D={int(''.join(l.split()),2) for l in (ROOT/'K_10_1.txt').read_text().splitlines() if l.strip()}
E={d|(d.bit_count()%2<<10) for d in D}
def neighbors(x):return [x^(1<<i) for i in ID]
degrees={x:len(set(neighbors(x))&E) for x in range(2048)}
patt=[tuple(sum(degrees[x^(1<<i)]==k for x in E) for k in range(1,5)) for i in ID]
parts=defaultdict(list)
for i,keyp in enumerate(patt):parts[keyp].append(i)
A=[]
for blocks in product(*(permutations(part) for part in parts.values())):
    p=list(ID)
    for part,block in zip(parts.values(),blocks):
        for i,j in zip(part,block):p[i]=j
    p=tuple(p);F={act(p,x) for x in E}
    for y in E:
        t=y^min(F)
        if {x^t for x in F}==E:A.append((p,t))
assert len(A)==8 and (ID,0) in A
print('affine stabilizer',len(A),'axis blocks',list(parts.values()))

passes=[];maps=0;all_p=0;double=0
for i in range(4):
    ls=(ROOT/f'keridouble{i}.log').read_text().splitlines()
    q=ls[-1].split();assert q[0]=='done';all_p+=int(q[4]);double+=int(q[6]);maps+=int(q[8])
    for l in ls[:-1]:
        s=l.split();assert s[0]=='pass';passes.append((tuple(map(int,s[3:14])),int(s[1])))
assert all_p==factorial(11)
known={key(T) for T in passes}
unmarked=sorted({min(k,key(inv(k))) for k in known})
assert {key(inv(k)) for k in known}==known
orbs=Counter()
out=ROOT/'seeds';out.mkdir(exist_ok=True)
even_group=1024*factorial(11);full=2*even_group
print('coordinate permutations',all_p,'double cosets',double,'affine maps',maps)
private_min=240
for i,k in enumerate(unmarked):
    p,t=k;C=E|{act(p,x)^t for x in E}
    assert len(C)==240
    trace=[C.intersection([x]+neighbors(x)) for x in range(2048)]
    assert all(trace) and all(trace[x]!=trace[y] for x in range(2048) for y in neighbors(x))
    rows=trace+[trace[x]^trace[y] for x in range(2048) for y in neighbors(x) if x<y]
    private={next(iter(row)) for row in rows if len(row)==1}
    private_min=min(private_min,len(private))
    assert private==C
    same=sum(comp(inv(k),comp(g,k)) in A for g in A)
    z=(1+(key(inv(k))==k))*same;orbs[full//z]+=1
    file_words(out/f'keri240-class{i:02}.txt',C)
    print('full class',i,'full stabilizer',z,'same parity stabilizer',same,'shift',t,'p',*p)
count=(even_group//len(A))*(maps//len(A))
assert maps%len(A)==0 and count==sum(v*n for v,n in orbs.items())
print('relative marked classes',len(known),'full classes',len(unmarked),'odd halves for a fixed even half',maps//len(A),'labelled family',count,'orbit distribution',dict(sorted(orbs.items())))
print('all 34 codes inclusion minimal, minimum number of selected words having a private constraint',private_min)
