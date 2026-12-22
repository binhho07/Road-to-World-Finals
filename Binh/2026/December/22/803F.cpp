// https://codeforces.com/problemset/problem/803/F

#include<bits/stdc++.h>
#define int long long 

using namespace std;
const int maxn = 1e5 + 5, mod = 1e9 + 7;
int N;
int prime[maxn];

int inv[maxn], fact[maxn];

inline int mu(int x, int y){
    int ans = 1;
    while (y){
        if (y & 1) ans = ans * x % mod;
        x = x * x % mod;
        y >>= 1;
    }
    return ans;
}

void init(){
    fact[0] = fact[1] = inv[0] = inv[1] = 1;
    for (int i = 2; i < maxn; i++) fact[i] = fact[i - 1] * i % mod;
    inv[maxn - 1] = mu(fact[maxn - 1], mod - 2);
    for (int i = maxn - 1; i > 2; i--) inv[i - 1] = inv[i] * i % mod;
}

struct SOLVE{
    int n, p;
    
    void solve(){
        cin >> n;
        vector<int> cnt(maxn), g(maxn);
        for (int i = 1, x; i <= n; i++)
            cin >> x, cnt[x]++;
        for (int i = maxn - 1; i >= 1; i--){
            int c = 0;
            for (int j = i; j < maxn; j += i){
                g[i] = (g[i] - g[j] + mod) % mod;
                c += cnt[j];
            }
            g[i] = (g[i] + mu(2, c) - 1 + mod) % mod;
        }
        cout << g[1];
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
        delete x;
    }
}
