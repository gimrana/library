#include <bits/stdc++.h>

using namespace std;

constexpr int MOD = ;

void add(int &x, int y) {
    if ((x += y) >= MOD) {
        x -= MOD;
    }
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