#include <bits/stdc++.h>

using namespace std;

struct AhoCorasick {
    static constexpr int Alp = 26;

    struct Node {
        array<int, Alp> go{};
        int link = 0, term = 0, len = 0, id = -1, dp = 0;
    };

    vector<Node> t;

    void init() {
        t.assign(2, Node());
        t[0].go.fill(1);
        t[0].len = -1;
    }

    int newNode() {
        t.emplace_back();
        return size(t) - 1;
    }

    int add(const string &s, int id = -1, char offset = 'a') {
        int x = 1;
        for (int i = 0; i < s.size(); ++i) {
            int c = s[i] - offset;
            if (t[x].go[c] == 0) {
                t[x].go[c] = newNode();
                t[t[x].go[c]].len = t[x].len + 1;
            }
            x = t[x].go[c];
        }
        t[x].id = id;
        return x;
    }

    void build() {
        queue<int> q;
        q.push(1);

        while (!q.empty()) {
            int x = q.front();
            q.pop();

            for (int c = 0; c < Alp; ++c) {
                if (t[x].go[c] != 0) {
                    int to = t[x].go[c];
                    t[to].link = t[t[x].link].go[c];
                    q.push(to);
                    t[to].term = t[to].id != -1 ? to : t[t[to].link].term;
                    t[to].dp = (t[to].id != -1) + t[t[to].link].dp;
                } else if (x != 0) {
                    t[x].go[c] = t[t[x].link].go[c];
                }
            }
        }
    }

    int link(int x) {
        return t[x].link;
    }

    int len(int x) {
        return t[x].len;
    }

    int term(int x) {
        return t[x].term;
    }

    int go(int x, int c) {
        assert(c >= 0 && c < Alp);
        return t[x].go[c];
    }
};

struct AhoCorasick {
    static constexpr int Alp = 26;

    struct Node {
        array<int, Alp> go{};
        int link = 0, len = 0, id = -1;
    };

    vector<Node> t;

    void init() {
        t.assign(2, Node());
        t[0].go.fill(1);
        t[0].len = -1;
    }

    int newNode() {
        t.emplace_back();
        return size(t) - 1;
    }

    void add(const string &s, int id = -1, char offset = 'a') {
        int x = 1;
        for (int i = 0; i < s.size(); ++i) {
            int c = s[i] - offset;
            if (t[x].go[c] == 0) {
                t[x].go[c] = newNode();
                t[t[x].go[c]].len = t[x].len + 1;
            }
            x = t[x].go[c];
        }
        t[x].id = id;
    }

    vector<int> build() {
        vector<int> ord(t.size());
        int head = 1, tail = 1;
        ord[tail++] = 1;

        while (head < tail) {
            int x = ord[head++];
            for (int c = 0; c < Alp; ++c) {
                if (t[x].go[c] != 0) {
                    t[t[x].go[c]].link = t[t[x].link].go[c];
                    ord[tail++] = t[x].go[c];
                } else if (x != 0) {
                    t[x].go[c] = t[t[x].link].go[c];
                }
            }
        }

        return ord;
    }

    int link(int x) {
        return t[x].link;
    }

    int len(int x) {
        return t[x].len;
    }

    int go(int x, int c) {
        assert(c >= 0 && c < Alp);
        return t[x].go[c];
    }
};

//https://codeforces.com/contest/1801/submission/202176385