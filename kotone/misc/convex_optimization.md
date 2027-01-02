# Convex optimization

This article introduces topics related to convex optimization for discrete problems.

# Submodular function

A submodular function is a function $f:\mathcal{P}(\Omega)\rightarrow\mathbb{R}$, where $\Omega$ is a finite set and $\mathcal{P}(\Omega)$ is its powerset, that satisfies any of the following equivalent conditions:

1. For $X\subseteq Y\subseteq\Omega$ and $x\in \Omega\setminus Y$,
$$f(X\cup\lbrace x\rbrace)-f(X)\geq f(Y\cup\lbrace x\rbrace)-f(Y).$$
2. For $S, T\subseteq\Omega$,
$$f(S)+f(T)\geq f(S\cup T)+f(S\cap T).$$
3. For $X\subseteq\Omega$ and distinct $x_1,x_2\in\Omega\setminus X$,
$$f(X\cup\lbrace x_1\rbrace)+f(X\cup\lbrace x_2\rbrace)\geq f(X\cup\lbrace x_1,x_2\rbrace)+f(X).$$

The property also describes **diminishing returns** between increasing input and decreasing marginal output.

Some notable submodular functions include:

- monotone submodular functions: $f(X)\leq f(Y)$ for $X\subseteq Y\subseteq\Omega$.
- symmetric submodular functions: $f(S)=f(\Omega\setminus S)$ for $S\subseteq\Omega$.

## Properties

- Non-negative linear combinations of submodular functions are also submodular.
- If $f$ is submodular, then $g(S)=f(\Omega\setminus S)$ is also submodular.
- If $f$ is monotone submodular and $h$ is non-decreasing and concave, then $g(S)=h(f(S))$ is submodular.

# Monge property

For integer intervals $[\ell, r)$, let $c(\ell, r)$ be a cost function for which $-c(\ell, r)$ is submodular. Define a directed graph of $N+1$ vertices, labeled $0, \dots, N$, where a directed edge from $u$ to $v$ has cost $c(u, v)$ for all $u\lt v$. We aim to find the minimum cost of a $k$-edge path from $0$ to $N$.

Since the negation of $c$ is submodular, for all $0\leq x\lt y\lt z\lt w\leq N$,

$$c(x, w)+c(y, z)\geq c(x, z)+c(y, w).$$

Since the above property also appears in Monge matrices, we extend the concept and refer to this property as the Monge property. In particular, the lower-triangular matrix $M$ defined by $M_{ij}=c(j, i)$ is a Monge matrix.

Let $d(k)$ be the minimum cost of a $k$-edge path from vertex $0$ to vertex $N$. It can be shown that $d$ is convex. That is, for $2\leq n\leq N$,

$$d(n)-d(n-1)\geq d(n-1)-d(n-2).$$

Since $d$ is convex, $d(k)$ can be computed via the Aliens method.

# Aliens method

> There are $N$ distinguishable balls. Your goal is to choose $K$ balls under certain constraints to maximize a concave function $f$. Find $f(K)$.

The above problem may be solved using DP in $O(T(N)K)$ time where $T(N)$ is the computational cost of an iteration. A different approach is to consider the following modification:

> There are $N$ balls. You may choose **any number of balls**. When you choose $k$ balls, your score is $f(k)-pk$ for a specified constant $p$. Find the **maximum** $k$ that maximizes $f(k)-pk$.

Since $f$ is concave, there exists $p$ for which $k=K$ maximizes $f(k)-pk$. Geometrically, $p$ is the slope of a supporting line intersecting $f$ at $K$. Furthermore, the maximum $k$ that maximizes $f(k)-pk$ is non-increasing as a function of $p$.

If the codomain of $f$ is the set of integers, then all marginal values $f(k)-f(k-1)$ are integers, hence an integer $p$ can be chosen for which $k=K$ maximizes $f(k)-pk$. In this case, $p$ can be computed via binary search in $\mathcal{O}(T(N)\log(\max p-\min p))$ time to recover $f(K)=(f(K)-pK)+pK$. Here, $\max p$ and $\min p$ are the maximum and minimum values of $f(k)-f(k-1)$, respectively.

