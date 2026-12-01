"""Portable replay for the lower bound 212 in Q11. Python 3.8+ and C++17."""
import itertools,pathlib,re,subprocess,sys,tempfile
HERE=pathlib.Path(__file__).resolve().parent

def small_graphs(n):
    edges=list(itertools.combinations(range(n),2));found=0
    for g in range(1<<len(edges)):
        adj=[0]*n
        for i,(a,b) in enumerate(edges):
            if g>>i&1:adj[a]|=1<<b;adj[b]|=1<<a
        full=(1<<n)-1;cliques=[True]*(1<<n);indeps=[True]*(1<<n);alpha=0
        for s in range(1,1<<n):
            v=(s&-s).bit_length()-1;t=s^(1<<v)
            cliques[s]=cliques[t] and not (t&~adj[v])
            indeps[s]=indeps[t] and not (t&adj[v])
            if indeps[s]:alpha=max(alpha,bin(s).count('1'))
        if alpha>n-3:continue
        dp=[n+1]*(1<<n);dp[0]=0
        for s in range(1,1<<n):
            z=s
            while z:
                if cliques[z]:dp[s]=min(dp[s],1+dp[s^z])
                z=(z-1)&s
        if dp[full]<n-2:continue
        # All candidates are C5 on five vertices, with n−5 isolated vertices.
        deg=sorted(bin(s).count('1') for s in adj)
        assert deg==[0]*(n-5)+[2]*5
        found+=1
    assert found=={5:12,6:72}[n]
    print('graphs of order',n,'at the size-constrained gap are all pentagons with',n-5,'isolated vertices;',found,'labeled graphs',flush=True)

def main():
    print('Checking Q11 local identifying codes, ruling out size 211.',flush=True)
    for n in [5,6]:small_graphs(n)
    for name in ['verify-matrices.py','single-gap.py','verify-split.py','check-anchors.py']:
        print('Running',name,flush=True)
        subprocess.run([sys.executable,str(HERE/name)],check=True)
    with tempfile.TemporaryDirectory() as tmp:
        exe=pathlib.Path(tmp)/'pair'
        for name,pattern in [
          ('beta2-all.cpp',r'diameter four alpha at most two sets screened (\d+) exceptions 0\b'),
          ('beta2-gap1-out.cpp',r'diameter four alpha at most two sets screened 25414 exceptions 32\b'),
          ('beta3pair-gap2.cpp',r'pair tetra orbits 80 failed 0 nodes 80\b')]:
            subprocess.run(['c++','-std=c++17','-O3',str(HERE/name),'-o',str(exe)],check=True)
            out=subprocess.check_output([str(exe)],text=True)
            match=re.search(pattern,out);assert match,(name,out)
            if name=='beta2-gap1-out.cpp':
                signatures=[s for s in out.splitlines() if s.startswith('side ')]
                assert signatures==['side 5 35 0 35']
                print(*signatures,flush=True)
            print(name,match.group(),flush=True)
    print('All required local checks passed. With the published covering and chromatic-gap inputs, M^L(11) >= 212.',flush=True)
if __name__=='__main__':main()
