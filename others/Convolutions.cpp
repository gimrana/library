#include <bits/stdc++.h>

using namespace std;

constexpr int MOD = ;

void add(int &x, int y) {
    if ((x += y) >= MOD) {
        x -= MOD;
    }
}

vector<int> orConvolution(vector<int> A, vector<int> B) {
    const int N = size(A);
    assert((N & (N - 1)) == 0 && size(A) == size(B));

    for (int i = 1; i < N; i <<= 1) {
        for (int mask = 0; mask < N; ++mask) {
            if (mask & i) {
                add(A[mask], A[mask ^ i]);
                add(B[mask], B[mask ^ i]);
            }
        }
    }

    for (int i = 0; i < N; ++i) {
        A[i] = 1LL * A[i] * B[i] % MOD;
    }

    for (int i = 1; i < N; i <<= 1) {
        for (int mask = 0; mask < N; ++mask) {
            if (mask & i) {
                add(A[mask],  MOD - A[mask ^ i]);
            }
        }
    }

    return A;
}

vector<int> andConvolution(vector<int> A, vector<int> B) {
    const int N = size(A);
    assert((N & (N - 1)) == 0 && size(A) == size(B));

    for (int i = 1; i < N; i <<= 1) {
        for (int mask = 0; mask < N; ++mask) {
            if ((mask & i) == 0) {
                add(A[mask], A[mask ^ i]);
                add(B[mask], B[mask ^ i]);
            }
        }
    }

    for (int i = 0; i < N; ++i) {
        A[i] = 1LL * A[i] * B[i] % MOD;
    }

    for (int i = 1; i < N; i <<= 1) {
        for (int mask = 0; mask < N; ++mask) {
            if ((mask & i) == 0) {
                add(A[mask],  MOD - A[mask ^ i]);
            }
        }
    }

    return A;
}

void hadamardTransform(vector<int> &A) {
    for (int i = 1; i < size(A); i <<= 1) {
        for (int mask = 0; mask < size(A); ++mask) {
            if ((mask & i) == 0) {
                int u = A[mask], v = A[mask ^ i];
                A[mask] = u + v < MOD ? u + v : u + v - MOD;
                A[mask ^ i] = u - v >= 0 ? u - v : u - v + MOD;
            }
        }
    }
}

vector<int> xorConvolution(vector<int> A, vector<int> B) {
    const int N = size(A);
    assert((N & (N - 1)) == 0 && size(A) == size(B));

    hadamardTransform(A);
    hadamardTransform(B);

    for (int i = 0; i < N; ++i) {
        A[i] = 1LL * A[i] * B[i] % MOD;
    }

    constexpr int inv2 = (MOD + 1) / 2;

    for (int i = 1; i < N; i <<= 1) {
        for (int mask = 0; mask < N; ++mask) {
            if ((mask & i) == 0) {
                int u = A[mask], v = A[mask ^ i];
                A[mask] = 1LL * (u + v) * inv2 % MOD;
                A[mask ^ i] = 1LL * (u - v + MOD) * inv2 % MOD;
            }
        }
    }

    return A;
}