// Verified with: https://judge.yosupo.jp/problem/sqrt_mod
// Details: https://judge.yosupo.jp/submission/427600

#include <iostream>
#include <atcoder/modint>
#include <kotone/modint_utility>

using mint = atcoder::modint;

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int T;
    std::cin >> T;
    while (T--) {
        int Y, P;
        std::cin >> Y >> P;
        mint::set_mod(P);
        mint result = kotone::sqrt_mint_cipolla(mint(Y));
        if (Y != 0 && result == 0) std::cout << "-1\n";
        else std::cout << result.val() << '\n';
    }
}
