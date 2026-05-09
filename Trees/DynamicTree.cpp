//https://judge.yosupo.jp/submission/39882
#include <bits/stdc++.h>
using namespace std;
template <class C> constexpr int sz(const C &c) { return int(c.size()); }
constexpr const char nl = '\n', sp = ' '; using uint = unsigned int;
using ll = long long; using ull = unsigned long long; using ld = long double;
#if __SIZEOF_INT128__
using i128 = __int128_t; using ui128 = __uint128_t;
#endif

template <class C> struct TopTree {
    using Data = typename C::Data; using Lazy = typename C::Lazy;
    struct Node {
        bool rev, aux; int szpath, szvtr; array<Node *, 4> ch; Node *p;
        Lazy lzpath, lzvtr; Data val, path, vtr;
        Node(bool aux, const Data &v)
                : rev(false), aux(aux), szpath(aux ? 0 : 1), szvtr(0),
                  p(nullptr), lzpath(C::ldef()), lzvtr(C::ldef()), val(v),
                  path(aux ? C::qdef() : v), vtr(C::qdef()) {
            ch.fill(nullptr);
        }
        void applyVal(const Lazy &v) { val = C::applyLazy(val, v); }
        void applyPath(const Lazy &v) {
            applyVal(v); lzpath = C::mergeLazy(lzpath, v);
            if (szpath > 0) path = C::applyLazy(path, C::getSegmentVal(v, szpath));
        }
        void applyVtr(const Lazy &v, bool ap = true) {
            lzvtr = C::mergeLazy(lzvtr, v);
            if (szvtr > 0) vtr = C::applyLazy(vtr, C::getSegmentVal(v, szvtr));
            if (!aux && ap) applyPath(v);
        }
        void update() {
            szpath = aux ? 0 : 1; path = aux ? C::qdef() : val;
            szvtr = 0; vtr = C::qdef(); for (int i = 0; i < 4; i++) if (ch[i]) {
                    vtr = C::merge(vtr, ch[i]->vtr); szvtr += ch[i]->szvtr; if (i < 2) {
                        path = i ? C::merge(path, ch[i]->path) : C::merge(ch[i]->path, path);
                        szpath += ch[i]->szpath;
                    } else { vtr = C::merge(vtr, ch[i]->path); szvtr += ch[i]->szpath; }
                }
        }
        void propagate() {
            if (rev) {
                rev = false; for (int i = 0; i < 2; i++) if (ch[i]) ch[i]->reverse();
            }
            if (lzpath != C::ldef() && !aux) {
                for (int i = 0; i < 2; i++) if (ch[i]) ch[i]->applyPath(lzpath);
                lzpath = C::ldef();
            }
            if (lzvtr != C::ldef()) {
                for (int i = 0; i < 4; i++) if (ch[i]) ch[i]->applyVtr(lzvtr, i >= 2);
                lzvtr = C::ldef();
            }
        }
        void reverse() { rev = !rev; swap(ch[0], ch[1]); C::revData(path); }
    };
    vector<Node> TR; vector<Node *> deleted, stk;
    Node *makeNode(bool aux, const Data &v) {
        if (deleted.empty()) { TR.emplace_back(aux, v); return &TR.back(); }
        Node *x = deleted.back(); deleted.pop_back(); *x = Node(aux, v); return x;
    }
    int vert(Node *x) { return x - TR.data(); }
    bool isRoot(Node *x, bool t) {
        if (t) return !x->p || !x->aux || !x->p->aux;
        else return !x->p || (x != x->p->ch[0] && x != x->p->ch[1]);
    }
    void connect(Node *x, Node *p, int i) {
        if (x) x->p = p;
        if (i != -1) p->ch[i] = x;
    }
    int findInd(Node *x) {
        for (int i = 0; i < 4; i++) if (x->p->ch[i] == x) return i;
        return -1;
    }
    void rotate(Node *x, int t) {
        Node *p = x->p, *g = p->p; bool isL = x == p->ch[t];
        if (g) connect(x, g, findInd(p));
        else x->p = nullptr;
        connect(x->ch[t ^ isL], p, t ^ !isL); connect(p, x, t ^ isL);
        p->update();
    }
    void splay(Node *x, int t) {
        while (!isRoot(x, t)) {
            Node *p = x->p, *g = p->p;
            if (!isRoot(p, t)) rotate((x == p->ch[t]) == (p == g->ch[t]) ? p : x, t);
            rotate(x, t);
        }
        x->update();
    }
    Node *select(Node *&root, int k) {
        Node *last = nullptr; while (root) {
            (last = root)->propagate();
            int t = root->ch[0] ? root->ch[0]->szpath : 0;
            if (t > k) root = root->ch[0];
            else if (t < k) { root = root->ch[1]; k -= t + 1; }
            else break;
        }
        if (last) splay(root = last, 0);
        return root;
    }
    void add(Node *x, Node *y) {
        Node *z = makeNode(true, C::qdef());
        connect(y->ch[2], z, 2); connect(x, z, 3); connect(z, y, 2); z->update();
    }
    void rem(Node *x) {
        Node *p = x->p, *g = p->p; connect(p->ch[findInd(x) ^ 1], g, findInd(p));
        splay(g, 2); deleted.push_back(x->p); x->p = nullptr;
    }
    void touch(Node *x) {
        for (Node *y = x; y->p; y = y->p) stk.push_back(y->p);
        for (; !stk.empty(); stk.pop_back()) stk.back()->propagate();
        x->propagate();
    }
    Node *nextChain(Node *x) {
        splay(x, 0); if (!x->p) return nullptr;
        Node *p = x->p; splay(p, 2); return p->p;
    }
    Node *access(Node *x) {
        touch(x); Node *last = nullptr; for (Node *y = x; y; y = nextChain(y)) {
            splay(y, 0); if (last) rem(last);
            if (y->ch[1]) add(y->ch[1], y);
            connect(last, y, 1); last = y;
        }
        splay(x, 0); return last;
    }
    void makeRoot(Node *x) { access(x); x->reverse(); }
    Node *findMin(Node *x) {
        for (x->propagate(); x->ch[0]; (x = x->ch[0])->propagate());
        splay(x, 0); return x;
    }
    Node *findMax(Node *x) {
        for (x->propagate(); x->ch[1]; (x = x->ch[1])->propagate());
        splay(x, 0); return x;
    }
    void makeRoot(int x) { makeRoot(&TR[x]); }
    int lca(int x, int y) {
        if (x == y) return x;
        access(&TR[x]); Node *ny = access(&TR[y]); return TR[x].p ? vert(ny) : -1;
    }
    bool connected(int x, int y) { return lca(x, y) != -1; }
    void link(int par, int ch) {
        makeRoot(par); access(&TR[ch]); add(&TR[par], &TR[ch]);
    }
    bool safeLink(int par, int ch) {
        if (connected(par, ch)) return false;
        link(par, ch); return true;
    }
    bool cutParent(int x) {
        access(&TR[x]); if (!TR[x].ch[0]) return false;
        TR[x].ch[0]->p = nullptr; TR[x].ch[0] = nullptr; return true;
    }
    int findParent(int x) {
        access(&TR[x]); return TR[x].ch[0] ? vert(findMax(TR[x].ch[0])) : -1;
    }
    int findRoot(int x) { access(&TR[x]); return vert(findMin(&TR[x])); }
    int depth(int x) {
        access(&TR[x]); return TR[x].ch[0] ? TR[x].ch[0]->szpath : 0;
    }
    int kthParent(int x, int k) {
        int d = depth(x); Node *nx = &TR[x];
        return k <= d ? vert(select(nx, d - k)) : -1;
    }
    void updateVertex(int x, const Lazy &v) {
        access(&TR[x]); TR[x].applyVal(v); TR[x].update();
    }
    void updatePathFromRoot(int to, const Lazy &v) {
        access(&TR[to]); TR[to].applyPath(v);
    }
    bool updatePath(int from, int to, const Lazy &v) {
        makeRoot(from); access(&TR[to]);
        if (from != to && !TR[from].p) return false;
        TR[to].applyPath(v); return true;
    }
    void updateSubtree(int x, const Lazy &v) {
        access(&TR[x]); TR[x].applyVal(v);
        for (int i = 2; i < 4; i++) if (TR[x].ch[i]) TR[x].ch[i]->applyVtr(v);
    }
    Data queryVertex(int x) { access(&TR[x]); return TR[x].val; }
    Data queryPathFromRoot(int to) { access(&TR[to]); return TR[to].sbtr; }
    Data queryPath(int from, int to) {
        makeRoot(from); access(&TR[to]);
        return from == to || TR[from].p ? TR[to].path : C::qdef();
    }
    Data querySubtree(int x) {
        access(&TR[x]); Data ret = TR[x].val;
        for (int i = 2; i < 4; i++) if (TR[x].ch[i]) {
                ret = C::merge(C::merge(ret, TR[x].ch[i]->vtr), TR[x].ch[i]->path);
            }
        return ret;
    }
    template <class F> TopTree(int N, F f) {
        TR.reserve(N * 2); for (int i = 0; i < N; i++) makeNode(false, f());
    }
    template <class It>
    TopTree(It st, It en) : TopTree(en - st, [&] { *st++; }) {}
};

