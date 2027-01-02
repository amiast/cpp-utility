#ifndef KOTONE_GOLDEN_SEARCH_HPP
#define KOTONE_GOLDEN_SEARCH_HPP 1

#include <utility>
#include <cmath>
#include <cassert>

namespace kotone {

// Performs golden-section search and returns a pair `{x, f(x)}` such that
// `x` is the smallest value for which `f(x)` is maximum in the interval `[low, high]` with respect to `comp_pred`.
// Performs the specified number of steps such that the error is at most `(high - low) * pow(phi, -num_steps)`.
// Requires `low <= high`.
// Requires `num_steps >= 0`.
// Requires `T f(double x)` to be a concave or unimodal function on the interval `[low, high]`.
template <typename T, typename comp_pred = std::less<T>>
std::pair<double, T> golden_search(double low, double high, int num_steps, auto &&f) {
    assert(low <= high);
    assert(num_steps >= 0);
    constexpr double INV_PHI_SQ = 0.38196601125010515;
    double ml = low + (high - low) * INV_PHI_SQ, mr = high - (high - low) * INV_PHI_SQ;
    T vl = f(ml), vr = vl;
    bool probe_high = true;
    comp_pred comp{};
    while (num_steps--) {
        if (probe_high) vr = f(mr);
        else vl = f(ml);
        if (comp(vl, vr)) low = ml, ml = mr, vl = vr, mr = high - (high - low) * INV_PHI_SQ, probe_high = true;
        else high = mr, mr = ml, vr = vl, ml = low + (high - low) * INV_PHI_SQ, probe_high = false;
    }
    if (probe_high) return {ml, vl};
    return {mr, vr};
}

// Performs golden-section search and returns a pair `{x, f(x)}` such that
// `x` is the smallest value for which `f(x)` is maximum in the interval `[low, high]` with respect to `comp_pred`.
// Requires `low <= high`.
// Requires `T f(int64_t x)` to be a concave or unimodal function on the interval `[low, high]`.
template <typename T, typename comp_pred = std::less<T>>
std::pair<int64_t, T> golden_search_discrete(int64_t low, int64_t high, auto &&f) {
    assert(low <= high);
    int64_t a = 1, b = 2;
    while (b < high - low + 2) a += b, std::swap(a, b);
    int64_t l = low - 1, m = l + b - a, r = l + a;
    T vm = f(m), vr = vm;
    bool probe_high = true;
    comp_pred comp{};
    while (m < r) {
        b -= a;
        std::swap(a, b);
        if (probe_high && r <= high) vr = f(r);
        else if (!probe_high) vm = f(m);
        if (r <= high && comp(vm, vr)) l = m, m = r, vm = vr, r = l + a, probe_high = true;
        else r = m, vr = vm, m = l + b - a, probe_high = false;
    }
    return {m, vm};
}

// Performs golden-section search and returns a pair `{x, f(x)}`
// for which `f(x)` is maximum in the interval `[0, period)` with respect to `comp_pred`.
// Performs the specified number of steps such that the error is at most `period * pow(phi, -num_steps)`.
// Requires `period > 0`.
// Requires `num_steps >= 0`.
// Requires `T f(double x)` to be a periodic function with the specified period.
// Requires `f` to be unimodal over some period.
template <typename T, typename comp_pred = std::less<T>>
std::pair<double, T> periodic_search(double period, int num_steps, auto &&f) {
    assert(period > 0);
    assert(num_steps >= 0);
    constexpr double INV_PHI_SQ = 0.38196601125010515;
    auto wrap = [&](double x) -> double {
        if (x < 0) x += period;
        else if (x >= period) x -= period;
        return x < period ? x : 0;
    };
    comp_pred comp{};
    double a = 0, b = period * INV_PHI_SQ, c = period;
    T v0 = f(double{}), vb = f(b);
    if (comp(vb, v0)) a = b - period, c = b, b = 0, vb = v0;
    while (num_steps--) {
        bool probe_high = b - a < c - b;
        double x = b + (probe_high ? c - b : a - b) * INV_PHI_SQ;
        T vx = f(wrap(x));
        if (comp(vb, vx)) (probe_high ? a : c) = b, b = x, vb = vx;
        else (probe_high ? c : a) = x;
    }
    return {wrap(b), vb};
}

// Performs golden-section search and returns a pair `{x, f(x)}`
// for which `f(x)` is maximum in the interval `[0, period)` with respect to `comp_pred`.
// Requires `period > 0`.
// Requires `T f(int64_t x)` to be a periodic function with the specified period.
// Requires `f` to be unimodal over some period.
template <typename T, typename comp_pred = std::less<T>>
std::pair<int64_t, T> periodic_search_discrete(int64_t period, auto &&f) {
    assert(period > 0);
    constexpr double INV_PHI_SQ = 0.38196601125010515;
    T v0 = f(int64_t{});
    if (period == 1) return {0, v0};
    auto wrap = [&](int64_t x) { return x < 0 ? x + period : x >= period ? x - period : x; };
    auto split = [](int64_t len) { return std::max<int64_t>(std::llround(len * INV_PHI_SQ), 1); };
    comp_pred comp{};
    int64_t a = 0, b = split(period), c = period;
    T vb = f(b);
    if (comp(vb, v0)) a = b - period, c = b, b = 0, vb = v0;
    while (a + 2 < c) {
        bool probe_high = b - a < c - b;
        int64_t x = probe_high ? b + split(c - b) : b - split(b - a);
        T vx = f(wrap(x));
        if (comp(vb, vx)) (probe_high ? a : c) = b, b = x, vb = vx;
        else (probe_high ? c : a) = x;
    }
    return {wrap(b), vb};
}

// Performs golden-section search and returns `x` in the interval `[0, period)`
// at which the underlying function is maximum with respect to `comp`.
// Performs the specified number of steps such that the error is at most `period * pow(phi, -num_steps)`.
// Requires `period > 0`.
// Requires `num_steps >= 0`.
// Requires `bool comp(double x, double y)` to return `true` iff the value of `x` is less than the value of `y`.
// Requires the underlying function to be periodic with the specified period.
// Requires the underlying function to be unimodal over some period.
double periodic_search_comp(double period, int num_steps, auto &&comp) {
    assert(period > 0);
    assert(num_steps >= 0);
    constexpr double INV_PHI_SQ = 0.38196601125010515;
    auto wrap = [&](double x) -> double {
        if (x < 0) x += period;
        else if (x >= period) x -= period;
        return x < period ? x : 0;
    };
    double a = 0, b = period * INV_PHI_SQ, c = period;
    if (comp(b, double{})) a = b - period, c = b, b = 0;
    while (num_steps--) {
        bool probe_high = b - a < c - b;
        double x = b + (probe_high ? c - b : a - b) * INV_PHI_SQ;
        if (comp(wrap(b), wrap(x))) (probe_high ? a : c) = b, b = x;
        else (probe_high ? c : a) = x;
    }
    return wrap(b);
}

// Performs golden-section search and returns `x` in the interval `[0, period)`
// at which the underlying function is maximum with respect to `comp`.
// Requires `period > 0`.
// Requires `bool comp(int64_t x, int64_t y)` to return `true` iff the value of `x` is less than the value of `y`.
// Requires the underlying function to be periodic with the specified period.
// Requires the underlying function to be unimodal over some period.
int64_t periodic_search_discrete_comp(int64_t period, auto &&comp) {
    assert(period > 0);
    constexpr double INV_PHI_SQ = 0.38196601125010515;
    if (period == 1) return 0;
    auto wrap = [&](int64_t x) { return x < 0 ? x + period : x >= period ? x - period : x; };
    auto split = [](int64_t len) { return std::max<int64_t>(std::llround(len * INV_PHI_SQ), 1); };
    int64_t a = 0, b = split(period), c = period;
    if (comp(b, int64_t{})) a = b - period, c = b, b = 0;
    while (a + 2 < c) {
        bool probe_high = b - a < c - b;
        int64_t x = probe_high ? b + split(c - b) : b - split(b - a);
        if (comp(wrap(b), wrap(x))) (probe_high ? a : c) = b, b = x;
        else (probe_high ? c : a) = x;
    }
    return wrap(b);
}

// Performs binary search and returns a pair `{x, y}` in the interval `[0, period)`
// at which the underlying function is minimum and maximum, respectively, with respect to `comp`.
// Requires `period > 0`.
// Requires `bool comp(int64_t x, int64_t y)` to return `true` iff the value of `x` is less than the value of `y`.
// Requires the underlying function to be periodic with the specified period.
// Requires the underlying function to be unimodal over some period.
// Reference: https://info.atcoder.jp/entry/algorithm_lectures/extremum_search
std::pair<int64_t, int64_t> periodic_min_max_comp(int64_t period, auto &&comp) {
    assert(period > 0);
    if (period == 1) return {0, 0};
    bool reflected = comp(int64_t{1}, int64_t{});
    auto index = [&](int64_t x) {
        int64_t k = (reflected ? 1 - x : x) % period;
        return k < 0 ? k + period : k;
    };
    auto less = [&](int64_t x, int64_t y) -> bool { return comp(index(x), index(y)); };
    int64_t l = 0, r = period, m = l;
    while (true) {
        m = l + (r - l) / 2;
        if (!less(m, m + 1)) break;
        if (less(m, l + 1)) r = m;
        else l = m;
    }
    int64_t low = l, high = m;
    while (low + 1 < high) {
        int64_t mid = low + (high - low) / 2;
        if (less(mid, mid + 1)) low = mid;
        else high = mid;
    }
    int64_t y = index(high);
    low = m, high = r;
    while (low + 1 < high) {
        int64_t mid = low + (high - low) / 2;
        if (less(mid, mid + 1)) high = mid;
        else low = mid;
    }
    return {index(high), y};
}

}  // namespace kotone

#endif  // KOTONE_GOLDEN_SEARCH_HPP
