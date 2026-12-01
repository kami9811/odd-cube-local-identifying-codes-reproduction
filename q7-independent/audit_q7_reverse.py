"""Independently check the reversible repairs, using actual 7-bit cube words."""
from collections import Counter
from itertools import combinations
from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parent
ALL = range(128)
EVEN = sum(1 << x for x in ALL if x.bit_count() % 2 == 0)
ODD = ((1 << 128) - 1) ^ EVEN
N = [sum(1 << (x ^ (1 << i)) for i in range(7)) for x in ALL]


def entries(a):
    while a:
        b = a & -a
        yield b.bit_length() - 1
        a ^= b


def image(a):
    ret = 0
    for y in entries(a):
        ret |= N[y]
    return ret


def partials(code, target):
    vertices = list(entries(code))
    if len(vertices) != 12 or image(code) != target:
        raise ValueError("invalid number or coverage in half")
    result = []
    for k in range(4):
        layer = []
        for cut in combinations(vertices, k):
            removed = sum(1 << v for v in cut)
            kept = code ^ removed
            holes = target ^ image(kept)
            if k == 1 and holes.bit_count() != 4:
                raise ValueError("selected center does not have four private neighbors")
            if holes.bit_count() < 4 * k:
                raise ValueError("cut has too few holes")
            layer.append((kept, holes))
        result.append(layer)
    return result


def valid(C):
    sig = [(N[x] | (1 << x)) & C for x in ALL]
    return all(sig) and all(sig[x] != sig[x ^ (1 << i)] for x in ALL
                            for i in range(7) if not x & (1 << i))


def main():
    path = Path(sys.argv[1]) if len(sys.argv)>1 else ROOT / "q6-all-masks.txt"
    covers = [int(l) for l in path.read_text().splitlines()]
    if len(covers) != len(set(covers)) or len(covers) != 2240:
        raise ValueError("incorrect collection")
    even_center = [x | ((x.bit_count() % 2) << 6) for x in range(64)]
    F = sum(1 << even_center[x] for x in entries(covers[0]))
    Ecuts = partials(F, ODD)
    raw = Counter(); retained = Counter(); passed = Counter()
    for h in covers:
        second = sum(1 << (even_center[x] ^ 64) for x in entries(h))
        Ocuts = partials(second, EVEN)
        for a in range(4):
            for b in range(4 - a):
                if a + b == 0:
                    continue
                raw[a, b] += len(Ecuts[a]) * len(Ocuts[b])
                for ee, hodd in Ecuts[a]:
                    for oo, heven in Ocuts[b]:
                        C = ee | oo | hodd | heven
                        if C.bit_count() != 24:
                            continue
                        retained[a,b] += 1
                        if valid(C):
                            passed[a,b] += 1
    print("partial-cover pairs", sum(raw.values()), "size 24", sum(retained.values()),
          "locally identifying", sum(passed.values()))
    print("raw by number cut per side", dict(sorted(raw.items())))
    print("size 24 by number cut per side", dict(sorted(retained.items())))


if __name__ == "__main__":
    main()
