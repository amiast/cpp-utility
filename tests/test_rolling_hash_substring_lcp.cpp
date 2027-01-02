// Verified with: https://judge.yosupo.jp/problem/suffixarray
// Details: https://judge.yosupo.jp/submission/430160

#include <iostream>
#include <vector>
#include <random>
#include <atcoder/modint>
#include <kotone/rolling_hash>

using mint = atcoder::modint998244353;
using hash = kotone::substring_hash<mint>;

int main() {
    std::mt19937 gen{std::random_device{}()};
    hash::set_base1(mint(gen()).val());
    hash::set_base2(mint(gen()).val());

    std::string S;
    std::cin >> S;
    int N = S.size();
    hash h(S);

    std::vector<int> order(N);
    for (int i = 0; i < N; i++) order[i] = i;
    std::sort(order.begin(), order.end(), [&](int i, int j) {
        int k = h.lcp(i, j);
        if (i + k == N) return true;
        if (j + k == N) return false;
        return S[i + k] < S[j + k];
    });
    for (int i : order) std::cout << i << ' ';
    std::cout << std::endl;
}
