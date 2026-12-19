// Verified with: https://judge.yosupo.jp/problem/vertex_set_path_composite
// Details: https://judge.yosupo.jp/submission/425655

#include <iostream>
#include <vector>
#include <atcoder/modint>
#include <atcoder/segtree>
#include <kotone/heavy_light_decomposition>

using mint = atcoder::modint998244353;
using affine = std::pair<mint, mint>;
affine op(affine p, affine u) { return {u.first * p.first, u.first * p.second + u.second}; }
affine op_rev(affine p, affine u) { return op(u, p); }
affine e() { return {1, 0}; }

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int N, Q;
    std::cin >> N >> Q;
    std::vector<affine> val(N);
    for (int i = 0; i < N; i++) {
        int a, b;
        std::cin >> a >> b;
        val[i].first = a, val[i].second = b;
    }
    std::vector<std::pair<int, int>> edges(N - 1);
    for (auto &[u, v] : edges) std::cin >> u >> v;
    kotone::heavy_light_decomposition_tree<true> tree(edges);

    std::vector<affine> fwd(N), bwd(N);
    auto update = [&](int v) {
        int l = tree.balanced_left(v), r = tree.balanced_right(v);
        affine lf = l == -1 ? e() : fwd[l], rf = r == -1 ? e() : fwd[r];
        affine lb = l == -1 ? e() : bwd[l], rb = r == -1 ? e() : bwd[r];
        fwd[v] = op(op(lf, val[v]), rf);
        bwd[v] = op(op(rb, val[v]), lb);
    };
    auto prod_pfx = [&](int v) -> std::pair<affine, affine> {
        int l = tree.balanced_left(v);
        affine pf = op(l == -1 ? e() : fwd[l], val[v]);
        affine pb = op(val[v], l == -1 ? e() : bwd[l]);
        while (v != tree.head(v)) {
            int p = tree.balanced_parent(v);
            if (p == -1 || tree.head(p) != tree.head(v)) break;
            if (tree.balanced_right(p) == v) {
                int pl = tree.balanced_left(p);
                pf = op(op(pl == -1 ? e() : fwd[pl], val[p]), pf);
                pb = op(pb, op(val[p], pl == -1 ? e() : bwd[pl]));
            }
            v = p;
        }
        return {pf, pb};
    };
    auto build = [&](this auto &&build, int v) {
        if (v == -1) return;
        build(tree.balanced_left(v));
        build(tree.balanced_right(v));
        update(v);
    };
    for (int i = 0; i < N; i++) {
        int p = tree.balanced_parent(i);
        if (p == -1 || tree.head(p) != tree.head(i)) build(i);
    }

    std::vector<affine> vec(N);
    for (int i = 0; i < N; i++) vec[tree.order(i)] = val[i];
    atcoder::segtree<affine, op, e> seg(vec);
    atcoder::segtree<affine, op_rev, e> segrev(vec);

    while (Q--) {
        int t, u, v, x;
        std::cin >> t >> u >> v >> x;
        if (t == 0) {
            val[u] = {v, x};
            seg.set(tree.order(u), val[u]);
            segrev.set(tree.order(u), val[u]);
            while (true) {
                update(u);
                int p = tree.balanced_parent(u);
                if (p == -1 || tree.head(p) != tree.head(u)) break;
                u = p;
            }
            continue;
        }
        affine left = e(), right = e();
        while (tree.head(u) != tree.head(v)) {
            if (tree.order(u) > tree.order(v)) {
                left = op(left, prod_pfx(u).second);
                u = tree.parent(tree.head(u));
            } else {
                right = op(prod_pfx(v).first, right);
                v = tree.parent(tree.head(v));
            }
        }
        int a = tree.order(u), b = tree.order(v);
        affine mid = a <= b ? seg.prod(a, b + 1) : segrev.prod(b, a + 1);
        affine prod = op(op(left, mid), right);
        mint result = prod.first * x + prod.second;
        std::cout << result.val() << '\n';
    }
}
