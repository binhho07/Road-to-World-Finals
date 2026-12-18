// https://codeforces.com/contest/543/problem/D

#include<bits/stdc++.h>
#define int long long 

using namespace std;
const int maxn = 2e5 + 5, mod = 1e9 + 7;

struct SOLVE{
    int n;
    int dp[maxn], ans[maxn];
    vector<int> adj[maxn];

    void dfs(int x = 1, int p = 0){
        dp[x] = 1;
        for (int i : adj[x]) if (i != p)
            dfs(i, x),
            dp[x] = dp[x] * (dp[i] + 1) % mod;
    }

    void reroot(int x = 1, int p = 0, int par = 0){
        vector<int> pre = {(par + 1) % mod}, suf = {1};
        for (int i : adj[x]) if (i != p)
            pre.emplace_back(pre.back() * (dp[i] + 1) % mod);
        for (int id = (int)adj[x].size() - 1; id >= 0; id--){
            int i = adj[x][id];
            if (i == p) continue;
            suf.emplace_back(suf.back() * (dp[i] + 1) % mod);
        }
        reverse(suf.begin(), suf.end());
        ans[x] = pre.back();
        int cnt = 0;
        for (int i : adj[x]) if (i != p)
            reroot(i, x, pre[cnt] * suf[cnt + 1] % mod), cnt++;
    }

    void solve(){
        cin >> n;
        for (int i = 2, p; i <= n; i++) cin >> p, adj[p].emplace_back(i), adj[i].emplace_back(p);
        dfs();
        reroot();
        for (int i = 1; i <= n; i++) cout << ans[i] << " ";
    }
};

signed main(){
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    #ifdef LOCAL
        freopen("test.inp", "r", stdin);
    #endif  
    int T = 1; 
//    cin >> T;
    while (T--){
        SOLVE *x = new SOLVE();
        x -> solve();
        delete x;
    }
}
