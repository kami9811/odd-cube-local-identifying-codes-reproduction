"""Run all package checks with standard Python 3.10+ and a GCC/Clang C++17 compiler."""
import os
from pathlib import Path
import subprocess
import sys
import tempfile

ROOT=Path(__file__).resolve().parent

def run(args):
    call=subprocess.run(list(map(str,args)),check=True,stdout=subprocess.PIPE,text=True)
    return call.stdout

def main():
    lines=[]
    with tempfile.TemporaryDirectory(prefix="q7-independent-") as tmp:
        out=Path(tmp)
        comp=os.environ.get("CXX","c++")
        for basename in ["q6_exhaust","q7_total","audit_q7_connected"]:
            run([comp,"-O3","-std=c++17",ROOT/(basename+".cpp"),"-o",out/basename])
        lines.append(run([sys.executable,ROOT/"verify_shapes.py"]))
        lines.append(run([sys.executable,ROOT/"check_q7_fractional.py"]))
        lines.append(run([out/"q6_exhaust",out/"covers.txt"]))
        connect=run([out/"audit_q7_connected",ROOT/"q7-certlp.in"])
        found=connect.splitlines()
        if len(found)!=141 or found[-1]!="candidates from all fixed-order searches 27023497":
            raise ValueError("unexpected connected-family census")
        lines.append(found[-1]+"\n")
        lines.append(run([sys.executable,ROOT/"audit_q7_reverse.py",out/"covers.txt"]))
        lines.append(run([out/"q7_total",out/"covers.txt"]))
    result="".join(lines)
    print(result,end="")
    if result!=(ROOT/"expected.log").read_text():
        raise ValueError("results disagree with the saved transcript")

if __name__=="__main__":main()
