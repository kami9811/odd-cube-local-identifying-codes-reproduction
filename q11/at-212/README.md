# A necessary condition for a 212-code in the 11-cube

The proven unconditional lower bound remains 212. A local identifying code of size 212 with at most ten isolated selected words would have exactly five in each parity, forming a distance-two pentagon on each side. Its existence would imply the exact binary covering number K₂(10,1)=107. This supplement excludes the other minimum-isolate case via a partial-cover packing argument. It neither excludes the two-pentagon split nor configurations with eleven or more isolates.

## 1. Packing two-dimensional faces

At most 42 two-dimensional faces in Q11 can have pairwise distance at least three, where the distance between faces is the minimum Hamming distance of their vertices. For a face F and a coordinate subset J, let z_J(F) be the average of the Walsh character (−1) to the power Σ_{i∈J}x_i over its four vertices. This is zero if J intersects either free coordinate, otherwise it is the fixed character value. Two faces have ℓ=7,8,9 common fixed coordinates. If d of these coordinates disagree then d is exactly their distance, and Σ_{|J|=j}z_J(F)z_J(G)=K_j(d;ℓ), the coefficient of t^j in (1−t)^d(1+t)^(ℓ−d).

Put F_ℓ(d)=6K_0+4(K_1+K_9)+2(K_2+K_8)+K_3+K_7. Terms above degree ℓ are zero. The row of values from d=0 to d=ℓ is

| ℓ | coefficient sums at successive distances d |
|---|---|
| 7 | 112, 48, 16, 0, 0, 0, 0, −16 |
| 8 | 160, 64, 32, 0, 0, 0, 0, 0, −32 |
| 9 | 256, 64, 64, 0, 0, 0, 0, 0, 0, −64 |

Summed over ordered pairs of faces from a family of size M, each K_j sum equals Σ_{|J|=j}(Σ_F z_J(F))² and is nonnegative. The constant term contributes 6M². The off-diagonal F-values are nonpositive, and each self-pair contributes 256. Hence 6M²≤256M and M≤42. This proof requires no optimization software.

## 2. An odd-excess partial-cover inequality

Let B comprise b vertices of one parity of Q11. On the opposite parity define d(y)=|N(y)∩B|, P={y:d(y)=0}, p=|P|, e(y)=max(d(y)−1,0), and E=Σe=11b−1024+p. On the B side set t(v)=|N(v)∩P| and u=number of vertices with odd t(v). Write

    D=100b−10240+9p+u.

**If E is odd and E≥91 then D≥22.**

Let A be the open-neighbor sum. From the partial-cover identity in the main proof,

    D = Σ_(v outside B on its parity) λ(v) + Σ_(y:d(y)≥3) (d(y)−1)(d(y)−2),
    λ(v) = Ae(v) − 1_[t(v) even].

Each λ(v) is even and nonnegative: Ae(v)=A²1_B(v)−11+t(v), and A²1_B is even outside B. D is even. The sum Σ_y C(d(y),2) is even, being twice the number of distance-two pairs in B. If every positive d were one or two this sum would equal E. Hence some point y has d=d(y)≥3.

Assume D≤20. The intrinsic contribution of y is (d−1)(d−2). Every one of its 11−d neighbors outside B has Ae≥d−1, hence λ≥2 ceil((d−2)/2). For d≥5 these contributions already exceed 20. Choose three B-neighbor directions i,j,k of y. The three distinct vertices y+e_i+e_j and its analogues for pairs ik and jk are at least double-covered. Their common opposite corner w=y+e_i+e_j+e_k is off N(y). If w∈B, all three of those vertices are triple-covered, costing at least six further units. Otherwise Ae(w)≥3 and λ(w)≥2. This rules out d=4, for which the intrinsic-plus-neighbor contribution already equals 20. Thus d=3, w∉B, D=20, and y is the only triple-covered point. The entire λ budget is spent at the eight neighbors y+e_a outside B and at w, each with λ=2. Denote these nine defect vertices by L. Its distance-four graph is a star with center w: any two of the eight exterior neighbors are distance two, and all are distance four from w.

Join pairs of B vertices at distance two. Their two common even/odd opposite-side neighbors are double-covered except when one is y. The three B-neighbors of y span a triangle. Any two edges b b₁, b b₂ not both from this triangle have disjoint two-coordinate flip supports I,J: a shared flip gives a common opposite-side neighbor of all three B vertices, necessarily y. Each of the four crosspoints b+e_i+e_j for i∈I,j∈J is adjacent to two distinct vertices b+e_i,b+e_j of positive e. None can lie in B, since that would make both vertices triple-covered. Thus all four have λ≥2 and lie in L. But the four crosspoints have two vertex-disjoint pairs at distance four, impossible in L. This proves that every edge outside the triangle is an isolated edge component.

