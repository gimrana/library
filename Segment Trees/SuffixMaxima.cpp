#include <bits/stdc++.h>

using namespace std;
using T = int;

constexpr T inf = 1e9 + 22800000;

struct Info {
    T mx;
    int cnt;

    Info(int a = -inf, int b = 0) : mx(a), cnt(b) {}
};

int sz = 1;
vector<Info> t;
vector<T> tag;

void apply(int v, T b) {
    t[v].mx += b;
    tag[v] += b;
}

void push(int x) {
    apply(x << 1, tag[x]), apply(x << 1 | 1, tag[x]);
    tag[x] = 0;
}

int maxQuery(int x, int val) { //returns # of suffix maximums, whose value is > val
    if (x >= sz) {
        return t[x].mx > val;
    }
    push(x);
    if (t[x << 1 | 1].mx <= val) {
        return maxQuery(x << 1, val);
    } else {
        return maxQuery(x << 1 | 1, val) + (t[x].cnt - t[x << 1 | 1].cnt);
    }
}

void pull(int x) {
    t[x].mx = max(t[x << 1].mx, t[x << 1 | 1].mx);
    t[x].cnt = t[x << 1 | 1].cnt + maxQuery(x << 1, t[x << 1 | 1].mx);
}

void init(vector<int> a) {
    int n = a.size();
    sz = 1 << (__lg(n) + bool(n & (n - 1)));
    t.assign(sz << 1, {}), tag.assign(sz << 1, 0);
    for (int i = 0; i < n; ++i) {
        t[i + sz] = {a[i], 1};
    }
    for (int i = sz - 1; i > 0; --i) {
        pull(i);
    }
}

void rangeApply(int l, int r, T val, int x = 1, int lx = 0, int rx = sz) {
    if (l >= rx || lx >= r) return;
    if (l <= lx && rx <= r) {
        apply(x, val);
        return;
    }
    push(x);
    int mid = (lx + rx) >> 1;
    rangeApply(l, r, val, x << 1, lx, mid), rangeApply(l, r, val, x << 1 | 1, mid, rx);
    pull(x);
}

Info rangeQuery(int l, int r, T k = -inf, int x = 1, int lx = 0, int rx = sz) {
    if (l >= rx || lx >= r) return {k, 0};
    if (l <= lx && rx <= r) return {max(t[x].mx, k), maxQuery(x, k)};
    push(x);
    int mid = (lx + rx) >> 1;
    Info R = rangeQuery(l, r, k, x << 1 | 1, mid, rx);
    Info L = rangeQuery(l, r, R.mx, x << 1, lx, mid);
    return {L.mx, L.cnt + R.cnt};
}
