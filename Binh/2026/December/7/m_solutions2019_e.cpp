// https://atcoder.jp/contests/m-solutions2019/tasks/m_solutions2019_e

#include<bits/stdc++.h>
#define int long long 

using namespace std;
const int maxn = 1e6 + 3, mod = 1e6 + 3;
int fact[maxn];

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
    int x, d, n;
    void solve(){
        cin >> x >> d >> n;
        if (!d) return cout << mu(x, n) << "\n", void();
        int y = x * mu(d, mod - 2) % mod;
        if (!y || y + n - 1 >= mod) return cout << 0 << "\n", void();
        cout << mu(d, n) * fact[y + n - 1] % mod * mu(fact[y - 1], mod - 2) % mod << "\n";
    }
};

signed main(){
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    #ifdef LOCAL
        freopen("test.inp", "r", stdin);
    #endif  
    fact[0] = 1;
    for (int i = 1; i < maxn; i++) fact[i] = fact[i - 1] * i % mod;
    int T = 1; 
    cin >> T;
    while (T--){
        SOLVE x;
        x.solve();
    }
}
