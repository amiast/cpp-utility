#ifndef KOTONE_FORMAL_POWER_SERIES_HPP
#define KOTONE_FORMAL_POWER_SERIES_HPP 1

#include <vector>
#include <algorithm>
#include <bit>
#include <cassert>
#include <atcoder/convolution>
#include <kotone/internal_type_traits>

namespace kotone {

// A formal power series (`fps`) inherited from `vector<mint>` that supports various operations.
template <compatible_modint mint, bool using_ntt = true> struct formal_power_series : std::vector<mint> {
    using fps = formal_power_series;
    using std::vector<mint>::vector;
    using std::vector<mint>::operator=;

  private:
    // Extends `h = 1/f` to `s` terms.
    // Requires `!h.empty() && s <= h.size() * 2 && s <= f.size()`.
    // If `using_ntt == true`, requires `mint::mod() - 1` to be a multiple of `bit_ceil(s)`.
    static void _extend_inverse(const fps &f, fps &h, int s) {
        int p = h.size();
        if (p >= s) return;
        if constexpr (using_ntt) if (s - p > 60) {
            int z = std::bit_ceil(unsigned(s));
            assert((mint::mod() - 1) % z == 0);
            std::vector<mint> a(f.begin(), f.begin() + s), b(h.begin(), h.end());
            a.resize(z);
            b.resize(z);
            atcoder::internal::butterfly(a);
            atcoder::internal::butterfly(b);
            for (int i = 0; i < z; i++) a[i] *= b[i];
            atcoder::internal::butterfly_inv(a);
            mint inv_z = mint(z).inv();
            std::vector<mint> err(z);
            for (int i = p; i < s; i++) err[i - p] = a[i] * inv_z;
            atcoder::internal::butterfly(err);
            for (int i = 0; i < z; i++) err[i] *= b[i];
            atcoder::internal::butterfly_inv(err);
            for (int i = 0; i < s - p; i++) h.push_back(-err[i] * inv_z);
            return;
        }
        fps err = middle_product({f.begin() + 1, f.begin() + s}, {h.rbegin(), h.rend()});
        err *= {h.begin(), h.begin() + s - p};
        for (int i = 0; i < s - p; i++) h.push_back(-err[i]);
    }

    // Returns `f * g` modulo `x^z-1`.
    // Requires `z` to be a power of `2` and `mint::mod() - 1` to be a multiple of `z`.
    static std::vector<mint> _convolve_cyclic(const std::vector<mint> &f, const std::vector<mint> &g, int z) {
        auto transform = [z](const std::vector<mint> &vec) {
            std::vector<mint> result(z);
            for (std::size_t i = 0; i < vec.size(); i++) result[i & (z - 1)] += vec[i];
            atcoder::internal::butterfly(result);
            return result;
        };
        std::vector<mint> s = transform(f);
        if (&f == &g) for (mint &x : s) x *= x;
        else {
            std::vector<mint> t = transform(g);
            for (int i = 0; i < z; i++) s[i] *= t[i];
        }
        atcoder::internal::butterfly_inv(s);
        mint inv_z = mint(z).inv();
        for (mint &x : s) x *= inv_z;
        return s;
    }

  public:
    // Adds `other` to `*this`.
    fps& operator+=(const fps &other) {
        if (this->size() < other.size()) this->resize(other.size());
        for (std::size_t i = 0; i < other.size(); i++) (*this)[i] += other[i];
        return *this;
    }

    // Subtracts `other` from `*this`.
    fps& operator-=(const fps &other) {
        if (this->size() < other.size()) this->resize(other.size());
        for (std::size_t i = 0; i < other.size(); i++) (*this)[i] -= other[i];
        return *this;
    }

    // Multiplies `*this` by `other`.
    fps& operator*=(const fps &other) {
        if (this->empty() || other.empty()) this->clear();
        else if constexpr (using_ntt) *this = atcoder::convolution(*this, other);
        else {
            fps result(this->size() + other.size() - 1);
            for (std::size_t i = 0; i < this->size(); i++) {
                for (std::size_t j = 0; j < other.size(); j++) {
                    result[i + j] += (*this)[i] * other[j];
                }
            }
            *this = result;
        }
        return *this;
    }

    // Multiplies each coefficient by `m`.
    fps& operator*=(const mint &m) { for (mint &c : *this) c *= m; return *this; }
    // Divides each coefficient by `m`.
    // Requires `m != 0`.
    fps& operator/=(const mint &m) { assert(m != 0); for (mint &c : *this) c /= m; return *this; }

    // Returns a copy of `*this`.
    fps operator+() const { return *this; }
    // Returns a copy of negated `*this`.
    fps operator-() const { return fps{} - *this; }

    // Returns `*this` evaluated at `m`.
    mint operator()(const mint &m) const {
        mint result = 0;
        for (std::size_t i = this->size(); i--;) {
            result *= m;
            result += (*this)[i];
        }
        return result;
    }

    // Strips trailing `0`'s.
    void strip() { while (this->size() && this->back() == 0) this->pop_back(); }

    // Divides `*this` by `other` and assigns the quotient to `*this`.
    // Requires `other` to contain nonzero coefficients.
    fps& operator/=(const fps &other) {
        fps denom(other.begin(), other.end());
        denom.strip();
        assert(!denom.empty());
        fps num(this->begin(), this->end());
        num.strip();
        int n = num.size(), m = denom.size();
        if (n < m) {
            this->clear();
            return *this;
        }
        std::reverse(denom.begin(), denom.end());
        *this = fps{num.rbegin(), num.rbegin() + n - m + 1} * inverse(denom, n - m + 1);
        this->resize(n - m + 1);
        std::reverse(this->begin(), this->end());
        return *this;
    }

    // Divides `*this` by `other` and assigns the remainder to `*this`.
    // Requires `other` to contain nonzero coefficients.
    fps& operator%=(const fps &other) {
        return *this = divmod(*this, other).second;
    }

    // Returns a `vector` containing the results of evaluating `*this` at each point in `vec`.
    std::vector<mint> eval(const std::vector<mint> &vec) const {
        return eval_product_tree(*this, product_tree(vec), vec.size());
    }

    // Returns the sum of `a` and `b`.
    friend fps operator+(const fps &a, const fps &b) { fps c = a; return c += b; }
    // Returns the difference of `a` and `b`.
    friend fps operator-(const fps &a, const fps &b) { fps c = a; return c -= b; }
    // Returns the product of `a` and `b`.
    friend fps operator*(const fps &a, const fps &b) { fps c = a; return c *= b; }
    // Returns `a` with its coefficients multiplied by `b`.
    friend fps operator*(const fps &a, const mint &b) { fps c = a; return c *= b; }
    // Returns `b` with its coefficients multiplied by `a`.
    friend fps operator*(const mint &a, const fps &b) { return b * a; }
    // Returns `a` with its coefficients divided by `b`.
    // Requires `b != 0`.
    friend fps operator/(const fps &a, const mint &b) { assert(b != 0); fps c = a; return c /= b; }
    // Returns the quotient of `a` and `b`.
    // Requires `b` to contain nonzero coefficients.
    friend fps operator/(const fps &a, const fps &b) { fps c = a; return c /= b; }
    // Returns the remainder of `a` and `b`.
    // Requires `b` to contain nonzero coefficients.
    friend fps operator%(const fps &a, const fps &b) { fps c = a; return c %= b; }

    // Returns the middle product `h` of `f` and `g` such that `h[i] = sum(f[i + j] * g[j])`.
    // If `g` is empty, returns an empty vector.
    // Requires `f.size() >= g.size()`.
    // If `using_ntt == true`, requires `mint::mod() - 1` to be a multiple of `bit_ceil(f.size())`.
    // Reference: https://maspypy.com/fps-composition-and-compositional-inverse-part-2
    static fps middle_product(const fps &f, const fps &g) {
        assert(f.size() >= g.size());
        if (g.empty()) return {};
        int n = f.size(), m = g.size();
        fps result(n - m + 1);
        if constexpr (using_ntt) if (std::min(m, n - m + 1) > 60) {
            int z = std::bit_ceil(unsigned(n));
            assert((mint::mod() - 1) % z == 0);
            std::vector<mint> s = _convolve_cyclic(f, {g.rbegin(), g.rend()}, z);
            for (int i = 0; i <= n - m; i++) result[i] = s[m - 1 + i];
            return result;
        }
        for (int i = 0; i <= n - m; i++) {
            for (int j = 0; j < m; j++) {
                result[i] += f[i + j] * g[j];
            }
        }
        return result;
    }

    // Returns the inverse of `f` up to the first `n` coefficients.
    // Requires `!f.empty()`.
    // Requires `f[0] != 0`.
    // Requires `n >= 0`.
    static fps inverse(const fps &f, int n) {
        assert(!f.empty());
        assert(f[0] != 0);
        assert(n >= 0);
        if (n == 0) return {};
        fps g = f, h{f[0].inv()};
        g.resize(n);
        h.reserve(n);
        while ((int)h.size() < n) _extend_inverse(g, h, std::min<int>(h.size() * 2, n));
        return h;
    }

    // Returns a `pair` containing the quotient and remainder of `f` and `g`.
    // Requires `g` to contain nonzero coefficients.
    static std::pair<fps, fps> divmod(const fps &f, const fps &g) {
        fps denom(g.begin(), g.end());
        denom.strip();
        assert(!denom.empty());
        fps num(f.begin(), f.end());
        num.strip();
        int n = num.size(), m = denom.size();
        if (n < m) return {{}, f};
        std::reverse(denom.begin(), denom.end());
        std::reverse(num.begin(), num.end());
        fps quo = fps{num.begin(), num.begin() + n - m + 1} * inverse(denom, n - m + 1);
        quo.resize(n - m + 1);
        std::reverse(quo.begin(), quo.end());
        std::reverse(num.begin(), num.end());
        fps rem;
        if constexpr (using_ntt) {
            int z = std::bit_ceil(unsigned(m - 1));
            std::vector<mint> prod = _convolve_cyclic(quo, g, z);
            rem.resize(z);
            for (int i = 0; i < n; i++) rem[i & (z - 1)] += num[i];
            for (int i = 0; i < z; i++) rem[i] -= prod[i];
        } else {
            rem = num - quo * g;
        }
        rem.resize(m - 1);
        return {std::move(quo), std::move(rem)};
    }

    // Returns the derivative of `f`.
    // Returns an empty vector if `f` is empty.
    static fps derivative(const fps &f) {
        if (f.empty()) return {};
        fps result(f.begin() + 1, f.end());
        for (std::size_t i = 0; i < result.size(); i++) result[i] *= i + 1;
        return result;
    }

    // Returns the integral of `f`.
    // Sets the `0`-th coefficent of the integral as `0`.
    // If `f` is empty, returns an empty vector.
    static fps integral(const fps &f) {
        if (f.empty()) return {};
        int len = f.size();
        fps result(len + 1);
        result[1] = 1;
        for (int i = 2, p = mint::mod(); i <= len; i++) {
            result[i] = p / i * -result[p % i];
        }
        for (int i = 0; i < len; i++) result[i + 1] *= f[i];
        return result;
    }

    // Returns the logarithm of `f` up to the first `n` coefficients.
    // Requires `!f.empty()`.
    // Requires `f[0] == 1`.
    // Requires `n >= 0`.
    static fps logarithm(const fps &f, int n) {
        assert(!f.empty());
        assert(f[0] == 1);
        assert(n >= 0);
        if (n == 0) return {};
        fps prod;
        if (int len = f.size(); len <= n) prod = derivative(f);
        else prod = derivative({f.begin(), f.begin() + n});
        prod *= inverse(f, n - 1);
        prod.resize(n - 1);
        fps result = integral(prod);
        result.resize(n);
        return result;
    }

    // Returns the exponential of `f` up to the first `n` coefficients.
    // Requires `f.empty() || f[0] == 0`.
    // Requires `n >= 0`.
    static fps exponential(const fps &f, int n) {
        assert(f.empty() || f[0] == 0);
        assert(n >= 0);
        if (n == 0) return {};
        fps result{1};
        if (f.empty()) {
            result.resize(n);
            return result;
        }
        result.reserve(n);
        fps g = f, h{1};
        h.reserve(n / 2);
        g.resize(n);
        fps df = derivative(g);
        std::vector<mint> rec(n, 1);
        for (int i = 2, p = mint::mod(); i < n; i++) {
            rec[i] = p / i * -rec[p % i];
        }
        int m = 1;
        while (m < n) {
            int k = m;
            m = std::min(m * 2, n);
            _extend_inverse(result, h, m - k);
            fps e = middle_product({df.begin(), df.begin() + m - 1}, {result.rbegin(), result.rend()});
            e *= {h.begin(), h.begin() + m - k};
            e.resize(m - k);
            for (int i = 0; i < m - k; i++) e[i] *= rec[k + i];
            e *= {result.begin(), result.begin() + m - k};
            result.insert(result.end(), e.begin(), e.begin() + m - k);
        }
        return result;
    }

    // Returns `f` raised to the specified `pow` up to the first `n` coefficients.
    // If `pow == 0`, the resulting `fps` is equivalent to `1`.
    // If `pow > 0 && f.empty()`, the resulting `fps` is equivalent to `0`.
    // Requires `pow >= 0`.
    // Requires `n >= 0`.
    static fps power(const fps &f, int64_t pow, int n) {
        assert(pow >= 0);
        assert(n >= 0);
        if (n == 0) return {};
        if (pow == 0) {
            fps result(n);
            result[0] = 1;
            return result;
        }
        int d = -1;
        {
            int64_t len = f.size();
            int64_t q = (n - 1) / pow + 1;
            if (q > len) q = len;
            for (int i = 0; i < q; i++) {
                if (f[i] == 0) continue;
                d = i;
                break;
            }
            if (d == -1) return fps(n);
        }
        int shift = d * pow;
        int len = f.size() - d;
        if (len > n - shift) len = n - shift;
        fps g(f.begin() + d, f.begin() + d + len);
        mint acc = g[0].pow(pow);
        g = logarithm(g / g[0], n - shift) * pow;
        g = exponential(g, n - shift) * acc;
        fps result(n);
        for (int i = 0; i + shift < n; i++) result[i + shift] = g[i];
        return result;
    }

    // Returns the square root of `f` up to the first `n` coefficients.
    // If multiple solutions exist, returns any of them.
    // If no solution exists, returns an empty vector.
    // Requires `n >= 0`.
    static fps square_root(const fps &f, int n) {
        assert(n >= 0);
        int len = f.size(), d = 0;
        while (d < len && f[d] == 0) d++;
        if (n == 0 || d == len || d >= n) return fps(n);
        if (d % 2 == 1) return {};
        fps g{1};
        {
            int p = mint::mod();
            mint a = 1;
            while ((a * a - f[d]).pow((p - 1) / 2) == 1) a++;
            mint sq = a * a - f[d], y = 0, b = 1;
            for (int e = p / 2 + 1; e > 0; e /= 2) {
                if (e & 1) std::tie(g[0], y) = std::pair{g[0] * a + y * b * sq, g[0] * b + y * a};
                std::tie(a, b) = std::pair{a * a + b * b * sq, a * b * 2};
            }
        }
        if (g[0] * g[0] != f[d]) return {};
        int s = n - d / 2;
        fps h{g[0].inv()}, a(f.begin() + d, f.begin() + std::min(s + d, len));
        a.resize(s);
        g.reserve(n);
        h.reserve(s / 2);
        int m = 1;
        mint half = mint(2).inv();
        while (m < s) {
            int k = m;
            m = std::min(k * 2, s);
            _extend_inverse(g, h, m - k);
            fps diff(m - k);
            if constexpr (using_ntt) {
                std::vector<mint> sq = _convolve_cyclic(g, g, k);
                for (int i = 0; i < m - k; i++) diff[i] = a[k + i] - (sq[i] - a[i]);
            } else {
                fps sq = g * g;
                sq.resize(m);
                for (int i = 0; i < m - k; i++) diff[i] = a[k + i] - sq[k + i];
            }
            diff *= {h.begin(), h.begin() + m - k};
            for (int i = 0; i < m - k; i++) g.push_back(diff[i] * half);
        }
        g.insert(g.begin(), d / 2, 0);
        return g;
    }

    // Computes the coefficient of the term with the specified degree `k` in the rational function.
    // Requires `!denominator.empty() && denominator[0] != 0`.
    // Requires `k >= 0`.
    // Reference: https://info.atcoder.jp/entry/algorithm_lectures/linearly_recurrent_sequence_kth_term
    static mint bostan_mori(fps numerator, fps denominator, int64_t k) {
        assert(!denominator.empty() && denominator[0] != 0);
        assert(k >= 0);
        if (numerator.empty()) return 0;
        while (k) {
            fps denom_neg = denominator;
            for (std::size_t i = 1; i < denom_neg.size(); i += 2) {
                denom_neg[i] = -denom_neg[i];
            }
            numerator *= denom_neg;
            denominator *= denom_neg;
            fps new_num, new_denom;
            new_num.reserve((numerator.size() + 1) >> 1);
            new_denom.reserve((denominator.size() + 1) >> 1);
            for (std::size_t i = k & 1; i < numerator.size(); i += 2) new_num.push_back(numerator[i]);
            for (std::size_t i = 0; i < denominator.size(); i += 2) new_denom.push_back(denominator[i]);
            numerator = new_num;
            denominator = new_denom;
            k >>= 1;
        }
        return numerator.empty() ? 0 : numerator[0] / denominator[0];
    }

    // Computes term `a[k]` of a homogeneous linear recurrence `a` of order `n`.
    // More specifically, `recurrence` specifies coefficients `c` in the relation
    // `a[i] = c[0] * a[i - 1] + ... + c[n - 1] * a[i - n]`.
    // Returns `0` if `recurrence` and `init` are empty.
    // Requires `recurrence.size() == init.size()`.
    // Requires `k >= 0`.
    static mint solve_recurrence(const fps &recurrence, const fps &init, int64_t k) {
        assert(recurrence.size() == init.size());
        assert(k >= 0);
        int n = recurrence.size();
        if (n == 0) return 0;
        if (k < n) return init[k];
        fps denominator(n + 1, 1);
        for (int i = 0; i < n; i++) denominator[i + 1] = -recurrence[i];
        fps numerator = denominator * init;
        numerator.resize(n);
        return bostan_mori(numerator, denominator, k);
    }

    // Returns a tree for the subproducts of `{1, -points[i]}`.
    static std::vector<fps> product_tree(const std::vector<mint> &points) {
        int m = points.size(), len = std::bit_ceil(unsigned(m));
        std::vector<fps> nodes(len * 2);
        for (int i = 0; i < m; i++) nodes[i + len] = {1, -points[i]};
        for (int i = m; i < len; i++) nodes[i + len] = {1};
        for (int i = len - 1; i > 0; i--) nodes[i] = nodes[i * 2] * nodes[i * 2 + 1];
        return nodes;
    }

    // Evaluates `f` at the `m` points used to build product tree `nodes`.
    // Requires `nodes` to be a valid product tree.
    static std::vector<mint> eval_product_tree(const fps &f, const std::vector<fps> &nodes, int m) {
        std::vector<mint> result(m);
        if (m == 0 || f.empty()) return result;
        int len = nodes.size() / 2;
        auto solve = [&](this auto &&solve, int i, const fps &poly) {
            if (i >= len) {
                result[i - len] = poly[0];
                return;
            }
            solve(i * 2, middle_product(poly, nodes[i * 2 + 1]));
            if (nodes[i * 2 + 1].size() > 1u) solve(i * 2 + 1, middle_product(poly, nodes[i * 2]));
        };
        fps poly = f;
        poly.resize(f.size() + m - 1);
        solve(1, middle_product(poly, inverse(nodes[1], f.size())));
        return result;
    }

    // Given a vector of pairs `{x_i, y_i}`, returns `f` such that `f(x_i) == y_i` for all `i`.
    // Requires `vec` to contain distinct `x_i`'s.
    static fps interpolate(const std::vector<std::pair<mint, mint>> &vec) {
        int m = vec.size();
        if (m == 0) return {};
        std::vector<mint> xs(m);
        for (int i = 0; i < m; i++) xs[i] = vec[i].first;
        std::vector<fps> nodes = product_tree(xs);
        int len = nodes.size() / 2;
        fps root(nodes[1].rbegin(), nodes[1].rend());
        std::vector<mint> denom = eval_product_tree(derivative(root), nodes, m);
        auto solve = [&](this auto &&solve, int i) -> fps {
            if (i >= len) {
                if (i >= len + m) return {};
                assert(denom[i - len] != 0);
                return {vec[i - len].second / denom[i - len]};
            }
            fps left(nodes[i * 2].rbegin(), nodes[i * 2].rend());
            fps right(nodes[i * 2 + 1].rbegin(), nodes[i * 2 + 1].rend());
            return solve(i * 2) * right + solve(i * 2 + 1) * left;
        };
        return solve(1);
    }

    // Given `f(x)`, returns `f(y)` where `y == x + offset`.
    static fps taylor_shift(const fps &f, mint offset) {
        int len = f.size();
        fps result(len, 1), p(len), q(len);
        for (int i = 2, p = mint::mod(); i < len; i++) {
            result[i] = p / i * -result[p % i];
        }
        for (int i = 1; i < len; i++) result[i] *= result[i - 1];
        mint acc = 1;
        for (int i = 0; i < len; i++) {
            p[len - 1 - i] = f[i] * acc;
            acc *= i + 1;
        }
        acc = 1;
        for (int i = 0; i < len; i++) {
            q[i] = result[i] * acc;
            acc *= offset;
        }
        fps r = p * q;
        for (int i = 0; i < len; i++) result[i] *= r[len - 1 - i];
        return result;
    }

    // Returns the composition `f(g(x))` up to the first `n` coefficients.
    // Requires `g.empty() || g[0] == 0`.
    // Requires `n >= 0`.
    // Reference: https://maspypy.com/fps-composition-and-compositional-inverse-part-2
    static fps composition(fps f, fps g, int n) {
        assert(g.empty() || g[0] == 0);
        assert(n >= 0);
        if (n == 0) return {};
        int z = std::bit_ceil(unsigned(n));
        f.resize(z);
        g.resize(z);
        fps denom = -g;
        denom.resize(z * 2);
        auto go = [&](this auto &&go, const fps &denom, int zx, int zy) -> fps {
            if (zx == 1) {
                fps result(zy * 2);
                std::reverse(f.begin(), f.end());
                for (int i = 0; i < zy; i++) result[i * 2] = f[i];
                return result;
            }
            fps denom_neg = denom, new_denom(z * 2);
            for (int i = 1; i < z * 2; i += 2) denom_neg[i] = -denom_neg[i];
            {
                fps denom_prod = denom * denom_neg;
                denom_prod.resize(z * 4);
                for (int i = 0; i < z * 2; i++) denom_prod[z * 2 + i] += denom[i] + denom_neg[i];
                for (int j = 0; j < zy * 2; j++) for (int i = 0; i * 2 < zx; i++) {
                    new_denom[zx * j + i] = denom_prod[zx * 2 * j + i * 2];
                }
            }
            fps sub = go(new_denom, zx / 2, zy * 2), spread(z * 4);
            for (int j = 0; j < zy * 2; j++) for (int i = 0; i * 2 < zx; i++) {
                spread[zx * j * 2 + i * 2 + 1] += sub[zx * j + i];
            }
            fps result(z * 2);
            for (int i = 0; i < z * 2; i++) result[i] += spread[z * 2 + i];
            spread.pop_back();
            result += middle_product(spread, denom_neg);
            return result;
        };
        fps result = go(denom, z, 1);
        return {result.rbegin() + z, result.rbegin() + z + n};
    }

    // Returns power projection `g` of `f` such that `g[k] == (power(f, k, f.size()))[f.size() - 1]`.
    // If `f` is empty, returns an empty vector.
    // Requires `f.empty() || f[0] == 0`.
    // Reference: https://atcoder.jp/contests/abc387/editorial/11727
    static fps power_projection(const fps &f) {
        assert(f.empty() || f[0] == 0);
        if (f.empty()) return {};
        int n = f.size(), z = std::bit_ceil(unsigned(n));
        fps num(z * 2), denom = -f;
        num[z - n] = 1;
        denom.resize(z * 2);
        for (int zx = z, zy = 1; zx > 1; zx /= 2, zy *= 2) {
            fps denom_neg = denom;
            for (int i = 1; i < z * 2; i += 2) denom_neg[i] = -denom_neg[i];
            fps num_prod = num * denom_neg;
            fps denom_prod = denom * denom_neg;
            num_prod.resize(z * 4);
            denom_prod.resize(z * 4);
            for (int i = 0; i < z * 2; i++) num_prod[z * 2 + i] += num[i];
            for (int i = 0; i < z * 2; i++) denom_prod[z * 2 + i] += denom[i] + denom_neg[i];
            num.assign(z * 2, 0);
            denom.assign(z * 2, 0);
            for (int j = 0; j < zy * 2; j++) for (int i = 0; i * 2 < zx; i++) {
                num[zx * j + i] = num_prod[zx * j * 2 + i * 2 + 1];
                denom[zx * j + i] = denom_prod[zx * j * 2 + i * 2];
            }
        }
        fps result(n);
        for (int k = 0; k < n; k++) result[k] = num[(z - 1 - k) * 2];
        return result;
    }

    // Returns compositional inverse `g` of `f` such that `f(g(x)) == x` up to the first `n` coefficients.
    // Requires `f.size() >= 2 && f[0] == 0 && f[1] != 0`.
    // Requires `n >= 0`.
    // Reference: https://atcoder.jp/contests/abc387/editorial/11727
    static fps compositional_inverse(fps f, int n) {
        assert(f.size() >= 2u);
        assert(f[0] == 0);
        assert(f[1] != 0);
        assert(n >= 0);
        if (n <= 1) return fps(n);
        f.resize(n);
        mint inv = f[1].inv();
        for (mint &c : f) c *= inv;
        int d = n - 1;
        std::vector<mint> rec(d + 1);
        rec[1] = 1;
        for (int i = 2, p = mint::mod(); i <= d; i++) {
            rec[i] = p / i * -rec[p % i];
        }
        fps powers = power_projection(f), lagrange_inv(d);
        for (int i = 0; i < d; i++) lagrange_inv[i] = powers[d - i] * d * rec[d - i];
        fps result = exponential(logarithm(lagrange_inv, d) * -rec[d], d);
        result.insert(result.begin(), 0);
        mint acc = inv;
        for (int i = 1; i < n; i++, acc *= inv) result[i] *= acc;
        return result;
    }
};

}  // namespace kotone

#endif  // KOTONE_FORMAL_POWER_SERIES_HPP