```python
def maximize(K, min_p, max_p):
    def solve(p): ... # Returns (f(k)-p*k, k) where k is the maximum value maximizing f(k)-p*k.
    low = min_p
    high = max_p + 1
    while low + 1 < high:
        mid = (low + high) // 2
        if solve(mid)[1] >= K:
            low = mid
        else:
            high = mid
    return solve(low)[0] + low * K
```

This method is known as the Aliens trick, named after IOI 2016 - Aliens, among a handful of other names.

Note that the value of $k$ maximizing $f(k)-pk$ may not be unique. The above formulation chooses the maximum such $k$ for binary search. It is also possible to use other consistent tiebreakers.

Similarly, to minimize a convex function $f$, it suffices to find $p$ for which $k=K$ minimizes $f(k)-pk$. The maximum $k$ that minimizes $f(k)-pk$ is non-decreasing as a function of $p$.

```python
def minimize(K, min_p, max_p):
    def solve(p): ... # Returns (f(k)-pk, k) where k is the maximum value minimizing f(k)-pk.
    low = min_p - 1
    high = max_p
    while low + 1 < high:
        mid = (low + high) // 2
        if solve(mid)[1] >= K:
            high = mid
        else:
            low = mid
    return solve(high)[0] + high * K
```

Sometimes, it may be easy to compute the maximum (or minimum) $f(k)-pk$ but difficult to recover a particular value of $k$. Let $g(p)=\max\lbrace f(k)-pk\rbrace+pK$. Whereas $g(p)\geq f(K)$ for all $p$, the slope $p^\prime$ of a supporting line at $K$ satisfies $g(p^\prime)=f(K)$, so $f(K)=\min g(p)$.

Since $g(p)$ is the maximum of affine functions of $p$, it is convex. Thus, $\min g(p)$ can be searched in logarithmic time via ternary search or golden-section search.

```python
def maximize(K, min_p, max_p):
    def solve(p): ... # Returns max(f(k)-pk)+pK.
    low = min_p
    high = max_p
    while low + 2 < high:
        mid_l = (low * 2 + high) // 3
        mid_r = (low + high * 2) // 3
        if solve(mid_l) < solve(mid_r):
            high = mid_r
        else:
            low = mid_l
    return min(solve(low), solve(low + 1), solve(high))
```

## Related articles and problems

