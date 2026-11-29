// https://codeforces.com/gym/104333/problem/B

#include<bits/stdc++.h>
#define int long long
#define ii tuple<int, int, int>

using namespace std;
const int maxn = 5e5 + 5, mod = 1e9 + 7;
int N;

struct SOLVE{
    int n, m, ans = 0;
    vector<int> a, b;
    
    void solve(){
        cin >> n;
        a.resize(n);
        b.resize(n);
        for (int i = 0; i < n; i++) cin >> a[i];
        for (int i = 0; i < n; i++) cin >> b[i];
        for (int bit = 0; bit < 30; bit++){
            vector<array<int, 2>> dp(1 << n);
            dp[0][0] = 1;
            for (int i = 0; i < 1 << n; i++){
                int k = __builtin_popcount(i);
                for (int j = 0; j < n; j++) if (!(i >> j & 1)){
                    int x = (a[j] + b[k]) >> bit & 1;
                    for (int c = 0; c < 2; c++)
                        (dp[i ^ (1 << j)][c ^ x] += dp[i][c]) %= mod;
                }
            }
            (ans += (1 << bit) * dp[(1 << n) - 1][1]) %= mod;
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
    //cin >> T;
    while (T--){
        SOLVE x;
        x.solve();
    }
}
