#include <bits/stdc++.h>

using namespace std;

constexpr int N = 200000, M = 200000;

vector<pair<int, int>> g[N]; //to, idx
vector<int> stk;

bool bridge[M];
int tin[N], up[N], T = 1, color[N];
int colorCnt = 0;

void dfs(int v, int i) { //if v is root, then i = -1
    tin[v] = up[v] = T++;
    stk.push_back(v);
    for (auto [to, j]: g[v]) {
        if (i != j) {
            if (tin[to] == 0) { //not used
                const int save = stk.size();
                dfs(to, j);
                up[v] = min(up[v], up[to]);
                if (up[to] > tin[v]) {
                    ++colorCnt;
                    while (stk.size() > save) {
                        color[stk.back()] = colorCnt;
                        stk.pop_back();
                    }
                    bridge[j] = true;
                }
            } else {
                up[v] = min(up[v], tin[to]);
            }
        }
    }
    if (i == -1) {
        ++colorCnt;
        while (!stk.empty()) {
            color[stk.back()] = colorCnt;
            stk.pop_back();
        }
    }
}


int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    for (int i = 0; i < m; ++i) {
        int x, y;
        cin >> x >> y;
        --x, --y;
        g[x].emplace_back(y, i);
        g[y].emplace_back(x, i);
    }
    for (int i = 0; i < n; ++i) {
        if (tin[i] == 0) {
            dfs(i, -1);
        }
    }

    cout << colorCnt << '\n';
    for (int i = 0; i < n; ++i) {
        cout << color[i] << " ";
    }
    return 0;
}