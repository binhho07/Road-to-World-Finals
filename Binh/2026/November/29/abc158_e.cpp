// https://atcoder.jp/contests/abc158/tasks/abc158_e

#include<bits/stdc++.h>
#define int long long
#define ii tuple<int, int, int>

using namespace std;
const int maxn = 5e5 + 5;
int N;

struct SOLVE{
    int n, p, ans = 0, mod;
    vector<int> a, b;
    string s; 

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
        cin >> n >> p >> s;
        mod = p;
        vector<int> r(p), mu(n + 1), pf(1);
        r[0] = 1;
        mu[0] = 1;
        for (int i = 1; i <= n; i++)
            mu[i] = mu[i - 1] * 10ll % mod;
        int sum = 0;
        for (int i = 0; i < n; i++){
            int x = s[i] - '0';
            if (p == 2 || p == 5){
                if (x % p == 0){
                    ans += i + 1;
                }
                continue;
            }
            pf.emplace_back((pf.back() + x * mu[n - i]) % mod);
            if (mul(mu[n - i], mod - 2) == 0) {
                ans += pf.back() - 1;
            } else {
                ans += r[pf.back()];
            }
            r[pf.back()]++;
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





