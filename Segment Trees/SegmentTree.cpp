// jiangly <3
#include <bits/stdc++.h>


template<class Info, class Merge = std::plus<Info>>
struct SegmentTree {
    int sz{};
    const Merge merge;
    std::vector<Info> t;

    SegmentTree(int n, const Info x = Info()) : merge(Merge()) {
        sz = 1;
        while (sz < n) {
            sz <<= 1;
        }
        t.assign(sz << 1, x);
        for (int i = sz - 1; i > 0; --i) {
            pull(i);
        }
    }

    SegmentTree(std::vector<Info> init) : SegmentTree(init.size()) {
        for (int i = 0; i < init.size(); ++i) {
            t[i + sz] = init[i];
        }
        for (int i = sz - 1; i > 0; --i) {
            pull(i);
        }
    }

    SegmentTree() = default;

    void pull(int x) {
        t[x] = merge(t[x << 1], t[x << 1 | 1]);
    }

    void modify(int x, int lx, int rx, int i, const Info &v) {
        if (rx - lx == 1) {
            t[x] = v;
            return;
        }
        int m = (lx + rx) >> 1;
        if (i < m) {
            modify(x << 1, lx, m, i, v);
        } else {
            modify(x << 1 | 1, m, rx, i, v);
        }
        pull(x);
    }

    void modify(int i, const Info &v) {
        modify(1, 0, sz, i, v);
    }

    Info rangeQuery(int x, int lx, int rx, int l, int r) {
        if (r <= lx || rx <= l) {
            return Info();
        }
        if (l <= lx && rx <= r) {
            return t[x];
        }
        int m = (lx + rx) >> 1;
        return merge(rangeQuery(x << 1, lx, m, l, r), rangeQuery(x << 1 | 1, m, rx, l, r));
    }

    Info rangeQuery(int l, int r) {
        return rangeQuery(1, 0, sz, l, r);
    }
};

struct Info {
    int sum;
    int mxp, mxs;
    int mnp, mns;

    Info(int x = 0) : sum(x), mxp(std::max(0, x)), mxs(std::max(0, x)), mnp(std::min(0, x)), mns(std::min(0, x)) {}
};

Info operator+(const Info &a, const Info &b) {
    Info res;
    res.sum = a.sum + b.sum;
    res.mxp = std::max(a.mxp, a.sum + b.mxp);
    res.mxs = std::max(b.mxs, b.sum + a.mxs);
    res.mnp = std::min(a.mnp, a.sum + b.mnp);
    res.mns = std::min(b.mns, b.sum + a.mns);
    return res;
}