#include <bits/stdc++.h>

using namespace std;
using ll = long long;

constexpr ll infLL = 4e18;

struct Line {
    ll k = 0, b = -infLL;
    int idx = -1;

    Line(ll k = 0, ll b = -infLL, int idx = -1) : k(k), b(b), idx(idx) {}

    ll eval(ll x) const {
        return k * x + b;
    }

    ll intersect(const Line &oth, ll T) { // first intersection after T
        if (k == oth.k) {
            return infLL;
        }

        ll num, denom;
        if (oth.k > k) {
            num = b - oth.b, denom = oth.k - k;
        } else {
            num = oth.b - b, denom = k - oth.k;
        }

        ll inter = (num > 0 ? (num + denom - 1) / denom : -(-num / denom));

        return inter > T ? inter : infLL;
    }
};

struct KineticSegmentTree {
    using Tag = array<ll, 2>;

    vector<Line> t;
    vector<ll> melt;
    vector<Tag> tag;
    int sz = 1;

    bool cmp(const Line &a, const Line &b) {
        return pair{a.eval(0), a.k} > pair{b.eval(0), b.k};
    }

    void pull(int x) {
        t[x] = cmp(t[x << 1], t[x << 1 | 1]) ? t[x << 1] : t[x << 1 | 1];
        melt[x] = min({melt[x << 1], melt[x << 1 | 1], t[x << 1].intersect(t[x << 1 | 1], 0)});
    }

    void apply(int x, const Tag &tg) {
        tag[x][0] += tg[0];
        tag[x][1] += tg[1];
        t[x].b += tg[0] * t[x].k + tg[1];
        melt[x] -= tg[0];
    }

    void push(int x) {
        if (tag[x][0] || tag[x][1]) {
            apply(x << 1, tag[x]);
            apply(x << 1 | 1, tag[x]);
            tag[x] = {};
        }
    }

    void propagate(int x) {
        if (melt[x] > 0) {
            return;
        }
        push(x);
        propagate(x << 1);
        propagate(x << 1 | 1);
        pull(x);
    }

    void rangeHeaten(int l, int r, ll temp, int x, int lx, int rx) {
        if (l >= rx || lx >= r) {
            return;
        }
        if (l <= lx && rx <= r) {
            apply(x, {temp, 0});
            propagate(x);
            return;
        }
        int mid = lx + rx >> 1;
        push(x);
        rangeHeaten(l, r, temp, x << 1, lx, mid);
        rangeHeaten(l, r, temp, x << 1 | 1, mid, rx);
        pull(x);
    }

    void rangeAdd(int l, int r, ll d, int x, int lx, int rx) {
        if (l >= rx || lx >= r) {
            return;
        }
        if (l <= lx && rx <= r) {
            return apply(x, {0, d});
        }
        int mid = lx + rx >> 1;
        push(x);
        rangeAdd(l, r, d, x << 1, lx, mid);
        rangeAdd(l, r, d, x << 1 | 1, mid, rx);
        pull(x);
    }

    ll rangeMax(int l, int r, int x, int lx, int rx) {
        if (l >= rx || lx >= r) {
            return -infLL;
        }
        if (l <= lx && rx <= r) {
            return t[x].eval(0);
        }
        int mid = lx + rx >> 1;
        push(x);
        return max(rangeMax(l, r, x << 1, lx, mid), rangeMax(l, r, x << 1 | 1, mid, rx));
    }

    void modify(int i, const Line &l, int x, int lx, int rx) {
        if (lx + 1 == rx) {
            t[x] = l;
            return;
        }
        int mid = lx + rx >> 1;
        push(x);
        if (i < mid) {
            modify(i, l, x << 1, lx, mid);
        } else {
            modify(i, l, x << 1 | 1, mid, rx);
        }
        pull(x);
    }

    ll rangeMax(int l, int r) {
        return rangeMax(l, r, 1, 0, sz);
    }

    void rangeHeaten(int l, int r, ll temp) {
        rangeHeaten(l, r, temp, 1, 0, sz);
    }

    void rangeAdd(int l, int r, ll d) {
        rangeAdd(l, r, d, 1, 0, sz);
    }

    void modify(int i, const Line &v) {
        modify(i, v, 1, 0, sz);
    }

    void init(int n, const vector<Line> &a) {
        sz = 1 << __lg(n) + !!(n & (n - 1));
        t.assign(sz << 1, {});
        tag.assign(sz << 1, {});
        melt.assign(sz << 1, infLL);
        for (int i = 0; i < n; ++i) {
            t[i + sz] = a[i];
        }
        for (int i = sz - 1; i > 0; --i) {
            pull(i);
        }
    }

    KineticSegmentTree() = default;
    KineticSegmentTree(int n) {
        init(n, vector(n, Line()));
    }
    KineticSegmentTree(int n, const vector<Line> &a) {
        init(n, a);
    }
};