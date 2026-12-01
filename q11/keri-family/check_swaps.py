"""Check all 34 representatives for exchanges with at most four additions."""
import argparse
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
import os
import subprocess
import tempfile

ROOT=Path(__file__).resolve().parent

def main():
    ap=argparse.ArgumentParser()
    ap.add_argument('--jobs',type=int,default=2)
    ap.add_argument('--max-add',type=int,choices=(1,2,3,4),default=4)
    ap.add_argument('--save',action='store_true')
    args=ap.parse_args()
    seeds=sorted((ROOT/'seeds').glob('*.txt'))
    if len(seeds)!=34:raise ValueError('expected 34 representatives')
    totals={}
    with tempfile.TemporaryDirectory() as tmp:
        exe=Path(tmp)/'exchange'
        subprocess.run([os.getenv('CXX','c++'),'-std=c++17','-O3',ROOT/'swaps.cpp','-o',exe],check=True)
        def one(job):
            cap,path=job
            r=subprocess.run([exe,path,str(cap)],capture_output=True,text=True,check=True)
            if 'solution 0' not in r.stdout or 'FOUND' in r.stdout:
                raise ValueError(path.name+'\n'+r.stdout)
            lines=[l for l in r.stdout.splitlines() if not l.startswith('elapsed')]
            s='\n'.join(lines)+'\n'
            f=ROOT/'semilocal'/f'{path.stem}-add{cap}.log'
            if args.save:f.write_text(s)
            elif f.read_text()!=s:raise ValueError(f'{f.name} mismatch')
            return cap,path.name
        with ThreadPoolExecutor(max_workers=args.jobs) as pool:
            for cap,path in pool.map(one,[(k,f) for k in range(1,args.max_add+1) for f in seeds]):
                totals[cap]=totals.get(cap,0)+1
                if totals[cap]==34:print('maximum additions',cap,'all 34 ruled out',flush=True)

if __name__=='__main__':main()
