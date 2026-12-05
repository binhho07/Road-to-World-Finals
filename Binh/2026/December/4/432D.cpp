// https://codeforces.com/contest/432/problem/D

#include<bits/stdc++.h>
#define int long long 

using namespace std;
const int maxn = 5e5 + 5, mod = 1e9 + 7;
int N = 5000;
int p[maxn], cp[maxn];

struct SOLVE{
    int n;
    vector<int> z, ans;

    void solve(){
        string s; cin >> s;
        n = s.size();
        z.resize(n + 5); ans.resize(n + 5);
        for (int i = 1, l = 0, r = 0; i < n; i++)
        {
            if (i <= r) z[i] = min(r - i + 1, z[i - l]);
            while (i + z[i] < n && s[z[i]] == s[i + z[i]]) z[i]++;
            if (z[i] + i - 1 > r) l = i, r = i + z[i] - 1;
        }
        z[0] = n;
        for (int i = 0; i < n; i++) ans[1]++, ans[z[i] + 1]--;
        vector<pair<int, int>> res;
        for (int i = 1; i <= n; i++)
        {
            ans[i] += ans[i - 1];
            if (z[n - i] == i) res.emplace_back(i, ans[i]);
        }
        cout << res.size() << "\n";
        for (auto [x, y] : res) cout << x << " " << y << "\n";
    }
};

signed main(){
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    #ifdef LOCAL
        freopen("test.inp", "r", stdin);
    #endif  
    int T = 1; 
    // cin >> T;
    while (T--){
        SOLVE x;
        x.solve();
    }
}
