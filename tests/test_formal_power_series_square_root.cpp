// Verified with: https://judge.yosupo.jp/problem/sqrt_of_formal_power_series
// Details: https://judge.yosupo.jp/submission/427605

#include <iostream>
#include <kotone/formal_power_series>

using mint = atcoder::modint998244353;
using fps = kotone::formal_power_series<mint>;

int main() {
    int N;
    std::cin >> N;
    fps A(N);
    for (int i = 0; i < N; i++) {
        int a;
        std::cin >> a;
        A[i] = a;
    }
    fps B = fps::square_root(A, N);
    if (B.empty()) std::cout << -1 << std::endl;
    else {
        for (mint &b : B) std::cout << b.val() << ' ';
        std::cout << std::endl;
    }
}
