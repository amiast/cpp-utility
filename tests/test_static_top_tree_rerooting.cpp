// Verified with: https://judge.yosupo.jp/problem/point_set_tree_path_composite_sum
// Details: https://judge.yosupo.jp/submission/427170

#include <iostream>
#include <vector>
#include <tuple>
#include <atcoder/modint>
#include <kotone/static_top_tree>

using mint = atcoder::modint998244353;
struct Vertex { mint val, a = 1, b; int count = 0; };
struct Path;
struct Point {
    mint val, size;
    Point rake(const Point &other) const { return {val + other.val, size + other.size}; }
    Path add_vertex(const Vertex&) const;
};
struct Path {
    mint val, size, a = 1, b, ea = 1, eb;
    Path compress(const Path &other) const {
        return {
            val + a * (other.ea * other.val + other.eb * other.size) + b * other.size,
            size + other.size,
            a * other.ea * other.a,
            a * (other.ea * other.b + other.eb) + b,
            ea,
            eb
        };
    }
    Point add_edge() const { return {ea * val + eb * size, size}; }
};
Path Point::add_vertex(const Vertex &x) const { return {val + x.val, size + x.count, 1, 0, x.a, x.b}; }

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int N, Q;
    std::cin >> N >> Q;
    std::vector<Vertex> vertices(N * 2 - 1);
    for (int i = 0; i < N; i++) {
        int a;
        std::cin >> a;
        vertices[i].val = a;
        vertices[i].count = 1;
    }
    std::vector<std::pair<int, int>> edges;
    for (int i = N; i < N * 2 - 1; i++) {
        int u, v, a, b;
        std::cin >> u >> v >> a >> b;
        edges.emplace_back(u, i);
        edges.emplace_back(v, i);
        vertices[i].a = a;
        vertices[i].b = b;
    }
    kotone::static_top_tree<Vertex, Point, Path, true> stt(edges, vertices);
    while (Q--) {
        int t;
        std::cin >> t;
        if (t == 0) {
            int w, x;
            std::cin >> w >> x;
            vertices[w].val = x;
            stt.set(w, vertices[w]);
        } else {
            int e, y, z;
            std::cin >> e >> y >> z;
            e += N;
            vertices[e].a = y;
            vertices[e].b = z;
            stt.set(e, vertices[e]);
        }
        int r;
        std::cin >> r;
        std::cout << stt.get(r).val.val() << '\n';
    }
}
