#include <bits/stdc++.h>

using namespace std;

using Update = pair<int, int>;

struct DSU {
    vector<int> p, sz;
    vector<pair<int, int>> stk;
    int n{};

    DSU() = default;

    DSU(int n) : n(n), p(n), sz(n, 1) {
        iota(p.begin(), p.end(), 0);
        stk.clear();
    }

    int leader(int a) {
        return p[a] == a ? a : leader(p[a]);
    }

    bool unite(int a, int b) {
        a = leader(a), b = leader(b);
        if (a == b) {
            return false;
        }
        if (sz[a] < sz[b]) {
            swap(a, b);
        }
        sz[a] += sz[b];
        p[b] = a;
        stk.back() = {a, b};
        return true;
    }

    bool same(int a, int b) {
        return leader(a) == leader(b);
    }

    void undo() {
        assert(!stk.empty());
        auto [a, b] = stk.back();
        stk.pop_back();
        if (a != -1) {
            p[b] = b;
            sz[a] -= sz[b];
        }
    }

    void update(Update a) {
        stk.emplace_back(-1, -1);
        unite(a.first, a.second);
    }
};

//assume Priorities are distinct
template<typename DS, typename Priority>
struct PriorityQueueDS {
    using State = tuple<Update, Priority, int>; // position in "pos"

    DS d;

    vector<State> updates;
    vector<int> pos; // position in "updates"

    set<pair<Priority, int>> st;

    PriorityQueueDS() = default;
    PriorityQueueDS(int n) : d(n) {}

    void push(Update u, Priority p) {
        int i = pos.size();
        d.update(u);
        st.emplace(p, i);
        pos.push_back(updates.size());
        updates.emplace_back(u, p, i);
    }

    pair<Update, Priority> top() {
        assert(!st.empty());
        int i = st.rbegin()->second;
        auto [u, p, j] = updates[pos[i]];
        assert(j == i);
        return {u, p};
    }

    void pop() {
        assert(!st.empty());
        int k = 1;
        Priority min_p{};
        vector<State> stk;
        auto it = st.end();

        for (int top = 1; top <= (k + 1) / 2; top++) {
            --it;
            int i = pos[it->second];
            min_p = it->first;
            if (top > 1) {
                stk.push_back(updates[i]);
            }
            k = max(k, int(updates.size()) - i);
        }
        for (int i = 0; i < k; ++i) {
            auto [u, p, j] = updates.end()[-(i + 1)];
            if (p < min_p) {
                stk.emplace_back(u, p, j);
            }
            d.undo();
        }

        st.erase(prev(st.end()));
        updates.resize(int(updates.size()) - k);
        reverse(stk.begin(), stk.end());
        for (auto &[u, p, i] : stk) {
            pos[i] = updates.size();
            d.update(u);
            updates.emplace_back(u, p, i);
        }
    }
};