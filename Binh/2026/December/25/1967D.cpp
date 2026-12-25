// https://codeforces.com/contest/1967/problem/D

#include<bits/stdc++.h>
#define int long long 
#define ull unsigned long long

using namespace std;
const int maxn = 3e5 + 5, mod = 1e9 + 7;
int N;

struct SOLVE{
    int n, m, q;
    int cnt_cc, euler_tour;
    vector<int> a, b, vis, cycle, pre, cc, in, out;
    vector<int> cycle_len, head, dep, order;
    vector<vector<int>> radj;

    void init(){
        a.resize(n + 1);
        b.resize(m + 1);
        vis.resize(m + 1);
        pre.resize(m + 1);
        cc.resize(m + 1);
        in.resize(m + 1);
        out.resize(m + 1);
        radj.resize(m + 1);
        cycle_len.resize(m + 1);
        head.resize(m + 1);
        dep.resize(m + 1);
        order.resize(m + 1);;
    }

    void dfs(int x){
        if (cycle.size()) return;
        vis[x] = 1;
        if (vis[b[x]]){
            int cur = x;
            while (cur && cur != b[x]){
                
                cycle.emplace_back(cur);
                cur = pre[cur];
            }
            cycle.emplace_back(cur);
            reverse(cycle.begin(), cycle.end());
            return;
        }
        pre[b[x]] = x;
        dfs(b[x]);
    }

    void dfs_branch(int x){
        //cout << x << " branch\n";
        vis[x] = 1;
        cc[x] = cnt_cc;
        in[x] = ++euler_tour;
        for (int i : radj[x])
            dep[i] = dep[x] + 1,
            head[i] = head[x],
            dfs_branch(i);
        out[x] = euler_tour;
    }

    int get_distance(int from, int to){
        if (from == to) return 0;
        if (cc[from] != cc[to]) return (int)1e9;
        if (vis[from] == 2 && vis[to] == 1) return (int)1e9;
        if (vis[from] == 2 && vis[to] == 2){
            if (order[from] < order[to])
                return order[to] - order[from];
            return cycle_len[cc[from]] - order[from] + order[to];
        }
        if (vis[from] == 1 && vis[to] == 2){
            return dep[from] + get_distance(head[from], to) + 1;
        }
        if (in[to] <= in[from] && out[from] <= out[to]){
            return dep[from] - dep[to];
        }
        return (int)1e9;
    }

    bool check(int x){
        int pt = 1;
        for (int i = 1; i <= n; i++){
            while (pt <= m && get_distance(a[i], pt) > x)
                pt++;
            if (pt > m) return false;
        }
        return true;
    }

    void solve(){
        cin >> n >> m;
        init();
        for (int i = 1; i <= n; i++)
            cin >> a[i];
        for (int i = 1; i <= m; i++)
            cin >> b[i], radj[b[i]].emplace_back(i);
        for (int i = 1; i <= m; i++){
            if (vis[i]) continue;
            cycle.clear();
            dfs(i);
            ++cnt_cc;
            int cnt_cycle = 0;
            for (int j : cycle) 
                vis[j] = 2, 
                cc[j] = cnt_cc, 
                order[j] = ++cnt_cycle;
            cycle_len[cnt_cc] = cycle.size();
            for (int j : cycle)
                for (int k : radj[j]) if (vis[k] != 2) {
                    head[k] = j;
                    dfs_branch(k);
                }
        }
        int l = 0, r = m, ans = -1;
        while (l <= r){
            int mid = (l + r) / 2;
            if (check(mid)) ans = mid, r = mid - 1;
            else l = mid + 1;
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
        SOLVE *x = new SOLVE();
        x -> solve();
        delete x;
    }
}
