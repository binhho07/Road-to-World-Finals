// https://codeforces.com/contest/2040/problem/D

#include<bits/stdc++.h>

using namespace std;
const int maxn = 5e5 + 5;
int N;

struct SOLVE{
    int n, k;
    int cant = 0;
    vector<int> add, a, mx;
    vector<vector<int>> adj;
    unordered_set<int> s;

    void dfs(int x = 1, int p = 0){
        a[x] = 1;
        int cur = 0;
        for (int i : adj[x]) if (i != p){
            dfs(i, x);
            if (cur == 0) cur = 1;
            else if (cur == 1) cur = 4;
            else cur += 2;
            add[i] += cur;
        }
    }

    void down(int x = 1, int p = 0){
        add[x] += add[p];
        while (s.count(a[x] + add[x])){
            if (p > 0 && (a[x] + add[x] - a[p]) & 1)
                add[x]++;
            add[x] += 2;
        }
        a[x] += add[x];
        s.emplace(a[x]);
        for (int i : adj[x]) if (i != p){
            down(i, x);
        }
    }

    void order(int x = 1, int p = 0){
        mx[x] = 1;
        int cur = 0;
        for (int i : adj[x]) if (i != p) {
            if (cur == 0) cur = 1;
            else if (cur == 1) cur = 4;
            else cur += 2;
            order(i, x);
            mx[x] = max(mx[x], mx[i] + cur);
        }
        sort(adj[x].begin(), adj[x].end(), [&](int i, int j){
            return mx[i] < mx[j];
        });
    }
    
    void solve(){
        cin >> n;
        adj.resize(n + 1);
        a.resize(n + 1);
        mx.resize(n + 1);
        add.resize(n + 1);
        for (int i = 1, u, v; i < n; i++)
            cin >> u >> v,
            adj[u].emplace_back(v),
            adj[v].emplace_back(u);
        order();
        dfs();
        down();
        for (int i = 1; i <= n; i++)
            cout << a[i] << " ";
        cout << "\n";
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
