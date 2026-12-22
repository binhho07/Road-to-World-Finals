// https://codeforces.com/problemset/problem/1794/D

#include<bits/stdc++.h>
#define int long long 

using namespace std;
const int maxn = 1e6 + 5, mod = 998244353;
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


    void sieve(){
        prime[1] = 1;
        for (int i = 2; i < maxn; i++)
            if (!prime[i])
                for (int j = 2 * i; j < maxn; j += i)
                    prime[j] = 1;
    }

    void solve(){
        cin >> n;
        vector<int> a(2 * n);
        map<int, int> dist;
        sieve();
        int cnt = 0;
        for (int &i : a) {
            cin >> i;
            dist[i]++;
        }
        vector<int> dp(n + 1);
        dp[0] = 1;
        int v = fact[n];
        for (auto [u, w] : dist){
            v = v * inv[w] % mod;
            if (!prime[u]) for (int j = n; j >= 1; j--)
                dp[j] = (dp[j] + w * dp[j - 1]) % mod;
        }
        cout << dp[n] * v % mod;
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
