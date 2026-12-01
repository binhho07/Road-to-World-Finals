// https://codeforces.com/contest/2034/problem/E

#include<bits/stdc++.h>
#define int long long
#define ii tuple<int, int, int>

using namespace std;
const int maxn = 5e5 + 5, mod = 1e9 + 9, base = 100003;
int N;
int fact[20];

struct SOLVE{
    int n, k;
    void solve(){
        cin >> n >> k;
        if (k == 1) {
            if (n == 1) return cout << "YES\n1\n", void();
            return cout << "NO\n", void();
        }
        if ((k & 1) && (n % 2 == 0)) return cout << "NO\n", void();
        if (n <= 11 && fact[n] < k) return cout << "NO\n", void();
        unordered_set<int> s;
        vector<vector<int>> ans;
        if (k & 1){
            ans.resize(3);
            for (int i = 1; i <= n; i++)
                ans[0].emplace_back(i);
            ans[1].resize(n);
            int val = n / 2, pos = n - 1;
            for (int i = 1; i <= n; i++){
                ans[1][pos] = val;
                val++;
                pos++;
                if (pos == n) pos = 0;
                if (val == n + 1) val = 1;
            }
            int sum = 3ll * (n + 1) / 2;
            for (int i = 1; i <= n; i++)
                ans[2].emplace_back(sum - ans[0][i - 1] - ans[1][i - 1]);
            for (int i = 0; i < 3; i++){
                int h = 0;
                for (int j : ans[i])
                    h = (h * base + j) % mod;
                s.emplace(h);
            }
        }
        vector<int> a(n);
        iota(a.begin(), a.end(), 1);
        do{
            // hashing
            if (ans.size() >= k) break;
            int h = 0, r = 0;
            for (int i = 1; i <= n; i++)
                h = (h * base + a[i - 1]) % mod,
                r = (r * base + n - a[i - 1] + 1) % mod;
            if (s.count(h) || s.count(r)) continue;
            s.emplace(h); s.emplace(r);
            ans.emplace_back(a);
            ans.emplace_back(a);
            for (int i = 1; i <= n; i++)
                ans.back()[i - 1] = n - ans.back()[i - 1] + 1;
        } while (next_permutation(a.begin(), a.end()));
        if (ans.size() != k) return cout << "NO\n", void();
        cout << "YES\n";
        for (auto v : ans){
            for (int i : v) cout << i << " ";
                cout << "\n";
        }
    }
};

signed main(){
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    #ifdef LOCAL
        freopen("test.inp", "r", stdin);
    #endif  
    fact[0] = 1;
    for (int i = 1; i <= 11; i++)
        fact[i] = fact[i - 1] * i;
    int T = 1; 
    cin >> T;
    while (T--){
        SOLVE x;
        x.solve();
    }
}
