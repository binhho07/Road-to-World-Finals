// https://codeforces.com/problemset/problem/1359/E

#include<bits/stdc++.h>
#define int long long 

using namespace std;
const int maxn = 2e7 + 5, mod = 998244353;
int p[maxn];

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
    int n, k;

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
        cin >> n >> k;
        int ans = 0;
        for (int i = 1; i <= n; i++){
            int left = (n - i) / i;
            ans = (ans + C(left, k - 1)) % mod;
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
        SOLVE *x = new SOLVE();
        x -> solve();
    }
}
