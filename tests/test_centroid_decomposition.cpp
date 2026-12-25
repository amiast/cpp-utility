// Verified with: https://judge.yosupo.jp/problem/frequency_table_of_tree_distance
// Details: https://judge.yosupo.jp/submission/427121

#include <iostream>
#include <vector>
#include <atcoder/convolution>
#include <kotone/centroid_decomposition>

using ll = long long;

int main() {
    int N;
    std::cin >> N;
    std::vector<std::vector<int>> tree(N);
    for (int i = 1; i < N; i++) {
        int u, v;
        std::cin >> u >> v;
        tree[u].push_back(v);
        tree[v].push_back(u);
    }

    std::vector<int> parent = kotone::centroid_decomposition(tree);
    std::vector<std::vector<int>> aux(N);
    int root = -1;
    for (int i = 0; i < N; i++) {
        if (parent[i] == -1) root = i;
        else aux[parent[i]].push_back(i);
    }

    std::vector<bool> removed(N);
    auto collect = [&](this auto &&collect, int u, int p, size_t d, std::vector<ll> &vec1, std::vector<ll> &vec2) -> void {
        if (d >= vec1.size()) vec1.resize(d + 1);
        if (d >= vec2.size()) vec2.resize(d + 1);
        vec1[d]++;
        vec2[d]++;
        for (int v : tree[u]) {
            if (removed[v] || v == p) continue;
            collect(v, u, d + 1, vec1, vec2);
        }
    };

    std::vector<ll> result(N);
    auto solve = [&](auto &solve, int u) -> void {
        std::vector<ll> vec_all;
        for (int v : tree[u]) {
            if (removed[v]) continue;
            std::vector<ll> vec;
            collect(v, u, 1, vec_all, vec);
            for (unsigned i = 1; i < vec.size(); i++) result[i] += vec[i] * 2;
            vec = atcoder::convolution_ll(vec, vec);
            for (unsigned i = 1; i < vec.size() && i < result.size(); i++) result[i] -= vec[i];
        }
        vec_all = atcoder::convolution_ll(vec_all, vec_all);
        for (unsigned i = 1; i < vec_all.size() && i < result.size(); i++) result[i] += vec_all[i];

        removed[u] = true;
        for (int v : aux[u]) solve(solve, v);
    };
    solve(solve, root);

    for (int i = 1; i < N; i++) std::cout << result[i] / 2 << ' ';
    std::cout << std::endl;
}
