// https://codeforces.com/contest/367/problem/E

#include<bits/stdc++.h>
#define int long long 

using namespace std;
const int maxn = 5e5 + 5, mod = 1e9 + 7;
int N;
struct SOLVE{
    int n, m, k, x;
    vector<int> a;

    void add(int &x, int y){
        x += y;
        if (x >= mod) x -= mod;
    }

    void solve(){
        cin >> n >> m >> x;
        // n > m -> ans = 0
        // n <= m, dp oc -> O(m * n * n) = O(N * sqrt(N))
        if (n > m) return cout << 0, void();
        int dp[2][n + 1][n + 1][2] = {};
        int be = 0, cu = 1;
        // dp[i][j][u][v] = prefix i, j opened all time, u opened right now, x existed or not
        dp[0][0][0][0] = 1;
        for (int i = 0; i < m; i++){
            memset(dp[cu], 0, sizeof dp[cu]);
            for (int j = 0; j <= n; j++) for (int u = 0; u <= j; u++)
                for (int v = 0; v < 2; v++) if (dp[be][j][u][v]){
                    int v2 = v | (i == x - 1);
                    if (j < n) 
                        add(dp[cu][j + 1][u + 1][v2], dp[be][j][u][v]),
                        add(dp[cu][j + 1][u][v2], dp[be][j][u][v]);
                    add(dp[cu][j][u][v], dp[be][j][u][v]);
                    if (u) add(dp[cu][j][u - 1][v], dp[be][j][u][v]);
                }
            swap(be, cu);
        }
        int fact = 1;
        for (int i = 1; i <= n; i++)
            fact = (fact * i) % mod;
        cout << (dp[be][n][0][1] * fact) % mod;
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
