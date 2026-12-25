#ifndef KOTONE_LCA_HPP
#define KOTONE_LCA_HPP 1

#include <vector>
#include <array>
#include <algorithm>
#include <cassert>
#include <kotone/sparse_table>

namespace kotone {

// A data structure that manages the lowest common ancestors (LCA) of nodes in a tree (forest).
// Reference: https://info.atcoder.jp/entry/algorithm_lectures/linear_time_lca
struct lca_tree {
  private:
    constexpr static int _BLOCK_SIZE = 8;
    constexpr static std::array<std::array<std::array<int, _BLOCK_SIZE>, _BLOCK_SIZE>, 1 << (_BLOCK_SIZE - 1)> _TABLE = [](){
        std::array<int, _BLOCK_SIZE> arr{};
        std::array<std::array<std::array<int, _BLOCK_SIZE>, _BLOCK_SIZE>, 1 << (_BLOCK_SIZE - 1)> table{};
        for (int k = 0; k < 1 << (_BLOCK_SIZE - 1); k++) {
            for (int i = 0; i < _BLOCK_SIZE - 1; i++) arr[i + 1] = arr[i] + (k >> i & 1 ? -1 : 1);
            for (int l = 0; l < _BLOCK_SIZE; l++) {
                int j = l;
                for (int i = l; i < _BLOCK_SIZE; i++) {
                    if (arr[i] < arr[j]) j = i;
                    table[k][l][i] = j;
                }
            }
        }
        return table;
    }();

    kotone::sparse_table<std::pair<int, int>,
        [](std::pair<int, int> a, std::pair<int, int> b){ return (a < b ? a : b); }
    > _st;
    std::vector<int> _pos, _depth, _euler, _patterns;
    int _num_nodes = 0;

    // Reference: https://codeforces.com/blog/entry/135239
    void _init_tour(const std::vector<std::pair<int, int>> &edges) {
        std::vector<int> parent(_num_nodes), deg(_num_nodes);
        std::vector<bool> has_parent(_num_nodes);
        bool is_rooted = true;
        for (auto [u, v] : edges) {
            assert(0 <= u && u < _num_nodes);
            assert(0 <= v && v < _num_nodes);
            assert(u != v);
            parent[u] ^= v;
            parent[v] ^= u;
            deg[u]++;
            deg[v]++;
            if (has_parent[v]) is_rooted = false;
            has_parent[v] = true;
        }
        if (is_rooted) {
            for (int i = 0; i < _num_nodes; i++) {
                if (!has_parent[i]) deg[i] = 0;
            }
        }
        std::vector<int> bottom_up;
        bottom_up.reserve(_num_nodes);
        std::vector<bool> removed(_num_nodes);
        for (int i = 0; i < _num_nodes; i++) {
            for (int u = i; deg[u] == 1; u = parent[u]) {
                int p = parent[u];
                deg[u] = 0;
                deg[p]--;
                parent[p] ^= u;
                removed[u] = true;
                bottom_up.push_back(u);
            }
        }
        for (int i = 0; i < _num_nodes; i++) {
            if (removed[i]) continue;
            parent[i] = _num_nodes;
            bottom_up.push_back(i);
        }
        std::vector<int> size(_num_nodes + 1, 1);
        for (int v : bottom_up) size[parent[v]] += size[v];
        _euler.assign(_num_nodes * 2 + 1, _num_nodes);
        _pos.assign(_num_nodes + 1, -1);
        _depth.assign(_num_nodes + 1, -1);
        _pos[_num_nodes] = 0;
        while (bottom_up.size()) {
            int v = bottom_up.back(), p = parent[v];
            bottom_up.pop_back();
            int s = size[v];
            size[v] = size[p];
            size[p] -= s;
            _depth[v] = _depth[p] + 1;
            _pos[v] = size[p] * 2 - _depth[v] - 1;
            _euler[_pos[v]] = v;
            _euler[_pos[v] + s * 2 - 1] = p;
        }
    }

