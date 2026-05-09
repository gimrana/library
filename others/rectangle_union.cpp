#include <bits/stdc++.h>

using namespace std;
using ll = long long;

constexpr int inf = 1e9 + 228;

struct Info {
    int mn = inf, sum = 0;

    Info() = default;

    Info(int a, int b) : mn(a), sum(b) {}
};

Info operator+(Info a, Info b) {
    if (a.mn < b.mn) {
        return a;
    } else if (a.mn == b.mn) {
        return {a.mn, a.sum + b.sum};
    } else {
        return b;
    }
}

vector<Info> t;
vector<int> tag;

void apply(int x, int v) {
    tag[x] += v;
    t[x].mn += v;
}

void push(int x) {
    if (tag[x]) {
        apply(x << 1, tag[x]);
        apply(x << 1 | 1, tag[x]);
        tag[x] = 0;
    }
}

int sz = 1;

void init(int n, vector<int> a) {
    while (sz < n) sz <<= 1;
    t.assign(sz << 1, Info());
    tag.assign(sz << 1, 0);
    for (int i = 0; i < n; ++i) {
        t[i + sz] = Info(0, a[i]);
    }
    for (int i = sz - 1; i > 0; --i) {
        t[i] = t[i << 1] + t[i << 1 | 1];
    }
}

void modify(int l, int r, int v, int x = 1, int lx = 0, int rx = sz) {
    if (l >= rx || lx >= r) return;
    if (l <= lx && rx <= r) {
        apply(x, v);
        return;
    }
    int mid = (lx + rx) >> 1;
    push(x);
    modify(l, r, v, x << 1, lx, mid), modify(l, r, v, x << 1 | 1, mid, rx);
    t[x] = t[x << 1] + t[x << 1 | 1];
}

ll rectangleUnion(vector<array<int, 4>> rect) {
    vector<int> yy(rect.size() * 2);
    for (int i = 0; i < rect.size(); ++i) {
        yy[i << 1] = rect[i][1], yy[i << 1 | 1] = rect[i][3];
    }
    sort(yy.begin(), yy.end());
    yy.resize(unique(yy.begin(), yy.end()) - yy.begin());
    const int m = yy.size(),  Len = yy[m - 1] - yy[0];
    vector<int> dist(m - 1);
    for (int i = 0; i < m - 1; ++i) {
        dist[i] = yy[i + 1] - yy[i];
    }
    init(m - 1, dist);
    vector<array<int, 4>> events;
    for (auto [x1, y1, x2, y2]: rect) {
        y1 = lower_bound(yy.begin(), yy.end(), y1) - yy.begin();
        y2 = lower_bound(yy.begin(), yy.end(), y2) - yy.begin();
        events.push_back({x1, y1, y2, 1});
        events.push_back({x2, y1, y2, -1});
    }
    sort(events.begin(), events.end());
    int last = 0;
    ll ans = 0;
    for (auto [x1, y1, y2, tp]: events) {
        ans += (long long) (x1 - last) * (Len - (t[1].mn == 0 ? t[1].sum : 0));
        last = x1;
        modify(y1, y2, tp);
    }
    return ans;
}