Every such ordinary edge and its two common, exactly double-covered neighbors form a two-face. Distinct ordinary faces have distance at least three. Their B vertices are different and nonadjacent in the B distance-two graph. An opposite-side vertex in a face has exactly its two prescribed B neighbors. If two opposite-side vertices from different faces had distance two, their two common neighbors could not lie in B, and both would see e≥1 twice. Hence both are in L and, being at distance two from each other, they are y+e_a,y+e_b among the eight exterior neighbors. Their only common opposite-side neighbors are y and y+e_a+e_b, although neither of our two double-covered vertices can be the triple-covered y. This contradiction proves the separation.

The excess E accounts for 2 at y, one each at the three other covered opposite-side vertices of its three-face, and 2 for each ordinary face. Therefore (E−5)/2 ordinary faces form a distance-three family, so E≤89 by Section 1. This proves the partial-cover inequality.

## 3. Consequence at 212 words

Use the ordered graph and the same-parity covering repair from the main proof. A 212-code must sustain a partial-to-full covering deficit of at least two in total because K₂(10,1)≥107. At least ten isolates are necessary by the chromatic gap orders s(1)=5, s(2)=10. For exactly ten, either both parities have a positive deficit with five points each, or all ten lie on one parity supporting gap two. In the split case each ordered graph is a pentagon; any extra geometric chord gives a triangle and an edge, providing a two-star cover, so the true distance-two graphs are pentagons. Each β=2 and ρ=3. The original counts on each side must be at least 106: remove two opposite-side isolates, add three centers, and apply K₂(10,1)≥107. Both counts are therefore exactly 106. This constructs a full 107-word binary length-ten covering code, proving K₂(10,1)=107.

If all ten points lie on the same parity, order the isolated points to realize α=β as in the main proof. The unique ten-vertex graph attaining gap two is two vertex-disjoint pentagons. A chord in either true geometric pentagon yields a two-star cover of that pentagon, and any cross-edge leaves two perfectly matchable four-vertex paths after its endpoints are removed. In either case the full ten-point set would fit in five stars, contradicting its required ρ≥β+2=6. Hence the true graph is exactly 2C5. Its ten isolated words have u=70: there are ten edges, each with two common star centers, no triple stars, and 110 total neighborhood incidences. The original side containing the ten holes has at least 111 words since four removable words can be dropped and the other parity has no holes. The opposite partial cover B has at most 101 words. The basic partial-cover inequality 100b−10240≥−9p−u gives b≥101, so b=101. Now E=97 and D=20. Section 2 excludes this case.

The graph gap orders and the uniqueness of 2C5 at ten vertices are from Gyárfás, Sebő and Trotignon, [The chromatic gap and its extremes](https://arxiv.org/abs/1108.3444). The current tables for length-ten covering codes record 107–120. This supplement uses only the lower value, from [Bertolo, Östergård and Weakley](https://doi.org/10.1002/jcd.20008).

Run `python3 check.py` for the exact Walsh table, the numerical lower contributions by coverage degree, and a direct finite signed-hypercube check of the defect-set incidence facts used above.

## 4. Alternative ending for the certified size-211 exclusion

The main lower-bound package reduces a single deficit of at least three at size 211 to fifteen exact same-parity hole histograms with partial cover size b=100. single-case-histograms.txt lists those histograms in the order obtained from single-gap.py. For every row, u is the number of singly incident stars plus the number of listed odd high multiplicities. Recalculation gives D=9p+u−240=0 for all fifteen.

More generally if D=0, the identity in Section 2 implies there are no triple-covered points and no outside B vertex adjacent to two points of positive excess. If two B-distance-two edges were incident, intersecting flip supports would produce a triple-covered point. With disjoint supports each crosspoint would see two distinct double-covered points and could not lie in B. Thus all such edges form a matching. Their two midpoint vertices account for all double-covered points. The faces of distinct edges are at mutual distance ≥3: a distance-two pair of midpoint vertices from distinct faces would have two common neighbors outside B, each touching two double-covered points. The B-side and opposite-parity distance exclusions follow as in Section 2. Consequently at D=0, E is even and E/2≤42.

For the eight p=17 rows, E=11·100−1024+17=93. For the seven p=18 rows, E=94, requiring 47 separated faces. All fifteen therefore violate the D=0 condition. This supplies an independent last step in place of the anti-neighborhood recursion, after exactly the same histogram and charge exclusions used in the main proof.