struct Combine {
    using Data = ll;
    using Lazy = ll;
    static Data qdef() { return 0; }
    static Lazy ldef() { return 0; }
    static Data merge(const Data &l, const Data &r) { return l + r; }
    static Data applyLazy(const Data &l, const Lazy &r) { return l + r; }
    static Lazy getSegmentVal(const Lazy &v, int k) { return v * k; }
    static Lazy mergeLazy(const Lazy &l, const Lazy &r) { return l + r; }
    static void revData(Data &) {}
};

int main() {
    // freopen("in.txt", "r", stdin);
    // freopen("out.txt", "w", stdout);
    // freopen("err.txt", "w", stderr);
    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);
    int N, Q;
    cin >> N >> Q;
    TopTree<Combine> tt(N, [&] {
        ll a;
        cin >> a;
        return a;
    });
    for (int i = 0; i < N - 1; i++) {
        int a, b;
        cin >> a >> b;
        tt.link(a, b);
    }
    for (int i = 0; i < Q; i++) {
        int t;
        cin >> t;
        if (t == 0) {
            int u, v, w, x;
            cin >> u >> v >> w >> x;
            tt.makeRoot(u);
            tt.cutParent(v);
            tt.link(w, x);
        } else if (t == 1) {
            int v, p;
            ll x;
            cin >> v >> p >> x;
            tt.makeRoot(p);
            tt.updateSubtree(v, x);
        } else {
            int v, p;
            cin >> v >> p;
            tt.makeRoot(p);
            cout << tt.querySubtree(v) << nl;
        }
    }
    return 0;
}
