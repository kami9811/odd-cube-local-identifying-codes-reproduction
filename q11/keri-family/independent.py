"""Independently expand every logged placement and classify the resulting word sets."""
from collections import Counter
from itertools import permutations
from pathlib import Path

ROOT = Path(__file__).resolve().parent
E = frozenset(d | ((d.bit_count() % 2) << 10) for d in (int(''.join(line.split()), 2) for line in (ROOT/'K_10_1.txt').read_text().splitlines() if line.strip()))
axes = tuple(range(11))

def perm(p, x):
    return sum(1 << a for i, a in enumerate(p) if x >> i & 1)

def affine(p, shift, code):
    return frozenset(perm(p, x) ^ shift for x in code)

def klein(a, i):
    return i if i < 7 else 7 + ((i - 7) ^ a)

known = set()
for log in sorted(ROOT.glob('keridouble*.log')):
    for line in log.read_text().splitlines():
        if not line.startswith('pass '):
            continue
        fields = line.split()
        shift = int(fields[1]); p = list(map(int, fields[3:14]))
        for a in range(4):
            left = [klein(a, i) for i in axes]
            for b in range(4):
                q = tuple(klein(a, p[klein(b, i)]) for i in axes)
                known.add((q, perm(left, shift)))

F = {}
for p, shift in known:
    subset = affine(p, shift, E)
    F.setdefault(subset, (p, shift))
assert len(known) == 392 and len(F) == 49

# For each axis, count the open degrees in E at its translated copy of E.
# Any automorphism of E must permute axes with equal histograms.
balls = [frozenset([v] + [v ^ (1<<a) for a in axes]) for v in range(2048)]
multiplicity = [len(E & (b-{x})) for x,b in enumerate(balls)]
axis_type = [tuple(sorted(Counter(multiplicity[x ^ (1<<i)] for x in E).items())) for i in axes]
ambiguous = [i for i in axes if axis_type.count(axis_type[i]) > 1]
assert ambiguous == [7,8,9,10]
stabs = []
for permuted in permutations(ambiguous):
    p = tuple(list(range(7)) + list(permuted)); initial = perm(p, min(E))
    for y in E:
        shift = initial ^ y
        if affine(p, shift, E) == E:
            stabs.append((p,shift))

unseen = set(F); counts = Counter()
while unseen:
    B = next(iter(unseen)); code= E|B
    trace = [code & b for b in balls]
    assert all(trace) and all(trace[x] != trace[x^(1<<i)] for x in range(2048) for i in axes)
    same = {affine(p,t,B) for p,t in stabs}
    assert same == {B}
    searched = set(same)
    for D in same:
        p,t = F[D]; inverse = tuple(p.index(i) for i in axes)
        reversed_pair = affine(inverse, perm(inverse, t), E)
        searched.update(affine(q,u,reversed_pair) for q,u in stabs)
    assert searched <= unseen
    unseen -= searched
    counts[len(searched)] += 1
assert counts == {1:19,2:15}
print('expanded maps',len(known),'marked odd halves',len(F),'stabilizer',len(stabs),'full normalized orbit multiplicities',dict(sorted(counts.items())))
print('all',sum(counts.values()),'full representatives passed direct trace tests')
