"""Replay every charge matrix used in both single- and split-deficit obstructions."""
import argparse,json,pathlib,subprocess,tempfile,runpy
H=pathlib.Path(__file__).resolve().parent
NAMES=['by4-1.json','by4-4.json','by4-5.json','split-3.json','split-5.json']
if __name__=='__main__':
    ap=argparse.ArgumentParser();ap.add_argument('--profiles',type=pathlib.Path);args=ap.parse_args()
    with tempfile.TemporaryDirectory() as td:
        path=pathlib.Path(td)
        profiles=args.profiles
        if profiles is None:
            profiles=path/'profiles.bin'
            subprocess.run(['c++','-std=c++17','-O2',str(H/'profiles.cpp'),'-o',str(path/'profiles')],check=True)
            subprocess.run([str(path/'profiles'),'11',str(profiles)],check=True)
        subprocess.run(['c++','-std=c++17','-O2',str(H/'oriented-matrix.cpp'),'-o',str(path/'check')],check=True)
        for name in NAMES:
            j=json.loads((H/name).read_text())
            ints=[j['n'],j['scale'],*(z for row in j['matrix'] for z in row),*j['coeff'],*j['min_slack']]
            q=path/'coeff';q.write_text(' '.join(map(str,ints)))
            print(name,flush=True)
            subprocess.run([str(path/'check'),str(profiles),str(q)],check=True)
        data=profiles.read_bytes()
        v=runpy.run_path(str(H/'check-charges.py'))['verify']
        for name in ['medium.json','probe0.json','singleton.json']:
            print(name,flush=True);v(data,json.loads((H/name).read_text()))
