// Verified with: https://judge.yosupo.jp/problem/point_set_tree_path_composite_sum_fixed_root
// Details: https://judge.yosupo.jp/submission/427171

#include <iostream>
#include <vector>
#include <tuple>
#include <atcoder/modint>
#include <kotone/static_top_tree>

using mint = atcoder::modint998244353;
struct Vertex { mint val, a = 1, b; };
struct Path;
struct Point {
    mint val, size;
    Point rake(const Point &other) const { return {val + other.val, size + other.size}; }
    Path add_vertex(const Vertex&) const;
};
struct Path {
    mint val, size, a, b, ea, eb;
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
Path Point::add_vertex(const Vertex &x) const { return {val + x.val, size + 1, 1, 0, x.a, x.b}; }

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int N, Q;
    std::cin >> N >> Q;
    std::vector<Vertex> vertices(N);
    for (int i = 0; i < N; i++) {
        int a;
        std::cin >> a;
        vertices[i].val = a;
    }
    std::vector<std::pair<int, int>> edges(N - 1);
    std::vector<std::vector<std::tuple<mint, mint, int, int>>> tree(N);
    for (int i = 0; i < N - 1; i++) {
        auto &[u, v] = edges[i];
        int a, b;
        std::cin >> u >> v >> a >> b;
        tree[u].emplace_back(a, b, v, i);
        tree[v].emplace_back(a, b, u, i);
    }
    std::vector<int> parent(N, -1), pos(N - 1);
    auto go = [&](this auto &&go, int u) -> void {
        for (auto [a, b, v, i] : tree[u]) {
            if (v == parent[u]) continue;
            parent[v] = u;
            pos[i] = v;
            vertices[v].a = a;
            vertices[v].b = b;
            go(v);
        }
    };
    go(0);
    kotone::static_top_tree<Vertex, Point, Path> stt(edges, vertices);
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
            int v = pos[e];
            vertices[v].a = y;
            vertices[v].b = z;
            stt.set(v, vertices[v]);
        }
        std::cout << stt.get().val.val() << '\n';
    }
}
