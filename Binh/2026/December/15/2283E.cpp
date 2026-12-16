// https://codeforces.com/problemset/problem/2283/E

#include<bits/stdc++.h>
#define int long long 

using namespace std;
const int maxn = 5005, mod = 998244353;
int inv[maxn], fact[maxn], bell[maxn];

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
    vector<int> row = {1}, nxt;
    bell[0] = 1;
    for (int i = 1; i < maxn; i++)
    {
        nxt.assign(i + 1, 0);
        nxt[0] = row.back();
        for (int j = 1; j <= i; j++) nxt[j] = (nxt[j - 1] + row[j - 1]) % mod;
        bell[i] = nxt[0];
        row.swap(nxt);
    }
}

struct SOLVE{
    int n;
    string s;

    int ways(int x){
        int res = 0;
        for (int y = 0; 2 * y <= x; y++) if ((x - 2 * y) % 3 == 0){
            int z = (x - 2 * y) / 3;
            res = (res + C(y + z, y)) % mod;
        }
        return res;
    }

    void solve(){
        cin >> n >> s;
        int cost = n, ans = 1, f[2] = {0, 0};
        for (int i = 0, j; i < n; i = j + 1){
            j = i;
            while (j + 1 < n && s[j + 1] != s[j]) j++;
            int len = j - i + 1;
            if (len == 1) f[s[i] - '0']++;
            else cost += len, ans = ans * ways(len) % mod;
        }
        ans = ans * bell[f[0]] % mod * bell[f[1]] % mod;
        cout << cost << " " << ans << "\n";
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
