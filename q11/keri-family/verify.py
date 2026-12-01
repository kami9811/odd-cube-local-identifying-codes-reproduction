"""Rebuild the Keri family census and compare its full transcript and representatives."""
from concurrent.futures import ThreadPoolExecutor
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

ROOT=Path(__file__).resolve().parent
def main():
    if sys.version_info<(3,10):raise SystemExit('Python 3.10 or newer required')
    with tempfile.TemporaryDirectory() as tmp:
        tmp=Path(tmp)
        for f in ['K_10_1.txt','keri_census.py']:shutil.copyfile(ROOT/f,tmp/f)
        exe=tmp/'keri_double'
        subprocess.run([os.getenv('CXX','c++'),'-O3','-std=c++17',ROOT/'keri_double.cpp','-o',exe],check=True)
        def work(it):
            i,(lo,hi)=it
            r=subprocess.run([exe,tmp/'K_10_1.txt',str(lo),str(hi)],capture_output=True,text=True,check=True)
            name=f'keridouble{i}.log'
            if r.stdout!=(ROOT/name).read_text():raise ValueError(f'{name} mismatch')
            (tmp/name).write_text(r.stdout)
        with ThreadPoolExecutor(max_workers=2) as pool:list(pool.map(work,enumerate([(0,2),(2,4),(4,6),(6,11)])))
        r=subprocess.run([sys.executable,tmp/'keri_census.py'],capture_output=True,text=True,check=True)
        if r.stdout!=(ROOT/'keri_census.log').read_text():raise ValueError('census mismatch')
        a=sorted((ROOT/'seeds').glob('*.txt'));b=sorted((tmp/'seeds').glob('*.txt'))
        if len(a)!=len(b) or any(f.name!=g.name or f.read_bytes()!=g.read_bytes() for f,g in zip(a,b)):
            raise ValueError('representative mismatch')
        print(r.stdout,end='')
if __name__=='__main__':main()
