"""Run every required certificate for the odd-cube lower bound, Q7 census, Q9 census and Q11 interval."""
import argparse
from pathlib import Path
import subprocess
import sys
import tempfile

HERE=Path(__file__).resolve().parent
def call(args,**kwargs):
    subprocess.run([str(x) for x in args],check=True,**kwargs)
def main():
    ap=argparse.ArgumentParser()
    ap.add_argument('--part',choices=['all','q7','q7-independent','q11','q9','general'],default='all')
    opt=ap.parse_args()
    if not __debug__ or sys.version_info < (3,10):
        raise RuntimeError('Run Python 3.10 or later with assertions enabled.')
    def active(tag):return opt.part in ('all',tag)
    with tempfile.TemporaryDirectory() as tmp:
        tmp=Path(tmp)
        def binary(src):
            exe=tmp/src.stem
            call(['c++','-O3','-std=c++17',src,'-o',exe])
            return exe
        if active('general'):
            call([sys.executable,HERE/'general'/'check.py'])
        if active('q7'):
            q=HERE/'q7'
            call([sys.executable,'-u',q/'verify.py','--bounds',tmp/'bounds.txt'])
            assert (tmp/'bounds.txt').read_bytes()==(q/'connected-bounds.txt').read_bytes()
            call([binary(q/'connected_isolates.cpp'),tmp/'bounds.txt'])
            call([binary(q/'q6_covers.cpp'),tmp/'q6.txt'])
            call([binary(q/'reverse_repairs.cpp'),tmp/'q6.txt'])
            with (tmp/'classes.log').open('w') as log:
                call([binary(q/'total_classes.cpp'),'--masks',tmp/'q6.txt'],stdout=log)
            print((tmp/'classes.log').read_text(),end='',flush=True)
            assert (tmp/'classes.log').read_bytes()==(q/'total-classes.log').read_bytes()
            call([sys.executable,q/'prior_witness.py'])
        if active('q7-independent'):
            call([sys.executable,HERE/'q7-independent'/'verify.py'])
        if active('q11'):
            q=HERE/'q11'
            call([sys.executable,q/'lower'/'run.py'])
            call([sys.executable,q/'upper'/'verify240.py'])
            call([sys.executable,q/'keri-family'/'verify.py'])
        if active('q9'):
            call([sys.executable,'-u',HERE/'q9'/'run.py'])
    print('PASS',opt.part,flush=True)
if __name__=='__main__':main()
