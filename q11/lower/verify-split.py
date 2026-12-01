"""Independent rational replay of all oriented (2,1) deficit cases with large-side beta four, plus beta-two pentagons."""
from pathlib import Path
from fractions import Fraction as F
import json
H=Path(__file__).resolve().parent
def charges():
    rows={}
    for tag in ['split-','by4-','asyms','asym']:
        for fn in sorted(H.glob(tag+'*.json')):
            j=json.loads(fn.read_text())
            if 'coeff' not in j:continue
            c=[F(z,j['scale']) for z in j['coeff']]
            w=[c[1],c[2],c[3],c[5],c[4],c[7],c[6]]
            for swap,v in [(False,w),(True,[-w[0],w[2],w[1],w[4],w[3],w[6],w[5]])]:
                if tuple(v) not in rows:rows[tuple(v)]=fn.name+('r' if swap else '')
    for name in ['medium.json','probe0.json','singleton.json']:
        j=json.loads((H/name).read_text())
        a,b,_,c=[F(z,j['denominator']) for z in j['feature_weights']]
        rows[(F(0),a,a,b,b,c,c)]=name
    return {v:k for k,v in rows.items()}
def case_rows(p,q,be,bo,source):
    delta=1+2*(be-bo)
    rows={}
    for name,(a,b,c,*vs) in source.items():
        rows[name]=[a*delta+b*p+c*q,*vs,F(-1)]
    # Row [b,a_1,...,a_4,c] enforces b+a*x+c*S <= 0.
    for name,v in {'m_p':[max(0,p*(11-p)),-1,0,0,0],
                   'm_q':[max(0,q*(11-q)),0,-1,0,0],
                   'x_p':[0,0,0,-1,0],
                   'x_q':[0,0,0,0,-1],
                   'partial_p':[10240-100*(105-be)-9*p,-1,0,-1,0],
                   'partial_q':[10240-100*(106-bo)-9*q,0,-1,0,-1]}.items():
        rows[name]=list(map(F,v))+[F(0)]
    if bo==2 or (bo==3 and q==6):
        n=35 if bo==2 else 46
        rows['m_q']=[F(n),0,-1,0,0,0]
        rows['neg_m_q']=[F(-n),0,1,0,0,0]
        rows['neg_x_q']=[F(0),0,0,0,1,0]
    return rows
def cases():
    return [(p,q,be,bo) for be in [3,4] for bo in [2,3,4,5]
            for p in range(10,19) for q in range(5,24-p)
            if (be==4 or bo==2) and (q==5 if bo==2 else q>=bo+3)]

if __name__=="__main__":
    jj=json.loads((H/'split-lp-cert.json').read_text())
    source=charges();source={k:source[k] for k in jj['charges']}
    assert [tuple(v[0]) for v in jj['certificates']]==cases()
    minmargin=None
    for c,d in jj['certificates']:
        rows=case_rows(*c,source)
        weights={k:F(r) for k,r in d.items()}
        assert all(t>0 for t in weights.values())
        aggregate=[sum(t*rows[k][i] for k,t in weights.items()) for i in range(6)]
        assert aggregate[1:]==[0,0,0,0,-1] and aggregate[0]>62
        margin=aggregate[0]-62
        if minmargin is None or margin<minmargin:minmargin=margin
    print("split cases",len(cases()),"certified using",list(source),"minimum margin",minmargin)
