# Independent replay of a Q11 lower bound

Every locally identifying code of the binary 11-cube has at least **212** codewords, conditional only on the published external numerical inputs cited in lemmas.md. The exact minimum is open. This package checks the finite steps and includes their mathematical reduction. It does not claim priority for the underlying covering-code bound.

## Reproduce

Run the following command in this directory on a system with Python 3.8 or later and a C++17 compiler available as `c++`. Use ordinary Python mode; the checker uses assertions.

```sh
python3 run.py
```

The run needs no network access or Python packages. Temporary executables and local profiles go into a system temporary directory. Compare results to expected.log. On the creation machine the wall time is measured separately in runtime.txt. The signed discharging, rational graph bounds, and geometric UNSAT steps all use exact arithmetic.

## Read and inspect

- proof.md gives the contradiction at size 211, which excludes smaller codes by monotonicity. lemmas.md proves the local histogram inequalities, partial-cover count, unique-neighbor estimate, and private-class reductions and gives primary references.
- profiles.cpp and the eight charge matrices encode the radius-two incidence restrictions and vertex transfers. verify-matrices.py and oriented-matrix.cpp check both orientations with integer arithmetic.
- single-gap.py, turan-small.py, verify-split.py and split-lp-cert.json exclude the scalar cases. All LP multipliers are rational and the replay requires no optimization software.
- beta2-all.cpp, beta2-gap1-out.cpp, and beta3pair-gap2.cpp cover the small anchor-pair configurations. The header anchor_core.hpp contains the exact finite cover test used by the last of these.
- anchors-0.jsonl.gz through anchors-2.jsonl.gz store the three-anchor packets. Every mask refers to the listed, ascending pool of vertices. A positive geometric trace certifies that the listed subset fits under four stars. A negative geometric trace certifies that the listed subset contains a universally removable four-set. check-anchor.cpp reconstructs every pool and original clause and validates every additional reverse-unit-propagation step. check-anchors.py handles compression and compilation. The main proof includes the number of verified clauses and steps.
- generate-anchor.py is optional provenance for the packet generation. It uses Python 3.10+ and `python-sat` with CaDiCaL 1.9.5 and Glucose 4. For example, `python3 generate-anchor.py 0 candidate-0.jsonl.gz` rebuilds the overlap-zero packets. The independently checked certificate, rather than the SAT solver's output status, establishes the result.

The certificate does not require any unpublished numerical lower bound for dimensions 7, 9 or 11, or a result on six-chromatic Folkman numbers. The numerical input K₂(10,1)≥107 remains an external mathematical dependency.