- [Kyopro Encyclopedia of Algorithms - Monge グラフ上の $d$-辺最短路長を計算するアルゴリズム](https://noshi91.github.io/algorithm-encyclopedia/d-edge-shortest-path-monge)
- [AtCoder Algorithm Lecture - Alien Trick](https://info.atcoder.jp/entry/algorithm_lectures/alien_trick)
- [ABC 218 H - Red and Blue Lamps](https://atcoder.jp/contests/abc218/tasks/abc218_h) - maximization
- [ABC 305 Ex - Shojin](https://atcoder.jp/contests/abc305/tasks/abc305_h) - submodular optimization; minimization with special ternary search conditions
- [ARC 168 E - Subsegments with Large Sums](https://atcoder.jp/contests/arc168/tasks/arc168_e) - minimization with special binary search conditions
- [ABC 355 G - Baseball](https://atcoder.jp/contests/abc355/tasks/abc355_g) - Monge minimization with ternary search via Larmore–Schieber DP (online algorithm for totally monotone, lower-triangular matrix); see also SMAWK algorithm
- [ABC 462 F - More ABC](https://atcoder.jp/contests/abc462/tasks/abc462_f) - minimization
- [ABC 491 G - Edge Disjoint Paths](https://atcoder.jp/contests/abc491/tasks/abc491_g) - maximization
- [灘校文化祭コンテスト 2022 Day2 K - Exhibition 3](https://atcoder.jp/contests/nadafes2022_day2/tasks/nadafes2022_day2_k) - maximization
- [TUPC 2022 K - Lebesgue Integral](https://atcoder.jp/contests/tupc2022/tasks/tupc2022_k) - Monge maximization with ternary search
- [JOI 2022/2023 Spring Training G - Chorus](https://atcoder.jp/contests/joisp2023/tasks/joisp2023_g) - Monge minimization; similar to ABC 355 G
- [JOI 2025/2026 Final Stage H - Scarecrows 2](https://atcoder.jp/contests/joi2026final/tasks/joi2026final_h) - minimization; reduction from special case of weighted bipartite matching

# Matroid

A **matroid** $M$ is a pair $(E, \mathcal{I})$ where the **ground set** $E$ is finite and its **independent sets** $\mathcal{I}$ is a subset of the power set of $E$.

A matroid $M=(E, \mathcal{I})$ satisfies the following properties:

- The empty set is independent.
- Every subset of an independent set is also independent.
- If $X, Y\in\mathcal{I}$ and $|X|\gt|Y|$, then there exists $x\in X\setminus Y$ such that $Y\cup\lbrace x\rbrace\in\mathcal{I}$. (This is also called the **exchange property**.)

A **basis** of a matroid is a maximal independent set. By the above properties, all bases of a matroid have the same size. The **rank** of a matroid is the size of a basis.

## Examples

The **free matroid** of a finite set $E$ is $(E, \mathcal{P}(E))$.

The **uniform matroid** of rank $r$ is a matroid where the independent sets are all subsets whose size is at most $r$.

A **partition matroid** is a direct sum of uniform matroids.

Given a set $E$ in a vector space $V$, if $\mathcal{I}$ is the linearly independent subsets of $E$, then $(E, \mathcal{I})$ is a **linear matroid** or **vector matroid**. The **column matroid** of a matrix is defined similarly such that its independent sets are the linearly indpendent columns of the matrix. A basis of the column matroid corresponds to a basis of the matrix.

Given a finite graph $G=(V, E)$, the **cycle matroid** or **graphic matroid** $M(G)=(E, \mathcal{I})$ is defined such that $I$ is the family of all edge sets that form a forest. Thus, a basis of a cycle matroid is a maximal forest containing a spanning tree of each connected component of $G$.

## Matroid intersection

The matroid intersection problem asks for a largest common independent set of two matroids over the same ground set. That is, to find $X\in\mathcal{I}_1\cap\mathcal{I}_2$ that maximizes $|X|$ given matroids $(E, \mathcal{I}_1)$ and $(E, \mathcal{I}_2)$.

A known algorithm solves the matroid intersection problem in $\mathcal{O}(|E|^2r)$ time where $r$ is the size of the maximum independent set.

The matroid intersection problem is a generalization of many graph problems, including maximum matchings in bipartite graphs.

Consider a bipartite graph $G=(U\cup V, E)$. Since every vertex $u\in U$ is matched with at most one edge, the constraint can be expressed as a partition matroid. Similarly, the constraint on $V$ can also be expressed as a matroid. Thus, the maximum matching is their maximum common independent set.

- [Implementation by hitonanode](https://hitonanode.github.io/cplib-cpp/combinatorial_opt/matroid_intersection.hpp.html)

## Linear matroid intersection

Let $A_1, A_2$ be two matrices with the same number of columns. The linear matroid intersection problem concerns their column matroids $M_1, M_2$.

Let $E$ be the column set and define indeterminates $x_1, \dots, x_{|E|}$. Let $D$ be the $|E|\times|E|$ polynomial matrix whose diagonal entries are $x_e$. The size of a maximum independent set is equivalent to $\text{rank}(A_1DA_2^T)$.

A randomized algorithm can compute the rank in $\mathcal{O}(nm^2)$ time where $n,m$ are the numbers of rows of $A_1$ and $A_2$.

Consider again the maximum matchings on a bipartite graph $G=(U\cup V, E)$. The Edmonds matrix $A$ of $G$ is defined by $A_{uv}=x_{uv}$ if $(u,v)\in E$, otherwise $A_{uv}=0$. We show that the size of a maximum matching is equal to $\text{rank }A$.

The previous section defines partition matroids with respect to $U$ and $V$, and these matroids can in turn be described using column matroids. Let $e_i$ be a column whose $i$-th entry is $1$ and other entries are $0$. Let $A_1$ be a $|E|$-column matrix whose $i$-th column is $e_u$ where $(u, v)$ is the $i$-th edge, and similarly define $A_2$ in terms of $e_v$. Their corresponding polynomial matrix $A_1DA_2^T$ is equal to

$$\sum_{(u, v)\in E}e_ue_v^Tx_{uv},$$

which is identical to the Edmonds matrix.

### Related problems

- [ABC 399 G - Colorful Spanning Tree](https://atcoder.jp/contests/abc399/tasks/abc399_g)

## Matroid parity problem

Consider a matroid $M=(E, \mathcal{I})$ and a collection of pairs $P=\lbrace(a_1, b_1), \dots, (a_{|P|}, b_{|P|})\rbrace$ such that $a_i, b_i\in E$. The matroid parity problem asks to find a maximum subset of $P$ such that the elements in the union of the pairs are independent.

Whereas the matroid parity problem is known to be NP-hard in general, it can be solved in polynomial time when concerned with linear matroids. In the linear matroid parity problem, the maximum size of an independent pairing is $\frac12\,\text{rank }A$ where $A$ is the skew-symmetric polynomial matrix defined by

$$A=\sum_{i=1}^{|P|}x_i(a_ib_i^\intercal-b_ia_i^\intercal)$$

for intederminates $x_1, \dots, x_{|P|}$. A randomized algorithm can compute $\text{rank }A$ in $\mathcal{O}(n^2(n+|P|))$ time where $n$ is the dimension of a vector.

A greedy algorithm for obtaining a maximum pairing is to iteratively remove pairs $(a_i, b_i)$ that satisfy

$$\text{rank }A=\text{rank}(A-x_i(a_ib_i^\intercal-b_ia_i^\intercal))$$

and update $A$ after each removal. Naïvely computing the above quantity for each pair takes $\mathcal{O}(n^3|P|)$ time.

A more efficient approach exploits properties of an invertible matrix. Since $A$ is a skew-symmetric matrix, it can only be invertible for even $n$. Without changing the solution, append zero entries to the vectors such that $n$ is even. Next, introduce additional vectors and pairs such that $A$ has full rank.

Since $A$ has full rank if and only if $A$ is invertible, we can evaluate whether $\det(A-x_i(a_ib_i^\intercal-b_ia_i^\intercal))\neq0$ for each pair $(a_i, b_i)$ instead of computing its rank, then update $A$ whenever a pair is removed. The determinant can be computed using the generalized matrix determinant lemma, which states that

$$\det(A+UV)=\det(I+V A^{-1}U)\det A.$$

Additionally, $A^{-1}$ can be updated efficiently via the Woodbury matrix identity:

$$(A+UV)^{-1}=A^{-1}-A^{-1}U(I+V A^{-1}U)^{-1}V A^{-1}.$$

Using the fact that $A^{-1}$ is a skew-symmetric matrix, setting $U=(a_i, b_i)$ and $V=x_i(-b_i, a_i)^\intercal$ yields

$$I_2+V A^{-1}U=(1+x_ia_i^\intercal A^{-1}b_i)I_2,$$

so

$$\det(A-x_i(a_ib_i^\intercal-b_ia_i^\intercal))=(1+x_ia_i^\intercal A^{-1}b_i)^2\det A$$

and

$$(A-x_i(a_ib_i^\intercal-b_ia_i^\intercal))^{-1}=A^{-1}+\frac{x_i}{1+x_ia_i^\intercal A^{-1}b_i}A^{-1}(a_ib_i^\intercal-b_ia_i^\intercal)A^{-1}.$$

Note that the newly added pairs should be tested and removed before the original pairs. The remaining pairs in $P$ form a maximum pairing. The overall time complexity is $\mathcal{O}(n^2(n+|P|))$.

### Equivalence between partition matroid parity and graph matching

Consider the problem of maximum matching on an undirected graph $G=(V, E)$. Let $M$ be the linear matroid of $|V|$-dimensional vectors, and let $e_i$ be an $|V|$-dimensional vector whose only nonzero component is $(e_i)_i=1$. Let $P$ be the collection of pairs $(e_u, e_v)$ for each edge $\lbrace u, v\rbrace$ in $E$. A maximum matching is equivalent to a maximum subset of pairs in the linear matroid partiy problem with respect to linear matroid $M$ and pairing $P$. More specifically, the matrix $A$ in the linear matroid parity problem is the **Tutte matrix** of $G$.

The above formulation implicitly represents $G$ as a partition matroid before converting it to a linear matroid. In general, graph matching and partition matroid parity problems are reducible to each other and can be solved in polynomial time. Furthermore, graph matching can be solved in $\mathcal{O}(|V|^3)$ time.

### Reduction from matroid intersection

Consider two matroids $M_1=(E, \mathcal{I}_1), M_2=(E, \mathcal{I}_2)$ with identical ground set $E$. The matroid intersection problem asks for a largest common independent subset in both matroids.

Define matroid $M^\prime=(E\times\lbrace1, 2\rbrace, \mathcal{I}^\prime)$ in which a subset $X$ is independent if $\lbrace e|(e, 1)\in X\rbrace\in\mathcal{I}_1$ and $\lbrace e|(e, 2)\in X\rbrace\in\mathcal{I}_2$. Furthermore, let $P$ be the collection of pairs $((e, 1), (e, 2))$ for each $e\in E$. A largest common independent subset is equivalent to a maximum subset of pairs in the matroid parity problem with respect to matroid $M$ and pairing $P$.

### Related problems

- [ABC 412 G - Degree Harmony](https://atcoder.jp/contests/abc412/tasks/abc412_g)
- [ABC 482 G - Degree Harmony 2](https://atcoder.jp/contests/abc482/tasks/abc482_g)

## Greedy algorithm for matroids

Consider the problem of maximizing the weight of an independent set where each element $x\in E$ has a nonnegative weight $w(x)$. The corresponding greedy algorithm is as follows:

1. Let $S$ be an empty set.
2. For each $x\in E$ in descending order of $w(x)$, if $S\cup\lbrace x\rbrace\in\mathcal{I}$, add $x$ to $S$.
3. Output $S$.

This algorithm is a generalization of Kruskal's algorithm. In particular, this algorithm always finds a basis.

If weights are allowed to be negative and the problem does not require the independent set to have full rank, the algorithm can be modified to ignore elements with negative weights.

### Related problems

- [ABC 137 D - Summer Vacation](https://atcoder.jp/contests/abc137/tasks/abc137_d)
- [JSC 2019 Qualification E - Card Collector](https://atcoder.jp/contests/jsc2019-qual/tasks/jsc2019_qual_e)
- [ABC 363 G - Dynamic Scheduling](https://atcoder.jp/contests/abc363/tasks/abc363_g)

## Aliens method for matroids

> There is a connected, weighted simple graph $G=(V, E)$. Furthermore, each edge $e\in E$ is colored either black or white. Find the minimum weight of a spanning tree that contains exactly $K$ black edges.

The above problem can be solved by iterating Kruskal's algorithm with respect to some constant $p$. In this case, the weight of a black edge $e$ is $w(e)-p$, whereas the weight of a white edge $e^\prime$ remains $w(e^\prime)$. The time complexity is $\mathcal{O}(|E|\log|E|)$.

This approach can be generalized other matroids when minimizing the cost of a basis containing $K$ elements of a certain category.

## Hall's marriage theorem and transversal matroids

Consider a bipartite graph $G=(U\cup V, E)$ where $|U|=|V|$. The following discussion holds for $|U|\neq|V|$ by replacing *perfect matching* with $X$-perfect matching where $X=\min\lbrace|U|, |V|\rbrace$.

Hall's marriage theorem states that a perfect matching exists if and only if the following is true for all $S\subseteq U$.

- $|S|\leq|T|$, where $T$ denotes the neighborhood of $S$.

The following greedy algorithm recovers a perfect matching in $\mathcal{O}(f(G)|E|)$ time, where $f(G)$ is the computational cost of determining whether a particular subgraph of $G$ has perfect matching.

1. Let $C$ be an empty set.
1. For every edge $(u, v)$, if removing vertices $u, v$ results in a bipartite graph with perfect matching, add $(u, v)$ to $C$ and remove vertices $u, v$.
3. Output $C$.

This algorithm is correct under the invariant that the remaining subgraph has a perfect matching after each iteration.

A related matroid is the **transversal matroid**, whose ground set is $U$ and independent sets $\mathcal{I}$ are subsets of $U$ whose vertices can all be matched to distinct vertices in $V$. A perfect matching exists if and only if its rank is $|U|$.

Note that a transversal matroid is different from a graphic matroid or a **bipartite matroid**, whose ground set contains edges.

Below is an outline of the proof that transversal matroids satisfy the exchange property.

- Consider $X, Y\in\mathcal{I}$ where $|X|\gt|Y|$. Let $A, B$ be matchings that saturate $X, Y$, respectively.
- The symmetric difference of $A, B$ is a subgraph of $G$ in which connected components are either
  - an isolated vertex;
  - a path alternating between $A$-edges and $B$-edges; or
  - an even-length cycle alternating between $A$-edges and $B$-edges.
- Since $|A|=|X|\gt|Y|=|B|$, the subgraph must contain more $A$-edges than $B$-edges. In particular, there exists a path $P$ whose edges originate from $A, B, A, \dots, A$.
- Let $P_A, P_B$ be the set of $A$-edges and $B$-edges in $P$, respectively. Then $(B\cup P_A)\setminus P_B$ is a matching that saturates $Y\cup\lbrace x\rbrace$ where $x\in X\setminus Y$ is an endpoint of $P$.

### Related problems

- [ARC 076 F - Exhausted?](https://atcoder.jp/contests/arc076/tasks/arc076_d)
- [ARC 106 E - Medals](https://atcoder.jp/contests/arc106/tasks/arc106_e)
- [AJO 2024 Final B - Meetings](https://atcoder.jp/contests/ajo2024-final/tasks/ajo2024_final_b)
- [ABC 437 G - Colorful Christmas Tree](https://atcoder.jp/contests/abc437/tasks/abc437_g)
- [ABC 487 G - D///v///s///ble](https://atcoder.jp/contests/abc487/tasks/abc487_g)

## Rado's theorem and general transversal matroids

Hall's marriage theorem can be generalized to matroids.

Consider the previous bipartite graph $G=(U\cup V, E)$ and an additional matroid $M=(V, \mathcal{I}_V)$. Say a matching is $M$-independent if the $V$-side of the matching is independent in $M$.

Rado's theorem states that a perfect, $M$-independent matching exists if and only if the following is true for all $S\subseteq U$.

- $|S|\leq\text{rank}(T)$, where $T$ denotes the neighborhood of $S$.

In particular, setting $M$ as the free matroid of $V$ gives Hall's theorem.

Furthermore, the transversal matroid can likewise extend to $M$-independent matchings. Let $\mathcal{I}_U$ be the subset of all $U$ for which there exists a $M$-independent matching that saturates $U$. Edmonds proved that $(U, \mathcal{I}_U)$ is also a matroid in [*Submodular functions, matroids, and certain polyhedra*](https://mathscinet.ams.org/mathscinet/relay-station?mr=0270945).

### Related problems

- [yukicoder No.3879 Flexible Link Network](https://yukicoder.me/problems/no/3879)
- [KeioPC2025 A - I Love MST Problem](https://atcoder.jp/contests/KeioPC2025/tasks/KeioPC2025_a)
