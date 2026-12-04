// https://codeforces.com/contest/626/problem/F

#include<bits/stdc++.h>

using namespace std;
const int maxn = 5e5 + 5, mod = 1e9 + 7;
int N;
int dp[202][202][1005];
struct SOLVE{
    int n, k;
    vector<int> a;

    void add(int &x, int y){
        x += y;
        if (x >= mod) x -= mod;
    }

    void solve(){
        cin >> n >> k;
        a.resize(n + 1, 0);
        for (int i = 1; i <= n; i++) cin >> a[i];
        sort(a.begin(), a.end());
        // dp[i][j][w] = prefix i, j opened, current imbalance
        dp[0][0][0] = 1;
        for (int i = 0; i < n; i++)
            for (int j = 0; j <= n; j++)
                for (int v = 0; v <= k; v++) if (dp[i][j][v]){
                    int val = v + j * (a[i + 1] - a[i]);
                    if (val > k) continue;
                    if (j < n) add(dp[i + 1][j + 1][val], dp[i][j][v]);
                    add(dp[i + 1][j][val], 1ll * dp[i][j][v] * (j + 1) % mod);
                    if (j) add(dp[i + 1][j - 1][val], 1ll * dp[i][j][v] * j % mod);
                }

        int ans = 0;
        for (int i = 0; i <= k; i++)
            add(ans, dp[n][0][i]);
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
    // cin >> T;
    while (T--){
        SOLVE x;
        x.solve();
    }
}
