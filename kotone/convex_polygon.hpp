#ifndef KOTONE_CONVEX_POLYGON_HPP
#define KOTONE_CONVEX_POLYGON_HPP 1

#include <kotone/geometry>
#include <kotone/golden_search>

namespace kotone {

namespace convex_polygon {

template <signed_number T> using polygon = std::vector<point<T>>;

// Returns whether `P` is a CCW representation of a strictly convex, nondegenerate polygon.
template <signed_number T> bool validate(const polygon<T> &P) {
    int n = P.size();
    if (n < 3) return false;
    auto wrap = [&](int i) { return i < n ? i : i - n; };
    auto upper = [](const point<T> &p) { return p.y() > T{} || (p.y() == T{} && p.x() > T{}); };
    bool revolved = false;
    for (int i = 0; i < n; i++) {
        point<T> el = P[wrap(i + 1)] - P[i], er = P[wrap(i + 2)] - P[wrap(i + 1)];
        if (el.cross(er) <= T{}) return false;
        if (!upper(el) && upper(er)) {
            if (revolved) return false;
            revolved = true;
        }
    }
    return revolved;
}

// If the point is inside the polygon, returns `1`; on the boundary, returns `0`; outside, returns `-1`.
// Requires `P` to be a CCW representation of a strictly convex, nondegenerate polygon.
// Reference: https://info.atcoder.jp/entry/algorithm_lectures/convex_polygon
template <signed_number T> int contains_point(const polygon<T> &P, const point<T> &p) {
    int n = P.size();
    if (P[0] == p) return 0;
    T s = (P[1] - P[0]).cross(p - P[0]);
    T t = (P[n - 1] - P[0]).cross(p - P[0]);
    if (s < T{} || t > T{}) return -1;
    if (s == T{} && (p - P[0]).dot(p - P[1]) <= T{}) return 0;
    if (t == T{} && (p - P[0]).dot(p - P[n - 1]) <= T{}) return 0;
    int l = 1, r = n - 1;
    while (l + 1 < r) {
        int m = (l + r) / 2;
        if ((P[m] - P[0]).cross(p - P[0]) >= T{}) l = m;
        else r = m;
    }
    T c = (P[r] - P[l]).cross(p - P[l]);
    return c > T{} ? 1 : c == T{} ? 0 : -1;
}

// Returns a pair of indices `{i, j}` of the vertices on the two tangents to the polygon at the exterior point.
// If multiple such vertices exist, selects the vertices closest to the point.
// Guarantees the visible vertices are those from `P[j]` to `P[i]` in CCW order.
// Requires `P` to be a CCW representation of a strictly convex, nondegenerate polygon.
// Requires `p` to be outside the polygon.
// Reference: https://info.atcoder.jp/entry/algorithm_lectures/convex_polygon
template <signed_number T> std::pair<int, int> tangents(const polygon<T> &P, const point<T> &p) {
    int n = P.size();
    auto comp = [&](int i, int j) { return (P[i] - p).cross(P[j] - p) > T{}; };
    auto [i, j] = periodic_min_max_comp(n, comp);
    int ni = i > 0 ? i - 1 : n - 1;
    int nj = j + 1 < n ? j + 1 : 0;
    if ((P[i] - p).cross(P[ni] - p) == T{}) i = ni;
    if ((P[j] - p).cross(P[nj] - p) == T{}) j = nj;
    return {i, j};
}

// Returns `i` such that `P[i], P[(i+1)%P.size()]` is the closest edge to the exterior point.
// If the closest point is a vertex, selects any of its two edges.
// Optionally, parameters `l, r` specify the interval of visible vertices `[l, r)`.
// Requires `P` to be a CCW representation of a strictly convex, nondegenerate polygon.
// Requires `p` to be outside the polygon.
// Requires `l == r == -1` or `0 <= l && l+1 < r <= P.size() * 2`.
// Reference: https://info.atcoder.jp/entry/algorithm_lectures/convex_polygon
template <signed_number T> int closest_edge(const polygon<T> &P, const point<T> &p, int l = -1, int r = -1) {
    int n = P.size();
    auto wrap = [&](int i) { return i < n ? i : i - n; };
    if (l == -1) {
        std::tie(r, l) = tangents(P, p);
        r++;
        if (r <= l) r += n;
    }
    int low = l, high = r - 1;
    while (low < high) {
        int mid = (low + high) / 2, k = wrap(mid);
        if ((P[wrap(k + 1)] - P[k]).dot(p - P[k]) > T{}) low = mid + 1;
        else high = mid;
    }
    return wrap(std::max(low - 1, l));
}

// Returns a pair of indices `{i, j}` of the vertices with the maximum distance.
// If multiple such vertices exist, selects any of them.
// Requires `P` to be a CCW representation of a strictly convex, nondegenerate polygon.
// Reference: https://info.atcoder.jp/entry/algorithm_lectures/convex_polygon
template <signed_number T> std::pair<int, int> diameter(const polygon<T> &P) {
    int n = P.size();
    auto wrap = [&](int i) { return i < n ? i : i - n; };
    T b = -1;
    int bi = -1, bj = -1;
    auto check = [&](int i, int j) {
        T d = (P[i] - P[j]).norm_squared();
        if (b < d) b = d, bi = i, bj = j;
    };
    polygon<T> edges(n);
    for (int i = 0; i < n; i++) edges[i] = P[wrap(i + 1)] - P[i];
    for (int i = 0, j = 1; i < n; i++) {
        while (edges[i].cross(edges[j]) > T{}) j = wrap(j + 1);
        check(i, j);
        check(wrap(i + 1), j);
        if (edges[i].cross(edges[j]) == T{}) {
            j = wrap(j + 1);
            check(i, j);
            check(wrap(i + 1), j);
        }
    }
    return {bi, bj};
}

}  // namespace convex_polygon

}  // namespace kotone

#endif  // KOTONE_CONVEX_POLYGON_HPP
