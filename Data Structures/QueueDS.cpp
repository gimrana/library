class DSU {
public:
    vector<int> p, sz, checkpoint;
    vector<pair<int, int>> stk;
    int comp = 0;

    int leader(int x) {
        while (x != p[x]) x = p[x];
        return x;
    }

    bool Unite(int x, int y) {
        x = leader(x), y = leader(y);
        if (x == y) return false;
        if (sz[x] < sz[y]) swap(x, y);
        sz[x] += sz[y];
        p[y] = x;
        stk.emplace_back(x, y);
        comp -= 1;
        return true;
    }

    void Undo() {
        auto [x, y] = stk.back();
        stk.pop_back();
        p[y] = y, sz[x] -= sz[y];
        comp += 1;
    }

    DSU() = default;

    DSU(int n) : p(n), sz(n, 1) {
        iota(p.begin(), p.end(), 0);
        comp = n;
    }

    void unite(int x, int y) {
        checkpoint.push_back(stk.size());
        Unite(x, y);
    }

    void undo() {
        while (stk.size() > checkpoint.back()) {
            Undo();
        }
        checkpoint.pop_back();
    }
};

struct Update {
    int x, y, type;
};

struct QueueDS {
    int cnt_a = 0;
    DSU d;
    vector<Update> u, tmp[2];

    void init(int n) {
        d = DSU(n);
    }

    void push(int x, int y) {
        u.push_back({x, y, 1});
        d.unite(x, y);
    };

    void pop() {
        if (cnt_a == 0) {
            int sz = u.size();
            for (int i = 0; i < sz; ++i) {
                d.undo();
            }
            reverse(u.begin(), u.end());
            for (auto &[x, y, type] : u) {
                type = 0;
                d.unite(x, y);
            }
            cnt_a = sz;
        }

        if (u.back().type == 1) {
            while (u.back().type == 1) {
                tmp[1].push_back(u.back());
                u.pop_back();
                d.undo();
            }
            int need = cnt_a & -cnt_a;
            for (int _ = 0; _ < need; ++_) {
                tmp[0].push_back(u.back());
                u.pop_back();
                d.undo();
            }
            for (int k: {1, 0}) {
                while (!tmp[k].empty()) {
                    auto upd = tmp[k].back();
                    tmp[k].pop_back();
                    u.push_back(upd);
                    d.unite(upd.x, upd.y);
                }
            }
        }

        u.pop_back();
        d.undo();
        cnt_a -= 1;
    };
};