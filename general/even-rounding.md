# Even rounding of the odd-cube lower bound

Let n>=3 be odd and let C be a local identifying code of the binary n-cube. Then

    |C| >= 2 ceil(2^{n−1}/(n−1)).

The preceding audit gives (n−1)|C|−2^n >= f(n)s at n>=7, where s is the number of isolated selected words and f(n)=(n²−8n+8)/(4(n−1)). Its full short discharging proof is included in previous-discharge.tex. For any set E on one parity that covers the other by open neighborhoods, define h=A1_E−1 and N=2^{n−1}. Then

    (n−1)((n−1)|E|−N)
       = sum_{v outside E on its side}(Ah(v)−1) + sum_y h(y)(h(y)−1) >= 0.

Indeed sum h=n|E|−N and sum_{v in E} Ah(v)=sum_y (h(y)+1)h(y); expand to get the identity. At an exterior v of E's parity, Ah(v)=(A²1_E)(v)−n is a nonnegative odd integer by parity of the number of two-step walks to any other point. Each half of every total dominating set therefore has size at least ceil(N/(n−1)).

For any local identifying C with at most four isolates, the ordered repair graph from q7/proof.md admits a repair to a total dominating set of size at most |C|. Its graph has at most four vertices, so maximum independent-set size equals minimum clique-cover size; every clique in the ordered graph is covered by one open star. The argument applies in all dimensions.

Set k=ceil(2^n/(n−1)). If k is even, the preceding lower bound already proves the claim. If k is odd, the only integer between the two bounds is k. Were |C|=k, its surplus S=(n−1)k−2^n would be even and strictly less than n−1, hence S<=n−3. For odd n>=23 the polynomial n²−24n+28 is positive, giving 5f(n)>n−3. Consequently s<=4, so both parity halves of the repaired total dominating set must together have at least k+1 words, a contradiction. For 7<=n<=21 only n=11,13,15 have odd k. Their respective surpluses are 2,4,6, giving maxima of 1,2,2 isolates at size k. The same contradiction applies. Small dimensions 3 and 5 have minima 4 and 8.

This strengthens ordinary ceiling rounding by one infinitely often. Put n=3·4^r+1 for any r>=1. Then 2^n/(n−1)=2^{n−2r}/3 with a positive odd exponent. Its ordinary ceiling (2^{n−2r}+1)/3 is odd. The first dimensions are 13, 49 and 193. In Q13 the new bound is 684.

A further finite example uses the published K(14,1)>=1172 and the fact that a graph on at most nine vertices has clique-cover number minus independence number at most one. At n=15 and k=2342, S=20 and f=113/56, so s<=9. The ordered graph repairs C into a total dominating set of size at most 2343. Each of its parity halves punctures to a length-14 covering and has at least 1172 points, a contradiction. Monotonicity under adjoining points gives M^L(15)>=2343. Kéri's table: https://old.sztaki.hu/~keri/codes/2_tables.pdf . Graph gap: https://arxiv.org/abs/1108.3444 .

## Transferring covering bounds to larger odd cubes

Let K=K(n−1,1), the minimum size of a radius-one binary covering in length n−1. Each half of a total dominating set in Q_n punctures to such a covering, so its total size is at least 2K. The ordered repair graph J on the s isolates of a k-word code produces a total dominating set of size at most k+θ(J)−α(J), where θ is the minimum number of cliques covering its vertices and α is its independence number. The clique and deletion arguments are in ../q7/proof.md and work in any dimension.

Here is an elementary upper bound on the extra cost, valid for every finite graph. Put F(b)=b(b+3)/2 and w(s)=min{b>=0 : F(b)>=s}. Then

    θ(J)−α(J) ≤ floor((s−w(s))/2).

