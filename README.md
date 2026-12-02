# Local identifying codes in odd binary cubes

Reproduction package for Yuta Kawakami's study of odd cube dimensions. The underlying graph is the full binary cube. A selected set must cover every closed neighbourhood and distinguish the endpoints of every edge. Isometry permits coordinate permutations and XOR translations, including exchanges of the parity sides.

## Replay

Use Python 3.10 or newer (standard library, assertions enabled) and a C++17 compiler named `c++` supporting 128-bit integers. Work in a checkout of this repository. Generated binaries and intermediate data go to a temporary directory.

```sh
shasum -a 256 -c SHA256SUMS
python3 -B -u run.py
```

A successful full replay ends with `PASS all`. Individual stages are available via `--part general`, `q7`, `q7-independent`, `q9`, or `q11`. Optional neighbourhood searches are documented under `q11/`; the top-level command reproduces the interval and the restricted two-half census. The source notes include additional results and optional computations. The separately archived puncturing investigation concerns a different question.

| Result | Proof and finite checks | What is assumed |
| --- | --- | --- |
| Even-rounded bound in all odd dimensions and the gain on 1 mod 6 | `general/previous-discharge.tex`, `general/even-rounding.md`, `general/check.py` | The all-dimensional statements use the mathematical proofs. The scripts check arithmetic instances. Wu–Chen's published covering theorem supplies the congruence-class input. |
| Seven-cube census | `q7/proof.md`, `q7/total-classes.log`, `q7-independent/` | The exact minimum 24 was already proved by the Exact Hypercube Codes Project. The direct and independent enumerations cover all six isometry types. The prior witness maps to representative 4 in enumeration order. |
| Nine-cube census | `q9/README.md`, `q9/replay.cpp`, `q9/replay.log` | The ten-class length-eight covering theorem of Östergård and Weakley is an external input. Four parity representatives give ten distinct punctures. All candidate gluings and full isometries are checked. |
| Eleven-cube interval | `q11/lower/proof.md`, `q11/lower/lemmas.md`, `q11/upper/verify240.py` | The lower certificate excludes 211 using the published covering bound K(10,1) ≥ 107. The upper witness is checked on every vertex and edge. The 34 classes in `q11/keri-family/` concern only two halves isometric to the specified cover. |

## Provenance

The author's previous Q8 archive already contains a script with the Q9 counts 44 and 261,645,120 and a stabilizer check. Its tagged tree does not include the two Q9 JSON inputs requested by that script. The present package includes both, independently enumerates the candidates, and compares each accepted orbit with the stored representatives. [Previous tagged verifier](https://github.com/kami9811/q8-local-identifying-codes-reproduction/blob/v1.0.0/q8/prior/verify_nine_orbits.py).

The Q7 proof history and the explicit isometry are documented in [the chronology](prior/chronology.md). The underlying Lean sources stay in the prior project's repository. The two K_10_1.txt inputs reproduce G. Kéri's published length-ten cover. Third-party material retains its original attribution and terms. [Cover source](https://old.sztaki.hu/~keri/codes-hu/lemez/Binary/K_10_1.txt).

## Lean proof of one-sided covers of odd cubes

For either parity in an odd-dimensional binary cube with $n\ge3$, let $E$ consist of vertices of that parity whose open neighbourhoods cover the opposite half. `OddCube.parity_cover_bound` proves $(n-1)|E|\ge 2^{n-1}$, and `OddCube.parity_cover_rounded` gives the integer ceiling. The proof derives the bound by counting one- and two-step walks. The full local-identification bound also uses the treatment of isolates. [Counting argument](general/even-rounding.md).

The [Lean source](lean/ParityCover.lean) includes the statements and their axiom reports. With Elan installed, run these commands from the repository root. The project pins Lean 4.32.2 and the mathlib revision. The cache command downloads the compiled dependencies for the imports in this file.

```sh
cd lean
sed -n 's/^import //p' ParityCover.lean | xargs lake exe cache get
lake build
lake env lean ParityCover.lean
lake env leanchecker --verbose ParityCover
```
