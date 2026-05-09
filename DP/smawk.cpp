// https://codeforces.com/blog/entry/110844, koosaga orz

#include <bits/stdc++.h>

using namespace std;

map<pair<int, int>, int> mp;

int f(int i, int j) {
    if (mp.count({i, j})) {
        return mp[{i, j}];
    }

    cout << "? " << i + 1 << " " << j + 1 << endl;

    int x;
    cin >> x;

    return mp[{i, j}] = x;
}

bool compare(int r, int i, int j) {
    return f(r, i) >= f(r, j);
}

vector<int> solve(vector<int> &row, vector<int> col) {
    int n = row.size(), m = col.size();

    if (n == 1) {
        int best = 0;
        for (int i = 1; i < m; ++i) {
            if (compare(row[0], col[best], col[i])) {
                best = i;
            }
        }
        return {best};
    }


    vector<int> real;
    vector<int> stk;
    // reduce
    for (int i = 0; i < m; ++i) {
        while (!stk.empty() && compare(row[stk.size() - 1], stk.back(), col[i])) {
            stk.pop_back();
            real.pop_back();
        }
        if (stk.size() < n) {
            stk.push_back(col[i]);
            real.push_back(i);
        }
    }
    swap(col, stk);
    m = col.size();

    vector<int> nxtr;
    for (int i = 0; i < n; i += 2) {
        nxtr.push_back(row[i]);
    }

    vector<int> best = solve(nxtr, col);

    vector<int> opt(n);
    for (int i = 0; i < best.size(); ++i) {
        opt[i * 2] = best[i];
    }

    //interpolate
    for (int i = 1; i < n; i += 2) {
        int L = opt[i - 1], R = (i == n - 1 ? m : opt[i + 1] + 1);

        opt[i] = L;
        for (int p = L + 1; p < R; ++p) {
            if (compare(row[i], col[opt[i]], col[p])) {
                opt[i] = p;
            }
        }
    }

    for (int i = 0; i < n; ++i) {
        opt[i] = real[opt[i]];
    }

    return opt;
}

vector<int> smawk(int n, int m) {
    vector<int> row(n), col(m);
    iota(row.begin(), row.end(), 0), iota(col.begin(), col.end(), 0);

    return solve(row, col);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<int> opt = smawk(n, m);

    int ans = numeric_limits<int>::max();
    for (int i = 0; i < n; ++i) {
        ans = min(ans, f(i, opt[i]));
    }

    cout << "! " << ans << '\n';

    return 0;
}
