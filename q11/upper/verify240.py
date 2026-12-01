"""Independently reconstruct and check the 240-word Q11 local identifying code.

Standard Python 3.8+. Read Keri's 120 input words in their printed bit order.
The rightmost bit is the least significant bit. Append even parity as bit 10.
"""
import hashlib
from collections import Counter
from pathlib import Path

here=Path(__file__).resolve().parent
source=here/'K_10_1.txt'
lines=source.read_text().splitlines()
D={int(''.join(row.split()),2) for row in lines if row.strip()}
assert len(D)==120 and all(0<=v<1024 for v in D)
assert all(any(bin(x^d).count('1')<=1 for d in D) for x in range(1024))
E={d|((bin(d).count('1')%2)<<10) for d in D}
translation=103
O={x^translation for x in E}
C=E|O
assert len(C)==240 and not E&O
source_words=here/'align240-1771.txt'
if source_words.exists():
    assert C==set(map(int,source_words.read_text().split()))
open_traces=[{x^(1<<i) for i in range(11)}&C for x in range(2048)]
closed_traces=[open_traces[x]|({x}&C) for x in range(2048)]
assert all(open_traces)
separated=0
isolated_edges=0
for x in range(2048):
    for i in range(11):
        y=x^(1<<i)
        if y<x: continue
        assert closed_traces[x]!=closed_traces[y]
        separated+=1
        if x in C and y in C and len(open_traces[x])==len(open_traces[y])==1:
            isolated_edges+=1
assert separated==11264 and isolated_edges==0
print('seed SHA-256', hashlib.sha256(source.read_bytes()).hexdigest())
print('K(10,1) input size',len(D),'covered vertices',1024)
print('Q11 code size',len(C),'covered vertices',sum(bool(s) for s in closed_traces),'separated edges',separated)
print('induced degrees',dict(sorted(Counter(len(open_traces[x]) for x in C).items())),'isolated induced edges',isolated_edges)
