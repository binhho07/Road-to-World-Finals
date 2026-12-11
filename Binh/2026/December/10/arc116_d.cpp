// https://atcoder.jp/contests/arc116/tasks/arc116_d

#include<bits/stdc++.h>
#define int long long 

using namespace std;
const int maxn = 5e5 + 5, mod = 998244353;
int N;
int inv[maxn], fact[maxn];

inline int mu(int x, int y)
{
    int ans = 1;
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
    if (n < k) return 0;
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
    int n, m, ans = 0;
    void solve(){
        cin >> n >> m;
        int dp[14][m + 1] = {};
        dp[0][0] = 1;
        for (int i = 0; i <= 13; i++) for (int j = 0; j <= m; j++) if (dp[i][j])
            for (int u = i + 1; u <= 13; u++) 
                for (int v = 2; j + v * (1 << (u - 1)) <= m; v += 2){
                    int t = j + v * (1 << (u - 1));
                    dp[u][t] += dp[i][j] * C(n, v);
                    dp[u][t] %= mod;
                }
        int ans = 0;
        for (int i = 1; i <= 13; i++){
            ans += dp[i][m];
            if (ans >= mod) ans -= mod;
        }
        cout << ans;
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
    // cin >> T;
    while (T--){
        SOLVE x;
        x.solve();
    }
}
