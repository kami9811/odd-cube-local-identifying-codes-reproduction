"""Constraint-generation cross-check for a maximum independent triple in the halved cube."""
from functools import lru_cache
from itertools import product,combinations
from pathlib import Path
from pysat.solvers import Solver
import argparse,json,gzip
def positions(m):
    while m:
        a=m&-m;m-=a;yield a.bit_length()-1
def cases(q):
    A=15;B=(1<<q)-1|((1<<(4-q))-1)<<4
    seen=set()
    for h,k,l in product(range(11),repeat=3):
        role=tuple(sorted(((A>>i)&1)|(((B>>i)&1)<<1)|((i==h)<<2)|((i==k)<<3)|((i==l)<<4) for i in range(11)))
        if role in seen:continue
        seen.add(role)
        anchors=(0,A,B);centers=[1<<h,A^(1<<k),B^(1<<l)]
        pool=set(anchors)
        for y in centers:pool.update(y^(1<<i) for i in range(11))
        pool.update(x for x in range(2048) if sum((x^a).bit_count()==2 for a in anchors)>=2)
        yield anchors,sorted(pool)
def local(anchors,pool,cap=0):
    traces=[]; learned_static=[]
    n=len(pool);full=(1<<n)-1;idx={v:i for i,v in enumerate(pool)}
    fixed=sum(1<<idx[a] for a in anchors)
    ref=sum(1<<(i) for i in range(n))
    stars={}
    for i,x in enumerate(pool):
        for j in range(11):
            y=x^(1<<j);stars[y]=stars.get(y,0)|1<<i
    allstars=sorted(set(stars.values()),key=int.bit_count,reverse=True)
    maxs=[]
    for s in allstars:
        if all(s&~z for z in maxs):maxs.append(s)
    by=[[s for s in maxs if s>>i&1] for i in range(n)]
    byall=[[s for s in allstars if s>>i&1] for i in range(n)]
    ordering=sorted(range(n),key=lambda i:(not(fixed>>i&1),len(by[i])))
    def cover(m,depth):
        if not m or not depth:return 0 if not m else None
        root=next(i for i in ordering if m>>i&1)
        rems=sorted(by[root],key=lambda z:((m&z).bit_count(),z.bit_count()),reverse=True)
        for s in rems:
            v=cover(m&~s,depth-1)
            if v is not None:return v|s
        return None
    rs=sorted((sum(1<<i for i in a) for a in combinations(range(n),4)),key=lambda m:(m&fixed).bit_count(),reverse=True)
    def witness(m):
        wbest=None
        for R in rs:
            if R&~m:continue
            w=R
            for z in set(z for i in positions(R) for z in byall[i] if (z&R).bit_count()>=2):
                reserve=z&m&~R
                if not reserve:break
                if not reserve&w:
                    if reserve&fixed:reserve &= fixed
                    w|=reserve&-reserve
            else:
                if wbest is None or (w&~fixed).bit_count()<(wbest&~fixed).bit_count():wbest=w
                if (wbest&~fixed).bit_count()<=2:break
        return wbest
    def clause(mask,sign):return [sign*(i+1) for i in positions(mask)]
    boot=[[i+1] for i in positions(fixed)]
    solver=Solver('cadical195',bootstrap_with=boot)
    if cap:
        from pysat.card import CardEnc,EncType
        for row in CardEnc.atmost(lits=list(range(1,n+1)),bound=cap,encoding=EncType.seqcounter).clauses:
            solver.add_clause(row)
    # Every geometric independent 4-set is safely deletable.
    delta=[sum(1<<j for j,y in enumerate(pool) if j!=i and (x^y).bit_count()==2) for i,x in enumerate(pool)]
    for R in rs:
        if all(not(delta[i]&R) for i in positions(R)):learned_static.append(clause(R,-1));solver.add_clause(learned_static[-1])
    # Generate the remaining star cover and safe deletion constraints on demand.
    pos=neg=0
    while solver.solve():
        m=sum(1<<(i-1) for i in solver.get_model() if 1<=i<=n)
        cov=cover(m,4)
        if cov is not None:
            # Any cover of <4 stars can be extended. The P candidate itself is already blocked.
            traces.append([1,cov]);solver.add_clause(clause(full^cov,1));pos+=1;continue
        w=witness(m)
        if w is None:raise AssertionError([pool[i] for i in positions(m)])
        traces.append([-1,w]);solver.add_clause(clause(w,-1));neg+=1
    solver.delete()
    clauses=boot+learned_static+[clause(full^v,1) if kind==1 else clause(v,-1) for kind,v in traces]
    with Solver('glucose4',bootstrap_with=clauses,with_proof=True) as checker:
        assert not checker.solve()
        proof=checker.get_proof()
    out=[]
    for row in proof:
        if row.startswith('d '):continue
        lits=list(map(int,row.split()));assert lits[-1]==0
        out.append([sum(1<<(x-1) for x in lits[:-1] if x>0),sum(1<<(-x-1) for x in lits[:-1] if x<0)])
    return traces,out
if __name__=='__main__':
    ap=argparse.ArgumentParser()
    ap.add_argument('q',type=int);ap.add_argument('output',type=Path)
    args=ap.parse_args()
    with gzip.open(args.output,'wt') as f:
        for j,(anchors,pool) in enumerate(cases(args.q)):
            traces,proof=local(anchors,pool)
            f.write(json.dumps(dict(q=args.q,index=j,anchors=anchors,pool=pool,traces=traces,rup=proof),separators=(',',':'))+'\n')
            print(args.q,j,len(traces),len(proof),flush=True)
