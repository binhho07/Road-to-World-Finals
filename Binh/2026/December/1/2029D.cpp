// https://codeforces.com/contest/2029/problem/D

#include<bits/stdc++.h>

using namespace std;
const int maxn = 5e5 + 5;
int N;

struct SOLVE{
    int n, m;
    int cant = 0;
    vector<int> a, mx;
    vector<unordered_set<int>> adj;
    
    void del(int u, int v){
        if (adj[u].count(v)) adj[u].erase(v);
        if (adj[v].count(u)) adj[v].erase(u);
    }

    void add(int u, int v){
        adj[u].emplace(v);
        adj[v].emplace(u);
    }

    void solve(){
        cin >> n >> m;
        adj.resize(n + 1);
        a.resize(n + 1);
        mx.resize(n + 1);
        vector<int> over;
        for (int i = 1, u, v; i <= m; i++)
            cin >> u >> v,
            add(u, v);
        for (int i = 1; i <= n; i++)
            if (adj[i].size() >= 2){
                over.emplace_back(i);
            }
        vector<tuple<int, int, int>> ans;
        for (int j = 0; j < over.size(); j++){
            int i = over[j];
            while (adj[i].size() >= 2){
                int u = *adj[i].begin();
                del(i, u);
                int v = *adj[i].begin();
                del(i, v);
                ans.emplace_back(i, u, v);
                if (adj[u].count(v)) del(u, v);
                else{
                    add(u, v);
                    if (adj[u].size() >= 2)
                        over.emplace_back(u);
                    if (adj[v].size() >= 2)
                        over.emplace_back(v);
                }
            }
        }
        int deg = 0;
        for (int i = 1; i <= n; i++)
            deg += (int)adj[i].size();
        if (deg){
            vector<pair<int, int>> cc;
            for (int i = 1; i <= n; i++){
                if (adj[i].size()){
                    if ((*adj[i].begin()) > i){
                        cc.emplace_back(i, *adj[i].begin());
                    }
                } else cc.emplace_back(0, i);
            }   
            sort(cc.rbegin(), cc.rend());
            pair<int, int> pre = {0, 0};
            for (auto [u, v] : cc){
                if (pre.first == 0){
                    pre = {u, v};
                    continue;
                }
                ans.emplace_back(pre.first, pre.second, v);
                pre.first = v;
            }
        }
        cout << ans.size() << "\n";
        for (auto [u, v, w] : ans) cout << u << " " << v << " " << w << "\n";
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
