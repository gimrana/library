#include <bits/stdc++.h>

using namespace std;

vector<int> vertexConnectedComponents(int n, vector<pair<int, int>> edges) {
    int m = edges.size();

    vector<vector<pair<int, int>>> adj(n);

    for (int i = 0; i < m; ++i) {
        auto [a, b] = edges[i];

        adj[a].emplace_back(b, i);
        adj[b].emplace_back(a, i);
    }

    vector<int> tin(n, -1), fup(n), stk, color(m, -1);

    int colorCnt = 0;

    auto tarjan = [&](auto self, int v, int i) -> void {
        static int T = 0;
        tin[v] = fup[v] = T++;

        for (auto [to, j] : adj[v]) {
            if (j == i) {
                continue;
            }

            int save = stk.size();

            if (color[j] == -1) {
                stk.push_back(j);
            }

            if (tin[to] == -1) {
                self(self, to, j);

                if (fup[to] >= tin[v]) {
                    while (stk.size() > save) {
                        color[stk.back()] = colorCnt;
                        stk.pop_back();
                    }

                    colorCnt += 1;
                }

                fup[v] = min(fup[v], fup[to]);
            } else {
                fup[v] = min(fup[v], tin[to]);
            }
        }
    };

    for (int i = 0; i < n; ++i) {
        if (tin[i] == -1) {
            tarjan(tarjan, i, -1);
        }
    }

    return color;
}