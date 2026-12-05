// https://codeforces.com/problemset/problem/2253/C

#include<bits/stdc++.h>
#include <cassert>
#define int long long 

using namespace std;
const int maxn = 5e5 + 5, mod = 1e9 + 7;

struct SOLVE{
    int n, m, x, y;
    vector<int> a, b;
    void solve(){
        cin >> n >> m >> x >> y;
        a.resize(x);
        b.resize(y);
        vector<int> mark(n + m + 1, 0);
        for (int &i : a) cin >> i, mark[i] += 1;
        for (int &i : b) cin >> i, mark[i] += 2;
        vector<int> c = a;
        c.insert(c.end(), b.begin(), b.end());
        sort(c.rbegin(), c.rend());
        c.erase(unique(c.begin(), c.end()), c.end());
        int p = 0, q = 0, tot = 0, ans = 0;
        for (int i = 0; i < c.size() && tot < n + m - 1; i++)
        {
            int v = c[i];
            int np = p + (mark[v] == 1), nq = q + (mark[v] == 2);
            if (np > n || nq > m) continue;
            p = np, q = nq, tot++, ans += v;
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
    int T = 1; 
    cin >> T;
    while (T--){
        SOLVE x;
        x.solve();
    }
}
