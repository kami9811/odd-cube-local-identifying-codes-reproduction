from itertools import combinations
from math import comb
def choose(n,k):return comb(n,k) if 0<=k<=n else 0
def K(j,d,n):return sum((-1)**a*choose(d,a)*choose(n-d,j-a) for a in range(j+1))
def distance(a,b):return bin(a^b).count('1')
w={0:6,1:4,2:2,3:1,7:1,8:2,9:4}
for n in (7,8,9):
    row=[sum(c*K(j,d,n) for j,c in w.items()) for d in range(n+1)]
    assert max(row[3:])==0
    if n==9:assert row[0]==256
    print('common fixed coordinates',n,'Walsh sums',row)
for d in range(3,12):
    cost=(d-1)*(d-2)+(11-d)*2*((d-1)//2)
    assert cost==(18 if d==3 else 20) if d in [3,4] else cost>20
    print('covered degree',d,'intrinsic and direct-neighbor cost',cost)
L={7}|{1<<i for i in range(3,11)}
edges=[{a,b} for a,b in combinations(L,2) if distance(a,b)==4]
assert len(edges)==8 and all(7 in z for z in edges)
assert all(e&f for e,f in combinations(edges,2))
for a,b in combinations(L,2):
    if distance(a,b)==2:
        common={v for v in range(2048) if distance(a,v)==distance(b,v)==1}
        assert common=={0,a^b}
for a,b,c,d in combinations(range(11),4):
    pts=[(1<<i)^(1<<j) for i in [a,b] for j in [c,d]]
    pairs=[set(t) for t in combinations(pts,2) if distance(*t)==4]
    assert len(pairs)==2 and not pairs[0]&pairs[1]
assert 11*101-1024+10==97 and 100*101-10240+9*10+70==20
assert (97-5)//2==46 and 256//6==42
print('defect-set and face counts checked. A balanced pair of opposite pentagons remains possible by these arguments.')

# Recalculate the final fifteen admissible histograms in the size-211 argument.
from pathlib import Path
from collections import Counter
rows=Path(__file__).with_name('single-case-histograms.txt').read_text().splitlines()
answers=Counter()
for row in rows:
    if row.startswith('#'):continue
    p,m,*high=map(int,row.split())
    degree_two_twice=11*p-m-sum(high)
    assert degree_two_twice%2==0 and degree_two_twice>=0
    assert (degree_two_twice//2+sum(choose(t,2) for t in high))%2==0
    u=m+sum(t%2 for t in high)
    D=100*100-10240+9*p+u
    E=11*100-1024+p
    assert D==0 and (E%2 or E//2>256//6)
    answers[p,E,D]+=1
assert answers=={(17,93,0):8,(18,94,0):7}
print('All 15 main-proof histograms independently excluded by the face bound:',dict(answers))
