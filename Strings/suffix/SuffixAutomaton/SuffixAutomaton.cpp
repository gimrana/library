#include <bits/stdc++.h>

using namespace std;
using ll = long long;

namespace SA { // SuffixAutomaton
    constexpr int A = 26;
    struct Node {
        int par = 0, suf = 0;
        int depth = 0;
        array<int, A> nxt{};

        Node() = default;
        Node(int a, int b) : par(a), suf(b) {}
    };

    // vertex #0 is a dummy vertex, root is #1
    vector<Node> t;
    int P = 1;

    void init() {
        t = {{}, {}};
        P = 1;
    }

    int add(int a, int ch) {
        int b = size(t);
        t.emplace_back(a, 1);
        t[b].depth = t[a].depth + 1;
        for (; a != 0; a = t[a].suf) {
            if (t[a].nxt[ch] == 0) {
                t[a].nxt[ch] = b;
                continue;
            }
            int c = t[a].nxt[ch];
            if (t[c].par == a) {
                t[b].suf = c;
            } else {
                int d = size(t);
                t.emplace_back(a, t[c].suf);
                t[d].depth = t[a].depth + 1;
                t[d].nxt = t[c].nxt;
                t[c].suf = t[b].suf = d;
                for (; a != 0 && t[a].nxt[ch] == c; a = t[a].suf) {
                    t[a].nxt[ch] = d;
                }
            }
            break;
        }
        return P = t[t[b].par].nxt[ch];
    }
}