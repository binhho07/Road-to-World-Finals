// https://codeforces.com/problemset/problem/1332/E

#include<bits/stdc++.h>
#define int long long 

using namespace std;
const int maxn = 2e7 + 5, mod = 998244353;
int p[maxn];

struct SOLVE{
    int n, m, L, R;

    int mul(int x, int y){
        int ans = 1;
        x %= mod;
        while (y){
            if (y & 1) ans = ans * x % mod;
            x = x * x % mod;
            y >>= 1;
        }
        return ans;
    }

    void solve(){
        cin >> n >> m >> L >> R;
        int N = n * m;
        if (N & 1) return cout << mul(R - L + 1, n * m), void();
        int a = (R - L + 1) / 2, b = a;
        if ((R - L) % 2 == 0) {
            if (R & 1) a++;
            else b++;
        }
        int x = b + a, y = b - a;
        y = abs(y);
        int ans = mul(x, N) + y;
        ans = ans * mul(2, mod - 2) % mod;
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
        SOLVE *x = new SOLVE();
        x -> solve();
    }
}
