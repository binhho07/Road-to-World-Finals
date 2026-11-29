// https://codeforces.com/contest/2211/problem/D

#include<bits/stdc++.h>
#define int long long
#define ii tuple<int, int, int>

using namespace std;
const int maxn = 5e5 + 5, mod = 1e9 + 7;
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
    int n, p, ans = 0;
    vector<int> a, b;

    void solve(){
        cin >> n;
        vector<int> a(n);
        for (int& i : a) cin >> i;
        vector<int> c(29, -1);
        for (int i = n; i >= 1; i--){
            int x = a[i - 1];
            for (int j = 0; j < 29; j++){
                if (c[j] != -1){
                    x = (x - (1ll << j) * C(c[j], i) % mod + mod) % mod;
                }
            }
            for (int j = 0; j < 29; j++)
                if (x >> j & 1){
                    c[j] = i;
                }
        }
        for (int i = 1; i <= n; i++){
            int x = 0;
            for (int j = 0; j < 29; j++) if (c[j] > 0){
                x += 1 << j;
                c[j]--;
            }
            cout << x << " ";
        }
        cout << "\n";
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
        SOLVE x;
        x.solve();
    }
}
