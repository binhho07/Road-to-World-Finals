// https://codeforces.com/problemset/problem/1499/D

#include<bits/stdc++.h>

using namespace std;
const int maxn = 2e7 + 5, mod = 1e9 + 7, inf = 1e9;
int p[maxn];

void sieve(){
    for (int i = 2; i < maxn; i++)
        if (!p[i]) for (int j = i; j < maxn; j += i)
            p[j] = i;
}

struct SOLVE{
    int n, k, X, cnt;

    int getPairs(int x){
        int ans = 1;
        while (x > 1){
            int d = p[x], cnt = 0;
            while (x % d == 0)
                x /= d,
                cnt++;
            ans = ans * 2;
        }
        return ans;
    }

    void solve(){
        int c, d, x, X;
        cin >> c >> d >> x;
        X = x;
        vector<pair<int, int>> f;
        while (x > 1){
            int d = p[x], cnt = 0;
            while (x % d == 0)
                x /= d,
                cnt++;
            f.emplace_back(d, cnt);
        }
        vector<int> div = {1};
        for (auto [u, v] : f){
            int s = div.size(), cur = 1;
            for (int j = 1; j <= v; j++){
                cur *= u;
                for (int i = 0; i < s; i++)
                    div.emplace_back(div[i] * cur);
            }
        }
        int ans = 0;
        for (int gcd : div){
            // lcm = gcd * q
            // gcd * (c * q - d) = x
            // c * q - d = x / gcd
            // q = ((x / gcd) + d) / c
            if (((X / gcd) + d) % c != 0) continue;
            int q = ((X / gcd) + d) / c;
            ans += getPairs(q);
        }
        cout << ans << "\n";
    }
};

signed main(){
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    #ifdef LOCAL
        freopen("test.inp", "r", stdin);
    #endif  
    sieve();
    int T = 1; 
    cin >> T;
    while (T--){
        SOLVE *x = new SOLVE();
        x -> solve();
    }
}
