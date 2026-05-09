constexpr int MOD = ;

void add(int &x, int y) {
    if ((x += y) >= MOD) x -= MOD;
}

void sub(int &x, int y) {
    if ((x -= y) < 0) x += MOD;
}

int summ(int x, int y) {
    return x + y < MOD ? x + y : x + y - MOD;
}

int subb(int x, int y) {
    return x >= y ? x - y : x - y + MOD;
}


int power(int a, long long p = MOD - 2) {
    int ans = 1;
    for (; p > 0; p >>= 1, a = 1LL * a * a % MOD) {
        if (p & 1) {
            ans = 1LL * ans * a % MOD;
        }
    }
    return ans;
}

constexpr int maxF = ;

int fact[maxF], ifact[maxF], I[maxF];

void initF() {
    fact[0] = fact[1] = I[0] = I[1] = ifact[0] = ifact[1] = 1;
    for (int i = 2; i < maxF; ++i) {
        fact[i] = 1LL * fact[i - 1] * i % MOD;
        I[i] = 1LL * I[MOD % i] * (MOD - MOD / i) % MOD;
        ifact[i] = 1LL * ifact[i - 1] * I[i] % MOD;
    }
}

int C(int n, int k) {
    return k < 0 || k > n ? 0 : 1LL * fact[n] * 1LL * ifact[n - k] % MOD * ifact[k] % MOD;
}