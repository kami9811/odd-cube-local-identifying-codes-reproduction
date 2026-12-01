# Exact local searches from the 240-word Q11 witness

Starting at upper/align240-1771.txt, single-word replacements that preserve validity and size 240 reach exactly 81 subsets. Their counts by shortest replacement distance are 1, 8, 24, 32, 16. None permits an immediate deletion. No radius or memory cutoff was reached (depth four is the last nonempty layer, the memory limit used was 150,000).

There is no local identifying code of size at most 239 having at most five new words relative to this particular witness. For j=1,...,5, search all choices of j+1 original words whose deletion can be repaired using at most j outside words. All original requirements are positive hitting constraints: the 2,048 closed balls and 11,264 symmetric differences for edges. Deleting a prefix R of the proposed words exposes every row whose original hits are all in R. Any completion of R must repair all exposed rows. A deterministic hitting-set search tries each outside member of its first unsatisfied row; disjoint unsatisfied rows give a lower bound on the needed number of choices. Words with unrepairable private rows are excluded at the start of each j. This prunes only impossible extensions. The one-word deletion case is checked on the original witness by plateau.cpp. Size below 239 can be padded by restoring original words until size 239, preserving validity. Thus any improvement on this witness needs at least six additions. This conclusion is local to the given list of 240 words.

Optional rerun from this directory (Clang/GCC, C++17):

```sh
c++ -O3 -std=c++17 plateau.cpp -o plateau
./plateau ../upper/align240-1771.txt 8 150000
c++ -O3 -std=c++17 swaps.cpp -o swaps
for j in 1 2 3 4 5; do ./swaps ../upper/align240-1771.txt "$j"; done
```

The stored logs give all branch totals. The five-addition test took around four minutes on the original host.
