from functools import lru_cache
from math import comb
INF=10**7
@lru_cache(None)
def bound(n,alpha,tris):
 if n==0:return 0
 if alpha==0:return INF
 if n<=alpha:return 0
 if alpha==1:return comb(n,2) if comb(n,3)<=tris else INF
 # In every anti-neighborhood the independence number decreases by one.
 # For an edge uv, its contribution ranges over vertices adjacent to neither u nor v.
 # The sum of all induced anti-neighborhood edges is n e - sum d^2 + 3 triangles.
 items=[(d,d*d+bound(n-1-d,alpha-1,tris)) for d in range(n)]
 dp={0:0}
 for _ in range(n):
  nd={}
  for z,w in dp.items():
   for d,a in items:
    if a==INF or w+a>=INF:continue
    if w+a<nd.get(z+d,INF):nd[z+d]=w+a
  dp=nd
 vals=[v//2 for v,w in dp.items() if not v%2 and w<=n*(v//2)+3*tris]
 return min(vals,default=INF)

if __name__=='__main__':
 for T in range(4,18):print(T,bound(18,4,T))
