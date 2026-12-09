// https://atcoder.jp/contests/abc162/tasks/abc162_e

#include<bits/stdc++.h>
#define int long long 

using namespace std;
const int maxn = 5e5 + 5, mod = 1e9 + 7;
int N;

struct SOLVE{
    int n, k;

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
        cin >> n >> k;
        int ans = 0;
        vector<int> a(k + 1);
        for (int g = k; g >= 1; g--){
            // let a[g] be contribution of gcd() = g
            int cnt = 1;
            for (int j = g * 2; j <= k; j += g)
                a[g] = (a[g] - a[j] + mod) % mod,
                cnt++;
            a[g] = (a[g] + mul(cnt, n)) % mod;
            ans = (ans + a[g] * g) % mod;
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
    // cin >> T;
    while (T--){
        SOLVE x;
        x.solve();
    }
}
