// Verified with: https://judge.yosupo.jp/problem/composition_of_formal_power_series_large
// Details: https://judge.yosupo.jp/submission/427355

#include <iostream>
#include <kotone/formal_power_series>

using mint = atcoder::modint998244353;
using fps = kotone::formal_power_series<mint>;

int main() {
    int N;
    std::cin >> N;
    fps A(N), B(N);
    for (int i = 0; i < N; i++) {
        int a;
        std::cin >> a;
        A[i] = a;
    }
    for (int i = 0; i < N; i++) {
        int b;
        std::cin >> b;
        B[i] = b;
    }
    fps C = fps::composition(A, B, N);
    for (mint &c : C) std::cout << c.val() << ' ';
    std::cout << std::endl;
}
