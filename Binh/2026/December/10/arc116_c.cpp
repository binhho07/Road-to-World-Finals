// https://atcoder.jp/contests/arc116/tasks/arc116_c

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
    int n, m;

    int mul(int x, int y){
        int ans = 1;
        while (y){
            if (y & 1) ans = ans * x % mod;
            x = x * x % mod;
            y >>= 1;
        }
        return ans;
    }

    void solve(){
        cin >> n >> m;
        int ans = 0;
        for (int i = 1; i <= m; i++){
            vector<int> div;
            for (int j = 1; j * j <= i; j++){
                if (i % j == 0){
                    div.emplace_back(j);
                    if (i / j != j)
                        div.emplace_back(i / j);
                }
            }
            sort(div.begin(), div.end());
            int k = div.size();
            vector<vector<int>> dp(k, vector<int>(k + 1, 0));
            for (int u = 0; u < k; u++) dp[u][1] = 1;
            for (int u = 0; u < k; u++) for (int v = 1; v < k; v++) if (dp[u][v])
                for (int w = u + 1; w < k; w++)
                    if (div[w] % div[u] == 0){
                        dp[w][v + 1] += dp[u][v];
                        if (dp[w][v + 1] >= mod) dp[w][v + 1] -= mod;
                    }
            for (int u = 1; u <= k; u++)
                ans = (ans + dp[k - 1][u] * C(n - 1, u - 1)) % mod;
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
