// https://codeforces.com/contest/1967/problem/E1

#include<bits/stdc++.h>
#define int long long 

using namespace std;
const int maxn = 4e5 + 5, mod = 998244353;
int inv[maxn], fact[maxn];

inline int mu(int x, int y)
{
    int ans = 1;
    x %= mod;
    while (y)
    {
        if (y & 1) ans = ans * x % mod;
        x = x * x % mod;
        y >>= 1;
    }
    return ans;
}

inline int C(int n, int k)
{
    if (k < 0 || n < k) return 0;
    return fact[n] * inv[k] % mod * inv[n - k] % mod;
}

void init()
{
    fact[0] = fact[1] = inv[0] = inv[1] = 1;
    for (int i = 2; i < maxn; i++) fact[i] = fact[i - 1] * i % mod;
    inv[maxn - 1] = mu(fact[maxn - 1], mod - 2);
    for (int i = maxn - 1; i > 2; i--) inv[i - 1] = inv[i] * i % mod;
}

struct SOLVE{
    int n, m, b0;

    inline int N(int s, int d){
        if (d < -s || d > s || (s + d) % 2) return 0;
        return C(s, (s + d) / 2);
    }

    void solve(){
        cin >> n >> m >> b0;
        int total = mu(m, n);
        if (b0 >= m) return cout << total << "\n", void();
        vector<int> pm(n + 1, 1), pu(n + 1, 1);
        for (int i = 1; i <= n; i++) pm[i] = pm[i - 1] * m % mod, pu[i] = pu[i - 1] * (m - 1) % mod;
        int fail = 0;
        if (m * m <= n){
            vector<int> dp(m, 0), nxt(m);
            dp[b0] = 1;
            for (int t = 1; t <= n; t++){
                fail = (fail + dp[0] * pm[n - t]) % mod;
                fill(nxt.begin(), nxt.end(), 0);
                for (int h = 0; h < m; h++) if (dp[h]){
                    if (h + 1 < m) nxt[h + 1] = (nxt[h + 1] + dp[h] * (m - 1)) % mod;
                    if (h >= 1) nxt[h - 1] = (nxt[h - 1] + dp[h]) % mod;
                }
                dp.swap(nxt);
            }
        }
        else{
            int L = m + 1;
            for (int t = 1; t <= n; t++){
                int s = t - 1;
                if ((s - b0) < 0 || (s - b0) % 2) continue;
                int paths = 0;
                for (int k = -(s / (2 * L)) - 2; k <= s / (2 * L) + 2; k++)
                    paths = (paths + N(s, -b0 + 2 * k * L) - N(s, -2 - b0 + 2 * k * L) + mod) % mod;
                fail = (fail + paths * pu[(s - b0) / 2] % mod * pm[n - t]) % mod;
            }
        }
        cout << (total - fail + mod) % mod << "\n";
    }
};

signed main(){
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    #ifdef LOCAL
        freopen("test.inp", "r", stdin);
    #endif  
    init();
    int T = 1; 
    cin >> T;
    while (T--){
        SOLVE *x = new SOLVE();
        x -> solve();
        delete x;
    }
}
