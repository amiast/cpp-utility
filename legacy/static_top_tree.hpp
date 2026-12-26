#ifndef KOTONE_STATIC_TOP_TREE_HPP
#define KOTONE_STATIC_TOP_TREE_HPP 1

#include <vector>
#include <cassert>

namespace kotone {

// Specifies the required methods for clusters of a top tree.
template <typename Vertex, typename Point, typename Path>
concept compatible_cluster = requires(const Vertex &x, const Point &p, const Path &q) {
    Point{};
    Path{};
    { p.rake(p) }       -> std::same_as<Point>;
    { p.add_vertex(x) } -> std::same_as<Path>;
    { q.compress(q) }   -> std::same_as<Path>;
    { q.add_edge() }    -> std::same_as<Point>;
};

// A static top tree for managing dynamic programming on tree with updates.
// Requires default-constructible `Point` and `Path` with the following methods:
// - `Point Point::rake(Point p)`
// - `Path Point::add_vertex(Vertex x)`
// - `Path Path::compress(Path q)`
// - `Point Path::add_edge()`
//
// Reference: https://www.youtube.com/watch?v=T9Dxs5YLjRc&t=9212s
template <typename Vertex, typename Point, typename Path>
requires compatible_cluster<Vertex, Point, Path>
struct static_top_tree {
  private:
    using pair = std::pair<int, int>;
    enum Type { Comp, AddV, Rake, AddE };
    struct Node {
        Type t = Comp;
        int l = -1, r = -1, p = -1;
    };

    std::vector<std::vector<int>> _tree;
    std::vector<Node> _nodes;
    std::vector<int> _v_to_i;
    std::vector<Vertex> _vertices;
    std::vector<Point> _points;
    std::vector<Path> _paths;

    template <Type t> int _add_node(int l, int r = -1) {
        int v = _nodes.size();
        _nodes.emplace_back(t, l, r);
        if (l != -1) _nodes[l].p = v;
        if (t != AddV && r != -1) _nodes[r].p = v;
        return v;
    }

    template <Type t> pair _merge(const std::vector<pair> &cs) {
        int n = cs.size();
        if (n == 1) return cs[0];
        int s = 0;
        for (int i = 0; i < n; i++) s += cs[i].second;
        for (int i = 0; i < n; i++) {
            if (s < cs[i].second) {
                auto [l, sl] = _merge<t>({cs.begin(), cs.begin() + i});
                auto [r, sr] = _merge<t>({cs.begin() + i, cs.end()});
                return {_add_node<t>(l, r), sl + sr};
            }
            s -= cs[i].second * 2;
        }
        assert(false);
        return {};
    }

    pair _compress(int v) {
        std::vector<pair> cs{_add_vertex(v)};
        while (_tree[v].size()) cs.emplace_back(_add_vertex(v = _tree[v][0]));
        return _merge<Comp>(cs);
    }

    pair _add_vertex(int v) {
        auto [i, s] = _rake(v);
        return {_v_to_i[v] = _add_node<AddV>(i, v), s + 1};
    }

    pair _rake(int v) {
        std::vector<pair> cs;
        for (int i = 1, n = _tree[v].size(); i < n; i++) {
            cs.emplace_back(_add_edge(_tree[v][i]));
        }
        if (cs.empty()) return {-1, 0};
        return _merge<Rake>(cs);
    }

    pair _add_edge(int v) {
        auto [i, s] = _compress(v);
        return {_add_node<AddE>(i), s};
    }

    void _update(int i) {
        Node &n = _nodes[i];
        if (n.t == Comp) _paths[i] = _paths[n.l].compress(_paths[n.r]);
        if (n.t == AddV) _paths[i] = (n.l == -1 ? Point{} : _points[n.l]).add_vertex(_vertices[n.r]);
        if (n.t == Rake) _points[i] = _points[n.l].rake(_points[n.r]);
        if (n.t == AddE) _points[i] = _paths[n.l].add_edge();
    }

  public:
    static_top_tree() {}

    // Constructs a static top tree from the given undirected edges.
    // Requires `edges` to be a valid representation of an undirected nonempty tree.
    // Requires `edges.size() + 1 == vertices.size()`.
    // Requires `0 <= u, v < vertices.size()` for each edge `{u, v}`.
    // Requires `!vertices.empty()`.
    // Requires `0 <= root < vertices.size()`.
    static_top_tree(const std::vector<std::pair<int, int>> &edges, std::vector<Vertex> vertices, int root = 0) : _vertices(std::move(vertices)) {
        assert(edges.size() + 1 == _vertices.size());
        int n = _vertices.size();
        assert(0 <= root && root < n);
        _tree.resize(n);
        _v_to_i.resize(n);
        for (auto [u, v] : edges) {
            assert(0 <= u && u < n);
            assert(0 <= v && v < n);
            _tree[u].push_back(v);
            _tree[v].push_back(u);
        }
        auto go = [&](auto &&go, int u) -> int {
            int s = 1, b = 0;
            for (int &v : _tree[u]) {
                std::erase(_tree[v], u);
                int r = go(go, v);
                s += r;
                if (r > b) std::swap(v, _tree[u][0]), b = r;
            }
            return s;
        };
        go(go, root);
        _compress(root);
        int m = _nodes.size();
        _paths.resize(m);
        _points.resize(m);
        for (int i = 0; i < m; i++) _update(i);
    }

    // Returns the number of vertices.
    int size() const noexcept { return _vertices.size(); }

    // Returns the point cluster evaluated at the root of the tree.
    Point get() const { return _paths.back().add_edge(); }

    // Updates the associated value of vertex `v`.
    // Requires `0 <= v < size()`.
    void set(int v, Vertex val) {
        assert(0 <= v && v < size());
        _vertices[v] = val;
        int i = _v_to_i[v];
        while (i != -1) {
            _update(i);
            i = _nodes[i].p;
        }
    }
};

}  // namespace kotone

#endif  // KOTONE_STATIC_TOP_TREE_HPP
