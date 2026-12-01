"""Search six-for-five exchanges modulo eight known automorphisms of each seed."""
import argparse
from concurrent.futures import ThreadPoolExecutor,as_completed
from pathlib import Path
import os
import subprocess
import tempfile

ROOT=Path(__file__).resolve().parent

def main():
    ap=argparse.ArgumentParser();ap.add_argument('--jobs',type=int,default=3);ap.add_argument('--save',action='store_true')
    args=ap.parse_args();seeds=sorted((ROOT/'seeds').glob('*.txt'))
    with tempfile.TemporaryDirectory() as tmp:
        exe=Path(tmp)/'exchange5'
        subprocess.run([os.getenv('CXX','c++'),'-std=c++17','-O3',ROOT/'swaps_sym.cpp','-o',exe],check=True)
        def one(path):
            ans=subprocess.run([exe,path,'5'],capture_output=True,text=True,check=True).stdout
            f=ROOT/'semilocal'/f'{path.stem}-add5.log'
            s='\n'.join(l for l in ans.splitlines() if not l.startswith('elapsed'))+'\n'
            if args.save:f.write_text(s)
            elif f.read_text()!=s:raise ValueError(f'{f.name} mismatch')
            if 'solution 0' not in s:
                print('example',path.name,'\n',s,flush=True)
                raise ValueError('improving exchange')
            return path.stem
        done=0
        with ThreadPoolExecutor(max_workers=args.jobs) as pool:
            jobs=[pool.submit(one,f) for f in seeds]
            for j in as_completed(jobs):
                print('verified',j.result(),flush=True);done+=1
        print('all six-for-five exclusions',done)

if __name__=='__main__':main()
