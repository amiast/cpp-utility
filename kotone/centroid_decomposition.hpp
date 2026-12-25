#ifndef KOTONE_CENTROID_DECOMPOSITION_HPP
#define KOTONE_CENTROID_DECOMPOSITION_HPP 1

#include <vector>
#include <cassert>

namespace kotone {

// Returns a vector of parents in the centroid decomposition tree.
// The parent of the centroid decomposition tree's root is `-1`.
// Requires `tree` to be a valid representation of an undirected or rooted tree.
// Requires `0 <= root < tree.size()`.
std::vector<int> centroid_decomposition(const std::vector<std::vector<int>> &tree, int root = 0) {
    int n = tree.size();
    assert(0 <= root && root < n);
    std::vector<int> size(n), parent(n, -1);
    std::vector<bool> removed(n);
    auto eval_size = [&](this auto &&eval_size, int u, int p) -> void {
        size[u] = 1;
        for (int v : tree[u]) {
            if (removed[v] || v == p) continue;
            eval_size(v, u);
            size[u] += size[v];
        }
    };
    auto centroid = [&](this auto &&centroid, int u, int p, int s) -> int {
        for (int v : tree[u]) {
            if (removed[v] || v == p) continue;
            if (size[v] * 2 > s) return centroid(v, u, s);
        }
        return u;
    };
    auto dfs = [&](this auto &&dfs, int u, int p) -> void {
        eval_size(u, -1);
        int c = centroid(u, -1, size[u]);
        parent[c] = p;
        removed[c] = true;
        for (int v : tree[c]) if (!removed[v]) dfs(v, c);
    };
    dfs(root, -1);
    return parent;
}

// Returns a vector of parents in the balanced decomposition tree in which every vertex has logarithmic depth.
// The parent of the balanced decomposition tree's root is `-1`.
// Requires `tree` to be a valid representation of an undirected or rooted tree.
// Requires `0 <= root < tree.size()`.
// Reference: https://www.luogu.com.cn/article/2mnmg3kj
// Reference: https://qoj.ac/blog/5ab/blog/9431
std::vector<int> fast_decomposition(const std::vector<std::vector<int>> &tree, int root = 0) {
    int n = tree.size();
    assert(0 <= root && root < n);
    std::vector<int> acc(n), parent(n, -1);
    auto merge = [&](this auto &&merge, int u, int v) -> int {
        if (u == -1) return v;
        if (v == -1) return u;
        if (acc[u] > acc[v]) std::swap(u, v);
        parent[u] = merge(parent[u], v);
        return u;
    };
    auto dfs = [&](this auto &&dfs, int u, int p) -> int {
        int s = 1;
        for (int v : tree[u]) if (v != p) s += dfs(v, u);
        acc[u] ^= s;
        if (p != -1) acc[p] ^= s;
        for (int v : tree[u]) if (v != p) merge(u, v);
        return s;
    };
    dfs(root, -1);
    return parent;
}

}  // namespace kotone

#endif  // KOTONE_CENTROID_DECOMPOSITION_HPP
