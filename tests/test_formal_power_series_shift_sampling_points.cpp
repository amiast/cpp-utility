// Verified with: https://judge.yosupo.jp/problem/shift_of_sampling_points_of_polynomial
// Details: https://judge.yosupo.jp/submission/427961

#include <iostream>
#include <kotone/formal_power_series>
#include <kotone/modint_utility>

using mint = atcoder::modint998244353;
using fps = kotone::formal_power_series<mint>;

int main() {
    int N, M, c;
    std::cin >> N >> M >> c;
    kotone::modint_utility<mint> util(N);
    fps A(N);
    for (int i = 0; i < N; i++) {
        int a;
        std::cin >> a;
        A[i] = a;
    }
    fps E(N + M - 1), inv_E(N + M - 1);
    mint prod = 1;
    for (int i = 0; i < N + M - 1; i++) {
        mint v = c - mint(N - 1) + i;
        E[i] = v == 0 ? 1 : v;
        inv_E[i] = prod;
        prod *= E[i];
    }
    mint inv = prod.inv();
    for (int i = N + M - 2; i >= 0; i--) {
        inv_E[i] *= inv;
        inv *= E[i];
    }
    fps B = inv_E;
    if (int z = mint(N - 1 - c).val(); z < N + M - 1) B[z] = 0;
    fps D(N);
    for (int i = 0; i < N; i++) {
        D[i] = A[N - 1 - i] * util.inv_factorial(i) * util.inv_factorial(N - 1 - i);
        if (i & 1) D[i] = -D[i];
    }
    fps H = fps::middle_product(B, D);
    mint acc = 1;
    for (int i = 0; i < N; i++) acc *= E[i];
    for (int i = 0; i < M; i++) {
        int x = mint(c + i).val();
        std::cout << (x < N ? A[x] : acc * H[i]).val() << ' ';
        if (i + 1 < M) acc *= E[i + N] * inv_E[i];
    }
    std::cout << std::endl;
}
