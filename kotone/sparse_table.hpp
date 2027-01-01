#ifndef KOTONE_SPARSE_TABLE_HPP
#define KOTONE_SPARSE_TABLE_HPP 1

#include <vector>
#include <bit>
#include <cassert>

namespace kotone {

namespace internal {

// table[k][a] and table[k][b]; table[k][a] if single
struct st_lookup { int k, a, b; bool single; };

struct st_layout {
    template <typename T, typename F>
    static std::vector<std::vector<T>> build(const std::vector<T> &vec, F op) {
        int n = vec.size();
        std::vector<std::vector<T>> table(std::bit_width(vec.size()), vec);
        for (int k = 1; k < (int)table.size(); k++) {
            for (int i = 0; i + (1 << k) <= n; i++) {
                table[k][i] = op(table[k - 1][i], table[k - 1][i + (1 << (k - 1))]);
            }
        }
        return table;
    }
    static st_lookup locate(int l, int r) {
        int k = std::bit_width(unsigned(r - l)) - 1;
        return {k, l, r - (1 << k), false};
    }
};

struct st_disjoint_layout {
    template <typename T, typename F>
    static std::vector<std::vector<T>> build(const std::vector<T> &vec, F op) {
        int n = vec.size();
        std::vector<std::vector<T>> table(std::bit_width(vec.size()), vec);
        for (int k = 1; k < (int)table.size(); k++) {
            int w = 1 << k;
            for (int l = 0; l < n; l += w * 2) {
                int m = std::min(l + w, n), r = std::min(l + w * 2, n);
                for (int i = m - 2; i >= l; i--) table[k][i] = op(vec[i], table[k][i + 1]);
                for (int i = m + 1; i < r; i++) table[k][i] = op(table[k][i - 1], vec[i]);
            }
        }
        return table;
    }
    static st_lookup locate(int l, int r) {
        if (l + 1 == r) return {0, l, l, true};
        int k = std::bit_width(unsigned(l ^ (r - 1))) - 1;
        return {k, l, r - 1, false};
    }
};

template <typename layout, typename S, S (*op)(S, S), S (*e)()>
struct st_1d {
  private:
    std::vector<std::vector<S>> _table;
    int _size = 0;

  public:
    st_1d() {}

    // Constructs a sparse table for the given vector.
    st_1d(const std::vector<S> &vec) : _table(layout::build(vec, op)), _size(vec.size()) {}

    // Returns the product of the specified interval `[l, r)`.
    // If `l == r` and `e()` is provided, returns `e()`.
    // Requires `0 <= l <= r <= size` if `e()` is provided.
    // Otherwise, requires `0 <= l < r <= size`.
    S prod(int l, int r) const {
        if constexpr (!e) assert(0 <= l && l < r && r <= _size);
        else {
            assert(0 <= l && l <= r && r <= _size);
            if (l == r) return e();
        }
        auto [k, a, b, single] = layout::locate(l, r);
        return single ? _table[k][a] : op(_table[k][a], _table[k][b]);
    }
};

template <typename layout, typename S, S (*op)(S, S), S (*e)()>
struct st_2d {
  private:
    std::vector<std::vector<st_1d<layout, S, op, e>>> _table;
    int _h = 0, _w = 0;

  public:
    st_2d() {}

    // Constructs a 2D sparse table for the given matrix.
    // If `mat` is not empty, requires `mat[0].size() == mat[i].size()` for all `i`.
    st_2d(const std::vector<std::vector<S>> &mat) {
        if (mat.empty()) return;
        _h = mat.size(), _w = mat[0].size();
        for (int i = 0; i < _h; i++) assert(mat[0].size() == mat[i].size());
        auto merge = [](std::vector<S> a, const std::vector<S> &b) {
            for (int j = 0; j < (int)a.size(); j++) a[j] = op(a[j], b[j]);
            return a;
        };
        for (const auto &row : layout::build(mat, merge)) {
            _table.emplace_back(row.begin(), row.end());
        }
    }

    // Returns the product of the specified submatrix `[hl, hr) * [wl, wr)`.
    // If `hl == hr || wl == wr` and `e()` is provided, returns `e()`.
    // Requires `0 <= hl <= hr <= height` and `0 <= wl <= wr <= width` if `e()` is provided.
    // Otherwise, requires `0 <= hl < hr <= height` and `0 <= wl < wr <= width`.
    S prod(int hl, int hr, int wl, int wr) const {
        if constexpr (!e) {
            assert(0 <= hl && hl < hr && hr <= _h);
            assert(0 <= wl && wl < wr && wr <= _w);
        } else {
            assert(0 <= hl && hl <= hr && hr <= _h);
            assert(0 <= wl && wl <= wr && wr <= _w);
            if (hl == hr || wl == wr) return e();
        }
        auto [k, a, b, single] = layout::locate(hl, hr);
        S p = _table[k][a].prod(wl, wr);
        return single ? p : op(p, _table[k][b].prod(wl, wr));
    }
};

}  // namespace internal

// A static data structure for computing interval product of idempotent monoids.
template <typename S, S (*op)(S, S), S (*e)() = nullptr>
using sparse_table = internal::st_1d<internal::st_layout, S, op, e>;

// A static data structure for computing interval product of monoids.
// For idempotent monoids, consider using `sparse_table`.
template <typename S, S (*op)(S, S), S (*e)() = nullptr>
using disjoint_sparse_table = internal::st_1d<internal::st_disjoint_layout, S, op, e>;

// A static data structure for computing submatrix product of idempotent, commutative monoids.
template <typename S, S (*op)(S, S), S (*e)() = nullptr>
using sparse_table_2d = internal::st_2d<internal::st_layout, S, op, e>;

// A static data structure for computing submatrix product of commutative monoids.
// For idempotent monoids, consider using `sparse_table_2d`.
template <typename S, S (*op)(S, S), S (*e)() = nullptr>
using disjoint_sparse_table_2d = internal::st_2d<internal::st_disjoint_layout, S, op, e>;

}  // namespace kotone

#endif  // KOTONE_SPARSE_TABLE_HPP
