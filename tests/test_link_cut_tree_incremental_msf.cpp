// Verified with: https://judge.yosupo.jp/problem/incremental_minimum_spanning_forest
// Details: https://judge.yosupo.jp/submission/418598

#include <iostream>
#include <vector>
#include <kotone/link_cut_tree>

std::vector<std::pair<int, int>> val, acc;
void on_update(int p, int l, int r) {
    acc[p] = val[p];
    if (l != -1 && acc[p] < acc[l]) acc[p] = acc[l];
    if (r != -1 && acc[p] < acc[r]) acc[p] = acc[r];
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int N, M;
    std::cin >> N >> M;
    val.resize(N * 2 - 1);
    acc.resize(N * 2 - 1);
    kotone::link_cut_tree<on_update> lct(N * 2 - 1);
    std::vector<int> nodes(N - 1), id(N - 1, -1);
    for (int i = N; i < N * 2 - 1; i++) nodes[i - N] = i;
    std::vector<std::pair<int, int>> edges(N - 1);
    for (int i = 0; i < M; i++) {
        int u, v, w;
        std::cin >> u >> v >> w;
        lct.reorient(u);
        int p = lct.root(v);
        lct.access(v);
        if (u == p && acc[v].first < w) {
            std::cout << i << ' ';
            continue;
        }
        if (u != p) std::cout << "-1 ";
        else {
            int j = acc[v].second;
            auto [s, t] = edges[j - N];
            lct.reorient(j);
            lct.cut(s);
            lct.cut(t);
            nodes.push_back(j);
            std::cout << id[j - N] << ' ';
        }
        int j = nodes.back();
        nodes.pop_back();
        id[j - N] = i;
        edges[j - N] = {u, v};
        val[j] = acc[j] = {w, j};
        lct.reorient(u);
        lct.link(u, j);
        lct.reorient(v);
        lct.link(v, j);
    }
    std::cout << '\n';
}