    void _init_table() {
        int euler_len = _euler.size(), st_len = (euler_len + _BLOCK_SIZE - 1) / _BLOCK_SIZE;
        _patterns.resize(st_len);
        std::vector<std::pair<int, int>> vec(st_len);
        for (int b = 0; b < st_len; b++) {
            int l = b * _BLOCK_SIZE;
            int r = std::min((b + 1) * _BLOCK_SIZE, euler_len);
            int j = l;
            for (int i = l; i < r; i++) {
                if (_depth[_euler[i]] < _depth[_euler[j]]) j = i;
                if (i + 1 < r && _depth[_euler[i + 1]] == _depth[_euler[i]] - 1) {
                    _patterns[b] |= 1 << (i - l);
                }
            }
            vec[b] = {_depth[_euler[j]], j};
        }
        _st = vec;
    }

  public:
    lca_tree() {}

    // Constructs a tree for the specified forest.
    // Constructs a rooted forest if every edge `{u, v}` is directed from `u` to `v`.
    // Otherwise, constructs a forest with arbitrary roots.
    // Requires `num_nodes >= 0`.
    // Requires `0 <= u, v < num_nodes` and `u != v` for each pair `{u, v}` in `edges`.
    // Requires `edges` to represent a valid forest.
    lca_tree(const std::vector<std::pair<int, int>> &edges, int num_nodes) : _num_nodes(num_nodes) {
        assert(num_nodes >= 0);
        _init_tour(edges);
        _init_table();
    }

    // Constructs a tree for the specified tree.
    // Constructs a rooted tree if every edge `{u, v}` is directed from `u` to `v`.
    // Otherwise, constructs a tree with arbitrary roots.
    // Requires `0 <= u, v < num_nodes` and `u != v` for each pair `{u, v}` in `edges`, where `num_nodes == edges.size() + 1`.
    // Requires `edges` to represent a valid tree.
    lca_tree(const std::vector<std::pair<int, int>> &edges) : lca_tree(edges, edges.size() + 1) {}

    // Returns the number of nodes in the tree.
    int size() const noexcept {
        return _num_nodes;
    }

    // Returns the lowest common ancestor of nodes `u` and `v`.
    // If `u` and `v` are disconnected, returns `-1`.
    // Requires `0 <= u < num_nodes`.
    // Requires `0 <= v < num_nodes`.
    int lca(int u, int v) const {
        assert(0 <= u && u < _num_nodes);
        assert(0 <= v && v < _num_nodes);
        int l = _pos[u], r = _pos[v];
        if (l > r) std::swap(l, r);
        int bl = l / _BLOCK_SIZE, br = r / _BLOCK_SIZE;
        if (bl == br) {
            int i = bl * _BLOCK_SIZE + _TABLE[_patterns[bl]][l % _BLOCK_SIZE][r % _BLOCK_SIZE];
            return _euler[i] == _num_nodes ? -1 : _euler[i];
        }
        int x = _euler[bl * _BLOCK_SIZE + _TABLE[_patterns[bl]][l % _BLOCK_SIZE][_BLOCK_SIZE - 1]];
        int y = _euler[br * _BLOCK_SIZE + _TABLE[_patterns[br]][0][r % _BLOCK_SIZE]];
        int w = _depth[x] < _depth[y] ? x : y;
        if (bl + 1 < br) {
            auto [d, i] = _st.prod(bl + 1, br);
            if (_depth[w] > d) w = _euler[i];
        }
        return w == _num_nodes ? -1 : w;
    }

    // Returns the distance between nodes `u` and `v`.
    // If `u` and `v` are disconnected, returns `-1`.
    // Requires `0 <= u < num_nodes`.
    // Requires `0 <= v < num_nodes`.
    int dist(int u, int v) const {
        int w = lca(u, v);
        if (w == -1) return -1;
        return _depth[u] + _depth[v] - _depth[w] * 2;
    }
};

}  // namespace kotone

#endif  // KOTONE_LCA_HPP