For s=0 this is immediate. For positive s set a=α(J), and remove the vertices of a maximal collection of t disjoint triangles. The remaining r=s−3t vertices induce a triangle-free graph. Any triangle-free graph with independence number at most a has order at most F(a). Indeed the empty case starts the induction, any vertex has at most a neighbors, and deleting its closed neighborhood leaves independence number at most a−1. The recurrence F(a)=F(a−1)+a+1 proves the claim. Now F(a+t)−F(a)−3t=t(2a+t−3)/2>=0, giving a+t>=w(s). Pair matched vertices of a maximum matching of the remaining graph, and cover unmatched vertices singly. The unmatched vertices are independent, so this gives at most (r+a)/2 cliques. The removed triangles give t further cliques. Subtracting a proves the estimate.

For odd n>=7 the surplus inequality gives s≤s_max=floor(((n−1)k−2^n)/f(n)). Since s−w(s) is nondecreasing, a size k can be excluded whenever the bound below fails:

    2K ≤ k+floor((s_max−w(s_max))/2).

In Q21 at k=104960 we have s_max=583 and w=33. The repair gives at most 105235 words, while the covering table gives 2K(20,1)>=105236. Hence M^L(21)>=104961, 103 above the even-rounded bound. In Q29 at k=19174022 we have s_max=309 and w=24. The repair gives at most 19174164 words, while 2K(28,1)>=19174168. Hence M^L(29)>=19174023, 61 above the even-rounded bound. A smaller local identifying code could be padded to the tested size and is excluded as well. Source for both covering inputs: https://old.sztaki.hu/~keri/codes/2_tables.pdf, first page, entries n=20 and n=28.

There is a stronger linear bound for this ordered graph: θ(J)−α(J) ≤ c_n s, where c_n=(n+1)/(2(n+3)). Its maximum degree is at most n, since each of the n cube neighbors of an isolate can nominate only one edge. Take a maximum independent set A in the triangle-free remainder H above. For any v in A, at most one outside point can have v as its only neighbor in A. Two such points would be nonadjacent, by triangle-freeness, and could replace v. All outside points meet A by maximality. Counting edges from A therefore gives n|A|>=2(r−|A|)−|A| and |A|>=2r/(n+3). A maximum matching in H costs at most (r+|A|)/2 cliques. Since α(J)>=|A|, its repair overhead is at most t+(r−|A|)/2 ≤ t+c_n r ≤ c_n s, using 3c_n>=1. In Q21, k=104962 gives s_max=594, c_n=11/24 and hence a repaired size at most 105234, below 105236. Thus M^L(21)>=104963, 105 above even rounding. In Q29 this linear estimate also excludes k=19174022.

## An additive improvement of exponential size for n congruent to one modulo six

Put d=n−1, B=2^n/d and c=(n+1)/(2(n+3)). For n>=7 the two inequalities just proved give 2K(d,1)≤k+c(dk−2^n)/f(n). Rearrangement yields

    k ≥ B + f(n)/(f(n)+cd) · (2K(d,1)−B).

For every positive d divisible by six, Wu and Chen proved K(d,1)≥(d−2)2^d/(d²−2d−2). Thus for all n>=7 congruent to one modulo six the following explicit lower bound holds:

    M^L(n) ≥ B + f(n)/(f(n)+cd) · 2B/(d²−2d−2).

The extra term is asymptotic to (2/3)·2^n/n³ along that progression, since f(n)/n tends to 1/4 and c tends to 1/2. This is an asymptotic for the proved lower-bound improvement, not an asymptotic equality for the optimum. Source: Ying-Sian Wu and Jun-Yo Chen, Discrete Mathematics 347, 113752, https://arxiv.org/abs/2203.16901 .

The integer checks in check.py use s_max and rounding as in the preceding section. They give:
n=13: 686; n=15: 2348; n=19: 29183; n=21: 104963; n=23: 381783; n=25: 1399634; n=27: 5166937; n=29: 19174023; n=31: 71633792; n=49: 11731450237969.
The n=15,23,27 entries use the published lower bounds K(14,1)>=1185, K(22,1)>=191501 and K(26,1)>=2589179 from Gijswijt and Polak, IEEE Transactions on Information Theory, Table 1: https://arxiv.org/html/2504.01932v2#S5 . The published SDP computations were not rerun in this audit. The n=21,29 entries use Kéri’s table and the remaining entries use Wu–Chen. Prior sections also give inequalities using only older covering inputs.
