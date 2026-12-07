#pragma GCC optimize("O3")
#pragma GCC optimize("Ofast")
#include <bits/stdc++.h>
// #define int long long
 
using namespace std;

const int N = 5982, CAP = 2000, BASE = 1e9;

vector<int> fact[N + 1];
vector<vector<int>> cnts0(CAP, vector<int> (10));
int powa[9]; 
int digs[N + 1][CAP];

inline int getChar(int n, int k) {
    if (digs[n][k] != -1) {
        return digs[n][k];
    }
    int id = k / 9;
    int off = k % 9;
    if (fact[n].size() <= id) {
        return digs[n][k] = 0;
    }
    return digs[n][k] = (fact[n][id] / powa[off]) % 10;
}

void solve() {
    vector<int> dead(N + 1);
    dead[0] = 1;
    int F = 1;
    vector<vector<int>> cnts = cnts0;
    while (true) {
        int best = 0;
        int minn = N;
        if (!F) {
            for (int j = 0; j < CAP; ++j) {
                int maxx = 0;
                for (int i = 0; i < 10; ++i) {
                    if (cnts[j][i] > maxx) {
                        maxx = cnts[j][i];
                    }
                }
                if (maxx < minn) {
                    minn = maxx;
                    best = j;
                }
            }
        }
        else {
            F = 0;
            best = 1601;
        }
        cout << "? " << best << endl;
        int x;
        cin >> x;
        int alive = 0;
        int W = 0;

        for (int i = 1; i <= N; ++i) {
            if (!dead[i] && getChar(i, best) != x) {
                dead[i] = 1;
                for (int j = 0; j < CAP; ++j) {
                    cnts[j][getChar(i, j)]--;
                }
            }
            if (!dead[i]) {
                ++alive;
                W = i;
            }
        }

        if (alive == 1) {
            cout << "! " << W << endl;
            string pingas;
            cin >> pingas;
            return;
        }
    }
}

signed main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    fact[0] = fact[1] = {1};
    powa[0] = 1;
    for (int i = 1; i < 9; ++i) {
        powa[i] = powa[i - 1] * 10;
    }
    for (int i = 0; i <= N; ++i) {
        fill(digs[i], digs[i] + CAP, -1);
    }
    for (int i = 2; i <= N; ++i) {
        vector<int> res;
        int carry = 0;
        for (int j : fact[i - 1]) {
            res.push_back(((long long)j * i + carry) % BASE);
            carry = ((long long)j * i + carry) / BASE;
        }
        if (carry > 0 && res.size() < CAP / 9 + 1) {
            res.push_back(carry);
        }
        fact[i] = res;
    }
    for (int j = 0; j < CAP; ++j) {
        for (int i = 1; i <= N; ++i) {
            cnts0[j][getChar(i, j)]++;
        }
    }
    int t = 1;
    cin >> t;
    while (t--) solve();
}
