"""Verify the Q11 integer transfer certificates. Needs Python 3 and a C++17 compiler."""
import argparse
import itertools
import json
import pathlib
import subprocess
import tempfile

TYPES = 12
HERE = pathlib.Path(__file__).resolve().parent
CERTIFICATES = ('medium.json', 'probe0.json')


def verify(data, cert):
    n, scale = cert['n'], cert['denominator']
    pairs = list(itertools.combinations(range(TYPES), 2))
    assert len(data) % (TYPES + 1) == 0 and pairs == list(map(tuple, cert['type_pairs']))
    matrix = [[0] * TYPES for _ in range(TYPES)]
    for (i, j), weight in zip(pairs, cert['weights']):
        matrix[i][j] = weight
        matrix[j][i] = -weight
    c0, c1, c2, cx = cert['feature_weights']
    lowest = [None] * TYPES
    for offset in range(0, len(data), TYPES + 1):
        root = data[offset]
        hist = data[offset + 1: offset + 1 + TYPES]
        assert sum(hist) == n
        b = hist[8]
        charge = scale * ((n - 1) * (root >= 8) - 1)
        charge -= sum(w * h for w, h in zip(matrix[root], hist))
        charge -= c0 * (root == 8) + c1 * (b == 1) + c2 * (b == 2) + cx * max(0, b - 2)
        if charge < 0:
            raise ValueError((root, hist, charge))
        if lowest[root] is None or charge < lowest[root]:
            lowest[root] = charge
    assert lowest == cert['min_slack']
    print('scale', scale, 'feature coefficients', cert['feature_weights'], 'minimum slack', lowest)


def main():
    parser = argparse.ArgumentParser();parser.add_argument('--profiles',type=pathlib.Path)
    args=parser.parse_args()
    if args.profiles:
        data = args.profiles.read_bytes()
    else:
        with tempfile.TemporaryDirectory() as tmp:
            exe = pathlib.Path(tmp) / 'profiles'
            path = pathlib.Path(tmp) / 'profiles.bin'
            subprocess.run(['c++','-std=c++17','-O2',str(HERE/'profiles.cpp'),'-o',str(exe)],check=True)
            subprocess.run([str(exe),'11',str(path)],check=True)
            data = path.read_bytes()
    assert len(data) == 435091 * 13
    for name in CERTIFICATES:
        verify(data, json.loads((HERE/name).read_text()))


if __name__ == '__main__':
    main()
