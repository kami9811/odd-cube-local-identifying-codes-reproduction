"""Reconstruct and validate each geometric CNF, then replay its RUP proof in C++."""
import gzip,json,pathlib,subprocess,tempfile
HERE=pathlib.Path(__file__).resolve().parent
def write(stream,x):stream.write((' '.join(map(str,x))+'\n').encode())
def main():
    with tempfile.TemporaryDirectory() as td:
        exe=pathlib.Path(td)/'anchor-check'
        subprocess.run(['c++','-std=c++17','-O3',str(HERE/'check-anchor.cpp'),'-o',str(exe)],check=True)
        with subprocess.Popen([str(exe)],stdin=subprocess.PIPE) as proc:
            for q in range(3):
                with gzip.open(HERE/f'anchors-{q}.jsonl.gz','rt') as file:
                    for line in file:
                        obj=json.loads(line);pool=obj['pool']
                        write(proc.stdin,[obj['q'],obj['index'],len(pool),*pool])
                        for key in ['traces','rup']:
                            write(proc.stdin,[len(obj[key])])
                            for row in obj[key]:write(proc.stdin,row)
            proc.stdin.close()
            if proc.wait():raise RuntimeError('anchor verification failed')
if __name__=='__main__':main()
