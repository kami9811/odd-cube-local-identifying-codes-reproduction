# Independent nine-cube census

Run `python3 -B run.py` in this directory with Python 3.8+ and a C++17 compiler (GCC or Clang). Use `CXX` to choose the compiler. The program compiles in a temporary directory. All inputs are in this directory. No additional packages or network access are needed. Keep Python and C++ assertions enabled.

The computed minimum local identifying code size on the nine-cube is 64. The optimum codes form 44 orbits of the full cube isometry group, with 261,645,120 labelled codes. The computation uses the published ten-class classification of optimal one-coverings of length eight. The local charge verification specializes the existing transfer prices to dimension nine. The remaining search uses the four archived parity halves as input and the 44 archived full codes as a final comparison. It enumerates the full Cartesian candidate set and computes orbits using cube generators.

## Equality forces total domination

Write d(x) for the number of open code neighbours of x. An outside vertex has positive degree by domination. If it neighbours an isolated codeword, it must have at least two code neighbours: otherwise its closed identifying set agrees with that of the isolated codeword. Mark the outside vertices neighbouring isolated codewords. An outside vertex x cannot have exactly one marked neighbour: a path of length two to an isolated codeword gives a distinct second intermediate vertex, which is marked too. Finally, the sum of the nine neighbour degrees of x is congruent modulo two to the indicator of membership in the code: every distance-two codeword contributes twice, while x contributes nine times if selected.

The unit is 1008. Each codeword initially holds eight units. In integer units of 1/1008 a codeword with degree 0, 1, 2, or at least 3 sends 784, 882, 1008, or 1176 respectively to each outside neighbour. Order the outside vertices into five classes (degree 1, unmarked degree 2, marked degree 2, unmarked degree at least 3, marked degree at least 3). They pay a lower-class outside neighbour 0, 126, 80, 273, or 224 respectively. All transfers conserve total charge.

For every central role, equality9.py constructs all nine-place role sequences, retaining the least charge for each state (number of code neighbours, number of marked neighbours capped at two, presence of an isolated code neighbour, and parity of the degree sum). Charges and transitions are integral. The minimum final amount is at least one unit for every realizable role, so 8|C| ≥ 512. Equality requires every centre to be a minimizer. The recurrence also keeps the union of roles used by all minimizing sequences. Removing impossible role adjacencies in both directions and repeating is sound, since every realized pair occurs at both endpoint profiles. Only codeword degrees 1, 2 and unmarked outside degrees 1, 2 survive. In particular every size-64 local identifying code totally dominates Q9. The archived representatives furnish existence directly.

## Why ten punctured codes give exactly four half types

Deleting any fixed coordinate maps each parity class bijectively onto Q8. Under this map the nine open neighbours of an opposite-parity vertex become the nine members of a closed radius-one ball in Q8. Thus each parity half independently covers Q8 with radius one. The known minimum is 32, so a size-64 optimum has exactly 32 codewords of each parity.

Two punctures, of even half U in coordinate i and even half V in coordinate j, are Q8-isometric if and only if there is an even-parity-preserving Q9 isometry taking U to V and i to j. For the forward direction, extend the bijection on the eight surviving coordinates by mapping i to j. Extend the eight-bit translation by assigning its weight parity to the deleted coordinate. This is an even translation. Each even input has a unique even image with the prescribed eight output coordinates. For the reverse direction, puncture the given isometry. The same argument applies to odd halves after translation by one bit.

Check every one of the 36 punctures of the four supplied roots for radius-one coverage. Direct group enumeration distinguishes the four roots and computes each stabilizer. The distinct puncture types within a root are consequently its stabilizer coordinate orbits. Their sizes are (7,2), (8,1), (6,2,1), and (4,4,1). This gives exactly ten distinct length-eight classes, which exhaust the published classification. The four roots therefore cover every possible half, including those acquired via a coordinate permutation moving the appended bit. The number ten is an external theorem. The numerical row can be inspected in Kéri's Table I, which cites the primary classification. [Östergård and Weakley, Journal of Combinatorial Designs 8 (2000) 391–401](https://onlinelibrary.wiley.com/doi/10.1002/1520-6610%282000%298%3A6%3C391%3A%3AAID-JCD1%3E3.0.CO%3B2-R) [Kéri, Table I, p. 175](https://old.sztaki.hu/~keri/codes/survey.pdf#page=5)

## All labelled possibilities and both parities

The parity-preserving group H has order 2^8 × 9! = 92,897,280. The eight adjacent coordinate swaps generate all permutations. Conjugates of translation by binary 11 generate every even translation. A breadth-first search of these nine involutions yields all labelled even halves. The four orbits have sizes 8,640, 138,240, 120,960, and 241,920. Their union has 509,760 elements. Translating by the low bit gives all possible odd halves.

Fix each of the four even roots. For every one of the resulting 2,039,040 candidate pairs, test separation on every cube edge by forming the symmetric difference of its two closed neighbourhoods. Whenever the even root supplies a witness, that edge is already separated. The remaining 224 distinct constraints per root specify sets of odd candidates that the odd half must meet. Every accept/reject decision is also compared against the induced-graph criterion: for each selected odd vertex with a unique even neighbour e, e must have a second selected odd neighbour. Every accepted pair is subsequently verified by constructing all 512 literal signatures and comparing both endpoints on all 2,304 edges.

The row is the fixed even root. The column is the orbit type of the odd half (types indexed 0 through 3).

| Even root | 0 | 1 | 2 | 3 | Total |
| --- | ---: | ---: | ---: | ---: | ---: |
| 0 | 57 | 256 | 280 | 448 | 1,041 |
| 1 | 16 | 143 | 112 | 224 | 495 |
| 2 | 20 | 128 | 149 | 224 | 521 |
| 3 | 16 | 128 | 112 | 245 | 501 |

To determine the stabilizer of an even root, enumerate all 9! permutations and all 32 possible images of one root codeword. This determines the translation, so it suffices to check the other 31 images. Classify accepted pairs with the same even root under its computed stabilizer. To include the other coset of H, translate by the low bit and move the new even half back to its root using the inverse of its breadth-first path. Applying the stabilizer of this new root enumerates all parity-reversing identifications. Compute each full stabilizer as the parity-preserving stabilizer times two exactly when a parity-exchanging symmetry exists.

There are 44 full-group orbits, including 29 with parity-exchanging automorphisms. The sum of their orbit sizes equals the sum of the four row totals weighted by the sizes of the even-half orbits. Both equal 261,645,120. Every reciprocal entry (i,j) and (j,i) agrees after these weights. Finally the archive maps bijectively to the newly computed classes. For every class the automorphism order, number of four-vertex paths, and number of four-cycles agree individually. The numbers of classes at 0, 2, 4, 8, 16 squares are 25, 4, 7, 4, 4.
