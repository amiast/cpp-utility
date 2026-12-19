// Verified with: https://judge.yosupo.jp/problem/static_convex_hull
// Details: https://judge.yosupo.jp/submission/425534

#include <iostream>
#include <vector>
#include <algorithm>
#include <kotone/geometry>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int T;
    std::cin >> T;
    while (T--) {
        int N;
        std::cin >> N;
        std::vector<kotone::point<int64_t>> points;
        while (N--) {
            int x, y;
            std::cin >> x >> y;
            points.emplace_back(x, y);
        }
        std::ranges::sort(points);
        std::vector<kotone::point<int64_t>> hull = kotone::convex_hull(points);
        std::cout << hull.size() << '\n';
        for (kotone::point<int64_t> p : hull) std::cout << p.x() << ' ' << p.y() << '\n';
    }
}
