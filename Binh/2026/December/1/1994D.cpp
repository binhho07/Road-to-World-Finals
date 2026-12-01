// https://codeforces.com/contest/1994/problem/D

#include<bits/stdc++.h>
#define int long long

using namespace std;
const int maxn = 5e5 + 5;
int N;

struct SOLVE{
    int n, k;
    vector<int> p, a;

    int fp(int u){
        return p[u] < 0 ? u : p[u] = fp(p[u]);
    }

    void unionize(int u, int v){
        if ((u = fp(u)) == (v = fp(v))) return;
        if (p[u] > p[v]) swap(u, v);
        p[u] += p[v];
        p[v] = u;
    }
    
    void solve(){
        cin >> n;
        p.resize(n + 1, -1);
        a.resize(n + 1);
        vector<pair<int, int>> ans;
        for (int i = 1; i <= n; i++) cin >> a[i];
        for (int mod = n - 1; mod >= 1; mod--){
            vector<vector<int>> cc(n + 1);
            for (int i = 1; i <= n; i++)
                cc[fp(i)].emplace_back(i);
            vector<int> m(mod);
            bool found = false;
            for (int i = 1; i <= n; i++){
                for (int j : cc[i]){
                    if (m[a[j] % mod]){
                        found = true;
                        ans.emplace_back(j, m[a[j] % mod]);
                        unionize(j, m[a[j] % mod]);
                        break;
                    }
                }
                if (found) break;
                for (int j : cc[i]){
                    if (!m[a[j] % mod])
                        m[a[j] % mod] = j;
                }
            }
        }
        reverse(ans.begin(), ans.end());
        cout << "YES\n";
        for (auto [u, v] : ans) cout << u << " " << v << "\n";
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
