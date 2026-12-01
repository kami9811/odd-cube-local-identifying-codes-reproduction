"""Check the fractionally relaxed lower-bound file using only integer arithmetic."""
from pathlib import Path
import json

HERE=Path(__file__).resolve().parent
rows=(HERE/"q7-certlp.in").read_text().splitlines()
proofs=json.loads((HERE/"q7-certlp-duals.json").read_text())
odd={v for v in range(128) if bin(v).count("1")%2}
even=set(range(128))-odd
nb=[{v^(1<<i) for i in range(7)} for v in range(128)]

if len(rows)!=28 or len(proofs)!=28:
    raise ValueError("incomplete set of shapes")
for line, certificates in zip(rows,proofs):
    data=list(map(int,line.split()));S=set(data[1:6])
    if len(S)!=5 or not S<=even or len(certificates)!=8 or len(data)!=14:
        raise ValueError("malformed shape or budget table")
    targets=sorted(y for y in odd if len(nb[y]&S)<2)
    for q,(L,mu,zz) in enumerate(certificates):
        if L<=0 or mu<0 or len(zz)!=len(targets) or min(zz)<0:
            raise ValueError("malformed dual")
        weights=dict(zip(targets,zz))
        if any(sum(weights.get(y,0) for y in nb[x])>L for x in even-S):
            raise ValueError("a center exceeds its dual capacity")
        if any(weights[y]>mu for y in targets if not nb[y]&S):
            raise ValueError("a missed point exceeds the allowed penalty")
        residual=sum(zz)-q*mu
        lb=5+(residual+L-1)//L
        if lb!=data[6+q]:
            raise ValueError("exported lower bound does not follow")
print("verified 224 integral dual certificates covering 28 shapes and eight hole budgets")
