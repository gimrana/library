// master ko_osaga orz orz orz

#include <bits/stdc++.h>

using namespace std;
using ll = long long;

constexpr ll infLL = 4e18;

struct Line {
    ll k = 0, b = infLL;
    int idx = -1;

    Line(ll k = 0, ll b = infLL, int idx = -1) : k(k), b(b), idx(idx) {}

    ll eval(ll x) const {
        return k * x + b;
    }

    ll intersect(Line oth, ll T) { // first intersection after T
        if (k == oth.k) {
            return infLL;
        }

        ll num = b - oth.b, denom = oth.k - k;
        if (denom < 0) {
            denom *= -1, num *= -1;
        }

        ll nxt = (num <= 0 ? -(-num / denom) : (num + denom - 1) / denom);
        return (nxt > T ? nxt : infLL);
    }
};

class KineticSegmentTree { // min
    using Tag = array<ll, 2>;

private:
    vector<Line> t;
    vector<Tag> tag;
    vector<ll> melt;
    int sz = 1;

    bool cmp(const Line &a, const Line &b) {
        ll ya = a.eval(0), yb = b.eval(0);
        if (ya != yb) {
            return ya < yb;
        } else {
            return a.k < b.k;
        }
    }

    void pull(int x) {
        t[x] = cmp(t[x << 1], t[x << 1 | 1]) ? t[x << 1] : t[x << 1 | 1];
        melt[x] = min({melt[x << 1], melt[x << 1 | 1], t[x << 1].intersect(t[x << 1 | 1], 0)});
    }

    void apply(int x, const Tag &tg) {
        tag[x][0] += tg[0];
        tag[x][1] += tg[1];
        t[x].b += t[x].k * tg[0] + tg[1];
        melt[x] -= tg[0];
    }

    void push(int x) {
        apply(x << 1, tag[x]), apply(x << 1 | 1, tag[x]);
        tag[x] = {};
    }

    void propagate(int x) {
        if (melt[x] > 0) {
            return;
        }
        push(x);
        propagate(x << 1), propagate(x << 1 | 1);
        pull(x);
    }

    void heaten(int l, int r, ll v, int x, int lx, int rx) {
        if (l >= rx || lx >= r) {
            return;
        }
        if (l <= lx && rx <= r) {
            tag[x][0] += v;
            t[x].b += t[x].k * v;
            melt[x] -= v;
            propagate(x);
            return;
        }
        push(x);
        int mid = (lx + rx) >> 1;
        heaten(l, r, v, x << 1, lx, mid);
        heaten(l, r, v, x << 1 | 1, mid, rx);
        pull(x);
    }

    void rangeAdd(int l, int r, ll v, int x, int lx, int rx) {
        if (l >= rx || lx >= r) {
            return;
        }
        if (l <= lx && rx <= r) {
            tag[x][1] += v;
            t[x].b += v;
            return;
        }
        push(x);
        int mid = (lx + rx) >> 1;
        rangeAdd(l, r, v, x << 1, lx, mid);
        rangeAdd(l, r, v, x << 1 | 1, mid, rx);
        pull(x);
    }

    ll rangeMin(int l, int r, int x, int lx, int rx) {
        if (l >= rx || lx >= r) {
            return infLL;
        }
        if (l <= lx && rx <= r) {
            return t[x].eval(0);
        }
        push(x);
        int mid = (lx + rx) >> 1;
        return min(rangeMin(l, r, x << 1, lx, mid), rangeMin(l, r, x << 1 | 1, mid, rx));
    }

    void modify(int i, const Line &v, int x, int lx, int rx) {
        if (lx + 1 == rx) {
            assert(lx == i);
            t[x] = v;
            melt[x] = infLL;
            return;
        }
        push(x);
        int mid = (lx + rx) >> 1;
        if (i < mid) {
            modify(i, v, x << 1, lx, mid);
        } else {
            modify(i, v, x << 1 | 1, mid, rx);
        }
        pull(x);
    }

public:

    void heaten(int l, int r, ll h) {
        heaten(l, r, h, 1, 0, sz);
    }

    void rangeAdd(int l, int r, ll a) {
        rangeAdd(l, r, a, 1, 0, sz);
    }

    ll rangeMin(int l, int r) {
        return rangeMin(l, r, 1, 0, sz);
    }

    void modify(int i, const Line &v) {
        modify(i, v, 1, 0, sz);
    }

    void init(int n, const vector<Line> &a) {
        sz = 1 << (__lg(n) + bool(n & (n - 1)));

        melt.assign(sz << 1, infLL);
        tag.assign(sz << 1, {});
        t.assign(sz << 1, {0, infLL, -1});

        for (int i = 0; i < n; ++i) {
            t[i + sz] = a[i];
        }
        for (int i = sz - 1; i > 0; --i) {
            pull(i);
        }
    }

    KineticSegmentTree() = default;

    KineticSegmentTree(int n, const vector<Line> &a) {
        init(n, a);
    }

    KineticSegmentTree(int n) {
        init(n, vector(n, Line{}));
    }
};