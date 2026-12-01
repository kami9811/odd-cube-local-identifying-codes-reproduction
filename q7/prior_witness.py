"""Locate the Exact Hypercube Codes Project's earlier 24-word Q7 example among the six full isometry types."""
from itertools import permutations
from collections import Counter
from pathlib import Path
HERE = Path(__file__).resolve().parent
PRIOR = (0,1,2,28,29,30,43,44,51,52,59,60,64,71,72,79,80,87,101,102,103,121,122,123)


def degree_profile(words):
    words = set(words)
    return Counter(sum((w ^ (1 << i)) in words for i in range(7)) for w in words)


def main():
    reps = []
    for line in (HERE / 'total-classes.log').read_text().splitlines():
        if line.startswith('full orbit '):
            orbit_size = int(line.split()[2])
            words = set(map(int, line.split(' words ')[1].split()))
            if degree_profile(words) == degree_profile(PRIOR):
                reps.append((orbit_size, words))
    for p in permutations(range(7)):
        moved = [sum(((x >> i) & 1) << p[i] for i in range(7)) for x in PRIOR]
        for size, rep in reps:
            for t in sorted(rep):
                if all((z ^ t) in rep for z in moved):
                    assert {z ^ t for z in moved} == rep
                    print('Exact Hypercube Codes Project prior witness, orbit size:', size)
                    print('Coordinates (old to new, zero-based):', p, 'then XOR', t)
                    print('Representative:', sorted(rep))
                    return
    raise AssertionError('prior witness must occur in the census')


if __name__ == '__main__':
    main()
