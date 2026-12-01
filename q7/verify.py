"""Verify M^L(7)=24 by a direct witness and a parity-half lower bound. Python 3.10+."""
from argparse import ArgumentParser
from pathlib import Path
from functools import lru_cache
from itertools import combinations, permutations

N = 7
V = 1 << N
UNITS = tuple(1 << i for i in range(N))
PAIRS = tuple(a ^ b for a, b in combinations(UNITS, 2))
EVEN = {x for x in range(V) if x.bit_count() % 2 == 0}
ODD = set(range(V)) - EVEN
WITNESS = {8,15,16,23,24,31,32,39,40,47,48,55,65,66,67,68,69,70,121,122,123,124,125,126}


def canonical(shape):
    """Arbitrary choice of origin among the points, row reordering, coordinate permutations."""
    best = None
    for order in permutations(shape):
        columns = sorted(
            sum((((z ^ order[0]) >> i) & 1) << j for j, z in enumerate(order[1:]))
            for i in range(N)
        )
        if best is None or columns < best:
            best = columns
    return (0,) + tuple(sum(((v >> j) & 1) << i for i, v in enumerate(best)) for j in range(len(shape)-1))


def connected_shapes():
    classes = {(0,)}
    counts = []
    for size in range(2, 6):
        classes = {
            canonical(shape + (new,))
            for shape in classes
            for new in {x ^ d for x in shape for d in PAIRS} - set(shape)
        }
        counts.append(len(classes))
    assert counts == [1, 2, 8, 28]
    print('Connected shape counts (sizes 2..5):', counts)
    return sorted(classes)


def minimum_cover(targets, candidates, droppable, skips):
    """Minimum number of candidate open stars covering all but allowed skipped targets."""
    index = {v: i for i, v in enumerate(sorted(targets))}
    all_targets = (1 << len(index)) - 1
    moves = [sum(1 << index[t] for t in targets if (t ^ z) in UNITS) for z in sorted(candidates)]
    options = [tuple(m for m in moves if m & (1 << i)) for i in range(len(index))]
    allowed = sum(1 << i for t, i in index.items() if t in droppable)
    order = sorted(range(len(index)), key=lambda i: ((allowed >> i) & 1, len(options[i])))

    @lru_cache(maxsize=350000)
    def feasible(unmet, budget, left):
        if not (unmet & ~allowed) and unmet.bit_count() <= left:
            return True
        if not budget or unmet.bit_count() > N * budget + left:
            return False
        i = next(i for i in order if unmet & (1 << i))
        branches = sorted({unmet & m for m in options[i]}, key=int.bit_count, reverse=True)
        if any(feasible(unmet ^ hit, budget - 1, left) for hit in branches):
            return True
        return bool(left and (allowed & (1 << i)) and feasible(unmet ^ (1 << i), budget, left-1))

    for k in range(max(0, (len(index)-skips+N-1)//N), len(candidates)+1):
        if feasible(all_targets, k, skips):
            return k
    raise ValueError('uncoverable targets')


def main():
    parser = ArgumentParser()
    parser.add_argument("--bounds", type=Path, help="write the connected-isolate pruning bounds")
    args = parser.parse_args()
    bound_rows = []
    sig = [{v for v in WITNESS if (v ^ x).bit_count() <= 1} for x in range(V)]
    assert len(WITNESS) == 24 and all(sig)
    assert sum(sig[x] != sig[x ^ b] for x in range(V) for b in UNITS if x < (x ^ b)) == 448
    print('Q7 upper witness: 24 words, 128 vertices, 448 separated edges')
    # Open covering from either parity of Q7 is the same as a closed covering in Q6.
    k6 = minimum_cover(ODD, EVEN, set(), 0)
    assert k6 == 12
    print('Smallest covering of one whole parity:', k6)
    lbs = []
    for num, shape in enumerate(connected_shapes(), 1):
        p = set(shape)
        deg = {y: sum((y ^ e) in p for e in UNITS) for y in ODD}
        untouched = {y for y in ODD if deg[y] == 0}
        needs_even = {y for y in ODD if deg[y] <= 1}
        even = [5 + minimum_cover(needs_even, EVEN-p, untouched, q) for q in range(9)]
        odd = [minimum_cover(EVEN-p, untouched, EVEN-p, t) for t in range(5)]
        bound = min(even[q]+odd[t] for q in range(5) for t in range(5-q))
        print(num, shape, even, odd, 'bound', bound)
        assert bound >= 24
        lbs.append(bound)
        bound_rows.append([num-1, *shape, *even])
    if args.bounds:
        args.bounds.write_text(''.join(' '.join(map(str, row)) + '\n' for row in bound_rows))
    print('Minimum across the 28 shape bounds:', min(lbs))
    print('All lower-bound cases and 24-word witness verified.')


if __name__ == '__main__':
    main()
