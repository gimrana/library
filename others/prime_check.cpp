#include <bits/stdc++.h>

using namespace std;
using ll = long long;

mt19937_64 rng64(228);

ll rand(ll l, ll r) {
    return rng64() % (r - l) + l;
}

ll mul(ll a, ll b, ll P) {
    ll r = a * b - ll(1.L * a * b / P) * P;
    r %= P;
    return r < 0 ? r + P : r;
}

ll power(ll a, ll b, ll P) {
    ll res = 1;

    for (; b > 0; b >>= 1, a = mul(a, a, P)) {
        if (b & 1) {
            res = mul(res, a, P);
        }
    }

    return res;
}

bool isPrime(ll P, int round = 20) {
    if (P <= 3) {
        return P == 2 || P == 3;
    }

    if (P % 2 == 0 || P % 3 == 0) {
        return false;
    }

    int n = 0;
    ll m = P - 1;

    while (!(m & 1)) {
        m >>= 1;
        n += 1;
    }

    auto simpleCheck = [&](ll c) -> bool {
        ll p = power(c, m, P);

        bool prime = p == 1;

        for (int k = 0; k < n && !prime; ++k, p = mul(p, p, P)) {
            if (p + 1 == P) {
                prime = true;
            }
        }

        return prime;
    };

    for (int _ = 0; _ < round; ++_) {
        ll c = rand(1, P);

        if (!simpleCheck(c)) {
            return false;
        }
    }

    return true;
}

vector<ll> Pollard(ll P, int lim = 100) {
    if (P == 1) {
        return {};
    }

    if (isPrime(P)) {
        return {P};
    }

    if (P % 2 == 0) {
        vector<ll> r;

        int cnt = 0;
        while (P % 2 == 0) {
            P /= 2;
            cnt++;
        }

        r = Pollard(P);
        r.insert(r.begin(), cnt, 2);

        return r;
    }

    while (true) {
        ll s = rand(1, P);

        auto f = [&](ll x) {
            return (mul(x + 1, x + 1, P) + s) % P;
        };

        ll t = f(0), b = f(t);

        while (t != b) {
            ll d = gcd(abs(t - b), P);

            if (d > 1) {
                vector<ll> L = Pollard(d), R = Pollard(P / d);

                vector<ll> res(L.size() + R.size());
                merge(L.begin(), L.end(), R.begin(), R.end(), res.begin());

                return res;
            }

            t = f(t), b = f(f(b));
        }
    }
}