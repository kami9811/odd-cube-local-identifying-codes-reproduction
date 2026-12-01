"""Exact arithmetic for k=211 and a deficit of three on one parity."""
from pathlib import Path
from math import comb
from importlib.util import spec_from_file_location, module_from_spec
import json
HERE=Path(__file__).resolve().parent
spec=spec_from_file_location("turan", HERE/"turan-small.py")
turan=module_from_spec(spec)
spec.loader.exec_module(turan)

def partitions(x,lo=1):
    if x==0:
        yield ()
    for j in range(lo,x+1):
        for rest in partitions(x-j,j):
            yield (j,)+rest

def eligible(p,q,m,x):
    small=max(0,q*(11-q))
    return (13*(p+q)+m+small<=310 and
            12*(p+q)+m+small+3*x<=310 and
            152*(p+q)+153*(m+small)<=255*62 and
            9*p+m+x>=240)

def main():
    small=[(p,q,m,x) for p in range(24) for q in range(24-p)
           for m in range(min(11*p,104)+1) for x in range(104)
           if eligible(p,q,m,x)]
    assert all(16<=p<=19 and q==0 for p,q,m,x in small)
    cert=[json.loads(f.read_text()) for f in [HERE/name for name in ['by4-1.json','by4-4.json','by4-5.json']]]
    hist=[]
    for p,q,m,x in small:
        if any(sum(a*b for a,b in zip(c['coeff'],[0,11,p,0,0,m,0,x]))>62*c['scale'] for c in cert):
            continue
        for excess in partitions(x):
            hi=tuple(2+j for j in excess)
            u=m+sum(b%2 for b in hi)
            if 9*p+u<240:continue
            d2=11*p-m-sum(hi)
            if d2<0 or d2%2:continue
            pairs=d2//2+sum(comb(b,2) for b in hi)
            if pairs%2:continue
            hist.append((p,m,hi,u,pairs//2,sum(comb(b,3) for b in hi)))
    assert len(hist)==15 and all(9*p+u==240 for p,m,hi,u,e,t in hist)
    remain=[]
    for p,m,hi,u,e,t in hist:
        if p%2:continue
        if turan.bound(p,4,t)>e:continue
        remain.append((p,m,hi,u,e,t))
    assert remain==[(18,73,(3,3,3,3,5),78,38,14)]
    p,m,hi,u,e,t=remain[0];dp={0:0}
    for i in range(p):
        nd={}
        for total,base in dp.items():
            for d in range(4 if i<5 else 0,p):
                if total+d>2*e:continue
                b=turan.bound(p-1-d,3,t-10 if i<5 else t)
                val=base+b+d*d
                nd[total+d]=min(nd.get(total+d,10**7),val)
        dp=nd
    assert dp[2*e]==755 and dp[2*e]>p*e+3*t
    print('feasible scalar tuples before asymmetric charging',len(small))
    print('asymmetric certificates',len(cert),'exact b histograms',len(hist))
    print('remaining after partial-cover parity and Turan recurrence',remain)
    print('last anti-neighborhood bound',dp[2*e],'>',p*e+3*t)
if __name__=='__main__':main()
