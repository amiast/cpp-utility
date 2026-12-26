# Static Top Tree

The `static_top_tree` maintains dynamic programming for static trees and mutable vertex-values.

Dynamic programming on tree (henceforth, DPoT) is a divide-and-conquer technique that solves a problem consisting of a rooted tree with $N$ vertices and some values $x_v$ associated with each vertex $v\in V$. DPoT computes some aggregate function of the tree as $\mathtt{dp}(r)=f(x_1, \dots, x_N)$ where $r$ is the root. It is described by the following pseudocode.

- Define function $\mathtt{dp}(v)$:
    1. Maintain a list $\mathtt{states}$.
    2. For each child $u$ of $v$, add $\mathtt{dp}(u)$ to $\mathtt{states}$.
    3. Merge $\mathtt{states}$ into vertex $v$ and return the result.

A static top tree solves DPoT with the additional capability of efficiently modifying the associated values $x_v$ and recomputing $\mathtt{dp}(r)$ as online queries.

In `static_top_tree<Vertex, Point, Path>`,

- `Vertex` represents associated values $x_v$.
- `Point` is a point cluster, which represents a collection of subtrees attached to a single boundary vertex.
    - Two point clusters $a, b$ can combine ("rake") into a single point cluster $a.\mathtt{rake}(b)$.
    - A point cluster $a$ can incorporate a parent vertex $v$ into a path cluster $a.\mathtt{add\_vertex}(x_v)$.
- `Path` is a path cluster, which represents a heavy path (described later), possibly with subtrees attached along that path.
    - Two path clusters $c, d$, where $c$ is closer to the root than $d$, can combine ("compress") into a single path cluster $c.\mathtt{compress}(d)$.
    - A path cluster $c$ can incorporate a parent edge and convert into a point cluster $c.\mathtt{add\_edge}()$.

DPoT can be described in terms of the above methods. (Note that a static top tree does not necessarily compute clusters in the order presented below.)

- Define function $\mathtt{dp}(v)$:
    1. Initialize an empty point cluster $p$.
    2. For each child $u$ of $v$, compute path cluster $q_u\leftarrow\mathtt{dp}(u)$ and update $p\leftarrow p.\mathtt{rake}(q_u.\mathtt{add\_edge}())$
    3. Return path cluster $q_v\leftarrow p.\mathtt{add\_vertex}(x_v)$.

This is inefficient for online queries because an update can affect $\Theta(N)$ clusters in the worst case. The following approach is more efficient by introducing weight-balanced heavy-light decomposition. (Again, this pseudocode is an abstract view of how clusters are computed, and it does not represent the precise balanced structure.)

- Define function $\mathtt{dp}(v)$:
    1. Initialize an empty point cluster $p$.
    2. For each light child $u$ of $v$, compute path cluster $q_u\leftarrow\mathtt{dp}(u)$ and update $p\leftarrow p.\mathtt{rake}(q_u.\mathtt{add\_edge}())$
    3. Compute path cluster $q_v\leftarrow p.\mathtt{add\_vertex}(x_v)$.
    4. If $v$ has a heavy child $h$, compute $q_h\leftarrow\mathtt{dp}(h)$ and update $q_v\leftarrow q_v.\mathtt{compress}(q_h)$.
    5. Return $q_v$.

Since the cluster hierarchy is weight-balanced, its height is $\mathcal{O}(\log N)$. Thus, an update to a vertex affects only $\mathcal{O}(\log N)$ clusters along its path to the root.

Furthermore, since a static top tree benefits from the structure of a weight-balanced binary tree, it can solve a class of problems in $o(N^2)$ time whereas ordinary, size-dependent DPoT consumes $\Theta(N^2)$ time in the worst case.

A static top tree can also evaluate rerooting DP by storing each path cluster in both directions. A path may be read in either direction, and the former parent side of a vertex is raked like other branches. In this case, $c.\mathtt{compress}(d)$ computes a single path cluster for which $c$ is closer than $d$ to the considered root.

This documentation assumes cluster operations can be computed in constant time.

<br>

## Construction

```cpp
(1) kotone::static_top_tree<Vertex, Point, Path, REROOTING = false> stt()
(2) kotone::static_top_tree<Vertex, Point, Path, REROOTING = false> stt(std::vector<std::pair<int, int>> edges, std::vector<Vertex> vertices, int root = 0)
```

Constructs a static top tree of $N$ vertices.

- (1) Constructs an empty tree and leaves its methods undefined.
- (2) Uses `edges` and `root` to construct the underlying static tree. Uses `vertices` to initialize the associated values $x_v$.

### Constraints

- `Point` and `Path` are default-constructible.
- `Point{}` represents an empty point cluster.
- If `REROOTING == true`, `Path{}` represents an empty path cluster.
- The following methods are defined:
    - `Point Point::rake(Point p) const`
    - `Path Point::add_vertex(Vertex x) const`
    - `Path Path::compress(Path q) const`
    - `Point Path::add_edge() const`
- `compress` is associative.
- `rake` is associative and commutative.
- (2) `edges` represents a valid undirected nonempty tree.
- (2) `edges.size() + 1`$=$`vertices.size()`$=N$.
- (2) $0\leq u,v\lt N$ for all edges $(u, v)$.
- (2) $0\leq r\lt N$.

### Time complexity

- $\mathcal{O}(N\log N)$

<br>

## Size

```cpp
int stt.size()
```

Returns $N$, the number of vertices.

### Time complexity

- $\Theta(1)$

<br>

## Retrieval

```cpp
(1) Point stt.get()
(2) Point stt.get(int v)
```

- (1) Returns point cluster $\mathtt{dp}(r).\mathtt{add\_edge}()$ evaluated with $r$ as the root.
- (2) Returns point cluster $\mathtt{dp}(v).\mathtt{add\_edge}()$ evaluated with $v$ as the root.

### Constraints

- (2) `REROOTING == true`.
- (2) $0\leq v\lt N$.

### Time complexity

- (1) $\Theta(1)$
- (2) $\mathcal{O}(\log N)$

<br>

## Update

```cpp
void stt.set(int v, Vertex val)
```

Updates $x_v$ to the specified value.

### Constraints

- $0\leq v\lt N$.

### Time complexity

- $\mathcal{O}(\log N)$

<br>

## Related problems (external links)

<details><summary>Click to unfold (spoilers)</summary>

- [ABC 269 Ex - Antichain](https://atcoder.jp/contests/abc269/tasks/abc269_h)
- [ABC 351 G - Hash on Tree](https://atcoder.jp/contests/abc351/tasks/abc351_g)
- [ABC 460 F - Farthest Pair Query](https://atcoder.jp/contests/abc460/tasks/abc460_f)
- [ABC 460 G - Vertex Flip Query](https://atcoder.jp/contests/abc460/tasks/abc460_g)
- [NDPC T - Independent Set](https://atcoder.jp/contests/ndpc/tasks/ndpc2026_t)

</details>

<br>
