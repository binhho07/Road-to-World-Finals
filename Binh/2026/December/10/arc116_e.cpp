// https://atcoder.jp/contests/arc116/tasks/arc116_e

#include<bits/stdc++.h>
#define int long long 

using namespace std;
const int maxn = 2e5 + 5, mod = 1e9 + 7, inf = 1e9;

struct SOLVE{
    int n, k, X, cnt;
    vector<int> adj[maxn];
    int need[maxn], have[maxn];

    void dfs(int x = 1, int p = 1){
        need[x] = 0, have[x] = inf;
        for (int i : adj[x]) if (i != p)
            dfs(i, x),
            need[x] = max(need[x], need[i] + 1),
            have[x] = min(have[x], have[i] + 1);
        if (need[x] + have[x] <= X) need[x] = -inf;
        else if (need[x] == X) cnt++, have[x] = 0, need[x] = -inf;
    }

    int check(int x){
        X = x, cnt = 0;
        dfs();
        return cnt + (need[1] >= 0);
    }

    void solve(){
        cin >> n >> k;
        for (int i = 1, u, v; i < n; i++) cin >> u >> v, adj[u].emplace_back(v), adj[v].emplace_back(u);
        int lo = 0, hi = n;
        while (lo < hi){
            int mid = (lo + hi) / 2;
            if (check(mid) <= k) hi = mid;
            else lo = mid + 1;
        }
        cout << lo;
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
    }
}
