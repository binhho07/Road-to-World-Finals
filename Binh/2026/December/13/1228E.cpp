// https://codeforces.com/problemset/problem/1228/E

#include<bits/stdc++.h>
#define int long long 

using namespace std;
const int maxn = 255, mod = 1e9 + 7;
int C[maxn][maxn];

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

struct SOLVE{
    int n, k;
    void solve(){
        cin >> n >> k;
        for (int i = 0; i < maxn; i++){
            C[i][0] = 1;
            for (int j = 1; j <= i; j++) C[i][j] = (C[i - 1][j] + C[i - 1][j - 1]) % mod;
        }
        int ans = 0, all1 = mu(k - 1, n);
        for (int i = 0; i <= n; i++){
            int col = (mu(k - 1, i) * mu(k, n - i) % mod - all1 + mod) % mod;
            int term = C[n][i] * mu(col, n) % mod;
            ans = (ans + (i & 1 ? mod - term : term)) % mod;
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
    int T = 1; 
//    cin >> T;
    while (T--){
        SOLVE x;
        x.solve();
    }
}
