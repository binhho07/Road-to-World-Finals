// https://codeforces.com/contest/1999/problem/F

#include<bits/stdc++.h>
#define int long long 

using namespace std;
const int maxn = 2e5 + 5, mod = 1e9 + 7;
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

    void solve(){
        cin >> n >> k;
        vector<int> a(2);
        for (int i = 1, x; i <= n; i++)
            cin >> x, a[x]++;
        int ans = C(n, k);
        for (int i = (k + 1) / 2; i <= k; i++){
            ans = (ans - C(a[0], i) * C(a[1], k - i) % mod + mod) % mod;
        }
        cout << ans << '\n';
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
