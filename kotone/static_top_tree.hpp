#ifndef KOTONE_STATIC_TOP_TREE_HPP
#define KOTONE_STATIC_TOP_TREE_HPP 1

#include <vector>
#include <span>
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
// If `REROOTING == true`, also supports queries on arbitrary roots.
// Requires default-constructible `Point` and `Path` with the following methods:
// - `Point Point::rake(Point p)`
// - `Path Point::add_vertex(Vertex x)`
// - `Path Path::compress(Path q)`
// - `Point Path::add_edge()`
//
// Reference: https://www.youtube.com/watch?v=T9Dxs5YLjRc&t=9212s
template <typename Vertex, typename Point, typename Path, bool REROOTING = false>
requires compatible_cluster<Vertex, Point, Path>
struct static_top_tree {
  private:
    using pair = std::pair<int, int>;
    enum Type { Comp, AddV, Rake, AddE };
    struct Node {
        Type t = Comp;
        int l = -1, r = -1, p = -1;
    };
    struct Children { std::vector<int> heavy, light, next; };

    std::vector<Node> _nodes;
    std::vector<int> _v_to_i;
    std::vector<Vertex> _vertices;
    std::vector<Point> _points;
    std::vector<Path> _paths, _rpaths;

    // Reference: https://codeforces.com/blog/entry/135239
    Children _init_children(const std::vector<std::pair<int, int>> &edges, int root) {
        int n = edges.size() + 1;
        _v_to_i.resize(n);
        std::vector<int> parent(n), deg(n);
        for (auto [u, v] : edges) {
            assert(0 <= u && u < n);
            assert(0 <= v && v < n);
            assert(u != v);
            parent[u] ^= v;
            parent[v] ^= u;
            deg[u]++;
            deg[v]++;
        }
        deg[root] = 0;
        Children c;
        c.heavy.assign(n, -1);
        c.light.assign(n, -1);
        c.next.assign(n, -1);
        std::vector<int> size(n, 1);
        for (int i = 0; i < n; i++) {
            for (int u = i; deg[u] == 1; u = parent[u]) {
                int p = parent[u];
                deg[u] = 0;
                deg[p]--;
                parent[p] ^= u;
                size[p] += size[u];
                int v = u;
                if (c.heavy[p] == -1 || size[u] > size[c.heavy[p]]) std::swap(v, c.heavy[p]);
                if (v != -1) c.next[v] = c.light[p], c.light[p] = v;
            }
        }
        return c;
    }

    template <Type t> int _add_node(int l, int r = -1) {
        int v = _nodes.size();
        _nodes.emplace_back(t, l, r);
        if (l != -1) _nodes[l].p = v;
        if (t != AddV && r != -1) _nodes[r].p = v;
        return v;
    }

    template <Type t> pair _merge(std::span<const pair> cs) {
        int n = cs.size();
        if (n == 1) return cs[0];
        int s = 0;
        for (int i = 0; i < n; i++) s += cs[i].second;
        for (int i = 0; i < n; i++) {
            if (s < cs[i].second) {
                auto [l, sl] = _merge<t>(cs.first(i));
                auto [r, sr] = _merge<t>(cs.subspan(i));
                return {_add_node<t>(l, r), sl + sr};
            }
            s -= cs[i].second * 2;
        }
        assert(false);
        return {};
    }

    pair _compress(const Children &c, int v) {
        std::vector<pair> cs;
        while (v != -1) cs.push_back(_add_vertex(c, v)), v = c.heavy[v];
        return _merge<Comp>(cs);
    }

    pair _add_vertex(const Children &c, int v) {
        auto [i, s] = _rake(c, v);
        return {_v_to_i[v] = _add_node<AddV>(i, v), s + 1};
    }

    pair _rake(const Children &c, int v) {
        std::vector<pair> cs;
        for (int u = c.light[v]; u != -1; u = c.next[u]) cs.push_back(_add_edge(c, u));
        if (cs.empty()) return {-1, 0};
        return _merge<Rake>(cs);
    }

    pair _add_edge(const Children &c, int v) {
        auto [i, s] = _compress(c, v);
        return {_add_node<AddE>(i), s};
    }

    void _update(int i) {
        Node &n = _nodes[i];
        if (n.t == Comp) {
            _paths[i] = _paths[n.l].compress(_paths[n.r]);
            if constexpr (REROOTING) _rpaths[i] = _rpaths[n.r].compress(_rpaths[n.l]);
        } else if (n.t == AddV) {
            _paths[i] = (n.l == -1 ? Point{} : _points[n.l]).add_vertex(_vertices[n.r]);
            if constexpr (REROOTING) _rpaths[i] = _paths[i];
        } else if (n.t == Rake) {
            _points[i] = _points[n.l].rake(_points[n.r]);
        } else {
            _points[i] = _paths[n.l].add_edge();
        }
    }

  public:
    static_top_tree() {}

    // Constructs a static top tree from the given undirected edges.
    // Requires `edges` to be a valid representation of an undirected nonempty tree.
    // Requires `edges.size() + 1 == vertices.size()`.
    // Requires `0 <= u, v < vertices.size()` and `u != v` for each edge `{u, v}`.
    // Requires `!vertices.empty()`.
    // Requires `0 <= root < vertices.size()`.
    static_top_tree(const std::vector<std::pair<int, int>> &edges, std::vector<Vertex> vertices, int root = 0) : _vertices(std::move(vertices)) {
        assert(edges.size() + 1 == _vertices.size());
        int n = _vertices.size();
        assert(0 <= root && root < n);
        Children c = _init_children(edges, root);
        _compress(c, root);
        int m = _nodes.size();
        _points.resize(m);
        _paths.resize(m);
        if constexpr (REROOTING) _rpaths.resize(m);
        for (int i = 0; i < m; i++) _update(i);
    }

    // Returns the number of vertices.
    int size() const noexcept { return _vertices.size(); }

    // Returns the point cluster evaluated at the root of the tree.
    Point get() const { return _paths.back().add_edge(); }

    // Returns the point cluster evaluated at `v` as the root.
    // Requires `0 <= v < size()`.
    // Requires `REROOTING == true`.
    Point get(int v) const {
        static_assert(REROOTING);
        assert(0 <= v && v < size());
        std::vector<int> stack;
        for (int i = _v_to_i[v]; i != -1; i = _nodes[i].p) stack.push_back(i);
        Path up{}, down{};
        Point side{};
        int u = -1;
        auto add_ends = [&](const Point &p) {
            return p.rake(up.add_edge()).rake(down.add_edge());
        };
        while (stack.size() > 1u) {
            const Node &n = _nodes[stack.back()];
            stack.pop_back();
            int c = stack.back();
            if (n.t == Comp) {
                if (c == n.l) down = _paths[n.r].compress(down);
                else up = _rpaths[n.l].compress(up);
            } else if (n.t == AddV) {
                side = add_ends(Point{});
                u = n.r;
            } else if (n.t == Rake) {
                side = side.rake(_points[c == n.l ? n.r : n.l]);
            } else {
                up = side.add_vertex(_vertices[u]);
                down = Path{};
            }
        }
        const Node &n = _nodes[stack[0]];
        Point p = add_ends(n.l == -1 ? Point{} : _points[n.l]);
        return p.add_vertex(_vertices[v]).add_edge();
    }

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
