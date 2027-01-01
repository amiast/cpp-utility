// Verified with: https://judge.yosupo.jp/problem/static_range_sum
// Details: https://judge.yosupo.jp/submission/429392

#include <iostream>
#include <vector>
#include <kotone/sparse_table>

int64_t op(int64_t a, int64_t b) { return a + b; }

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int N, Q;
    std::cin >> N >> Q;
    std::vector<int64_t> A(N);
    for (int64_t &a : A) std::cin >> a;
    kotone::disjoint_sparse_table<int64_t, op> st(A);
    while (Q--) {
        int l, r;
        std::cin >> l >> r;
        std::cout << st.prod(l, r) << '\n';
    }
}
