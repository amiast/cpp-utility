#ifndef KOTONE_CENTROID_DECOMPOSITION_HPP
#define KOTONE_CENTROID_DECOMPOSITION_HPP 1

#include <vector>
#include <cassert>

namespace kotone {

// Returns a vector of parents in the centroid decomposition tree.
// The parent of the centroid decomposition tree's root is `-1`.
// Requires `tree` to be a valid representation of an undirected or rooted tree.
// Requires `0 <= root < tree.size()`.
// Reference: https://qoj.ac/blog/5ab/blog/9431
std::vector<int> centroid_decomposition(const std::vector<std::vector<int>> &tree, int root = 0) {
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
