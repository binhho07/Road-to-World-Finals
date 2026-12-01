// https://codeforces.com/contest/1956/problem/D

#include<bits/stdc++.h>
#define int long long
#define ii tuple<int, int, int>

using namespace std;
const int maxn = 5e5 + 5, mod = 1e9 + 9, base = 100003;
int N;

struct SOLVE{
    int n, k;
    vector<pair<int, int>> ops, trace;
    vector<int> a, pf, dp;

    void add(int l, int r){
        if (l > r) return;
        ops.emplace_back(l, r);
    }


    // make a[l -> r] = x - 1, x - 2, x - 3, ... 0
    void go(int l, int r){
        if (l == r){
            return;
        }
        if (l + 1 == r){
            add(l, l);
            return;
        }
        go(l, r - 1);
        add(l, r - 1);
        add(l + 1, r - 1);
        go(l + 1, r);
    }

    void construct(int l, int r){
        for (int i = l; i <= r; i++)
            if (a[i - 1])
                add(i, i);
        go(l, r);
        add(l, r);
    }

    void solve(){
        cin >> n;
        a.resize(n);
        dp.resize(n + 1);
        trace.resize(n + 1);
        pf.resize(n + 1);
        for (int i = 0; i < n; i++) cin >> a[i], pf[i + 1] = pf[i] + a[i];
        for (int i = 1; i <= n; i++){
            for (int j = 1; j <= i; j++){
                if (dp[j - 1] + pf[i] - pf[j - 1] > dp[i]){
                    dp[i] = dp[j - 1] + pf[i] - pf[j - 1];
                    trace[i] = {j, 0};
                }
                if (dp[j - 1] + (i - j + 1) * (i - j + 1) > dp[i]){
                    dp[i] = dp[j - 1] + (i - j + 1) * (i - j + 1) ;
                    trace[i] = {j, 1};
                }
            }
        }
        vector<tuple<int, int, int>> seg;
        int cur = n;
        while (cur > 0){
            if (trace[cur].second) 
                construct(trace[cur].first, cur);
            cur = trace[cur].first - 1;
        }
        cout << dp[n] << " " << ops.size() << "\n";
        for (auto [u, v] : ops) cout << u << " " << v << "\n";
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
