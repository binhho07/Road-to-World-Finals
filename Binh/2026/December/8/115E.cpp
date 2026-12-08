// https://codeforces.com/problemset/problem/115/E

#include<bits/stdc++.h>
#define int long long 

using namespace std;
const int maxn = 5e5 + 5, mod = 1e9 + 7;
int N;

struct SOLVE{
    int n, k;

    struct node{
        int mx, lz;
        node(){
            mx = 0;
            lz = 0; 
        }
    };

    vector<node> seg;

    void down(int id){
        if (!seg[id].lz) return;
        change(id * 2, seg[id].lz);
        change(id * 2 + 1, seg[id].lz);
        seg[id].lz = 0;
    }

    void change(int id, int val){
        seg[id].mx += val;
        seg[id].lz += val;
    }

    void upd(int lx, int rx, int val, int id = 1, int l = 1, int r = N){
        if (lx > r || l > rx) return;
        if (lx <= l && r <= rx) return change(id, val);
        down(id);
        int mid = (l + r) / 2;
        upd(lx, rx, val, id * 2, l, mid);
        upd(lx, rx, val, id * 2 + 1, mid + 1, r);
        seg[id].mx = max(seg[id * 2].mx, seg[id * 2 + 1].mx);
    }

    int get(int lx, int rx, int id = 1, int l = 1, int r = N){
        if (lx > r || l > rx) return 0;
        if (lx <= l && r <= rx) return seg[id].mx;
        down(id);
        int mid = (l + r) / 2;
        return max(get(lx, rx, id * 2, l, mid), 
            get(lx, rx, id * 2 + 1, mid + 1, r));
    }


    void solve(){
        cin >> n >> k;
        N = n;
        vector<int> a(n + 1), dp(n + 1);
        vector<vector<pair<int, int>>> events(n + 1);
        seg.resize(4 * n + 5);
        for (int i = 1; i <= n; i++) cin >> a[i];
        for (int i = 1; i <= k; i++) {
            int u, v, w; cin >> u >> v >> w;
            events[v].emplace_back(u, w);
        }
        int ans = 0;
        for (int i = 1; i <= n; i++){
            upd(1, i, -a[i]);
            for (auto [u, v] : events[i]){
                upd(1, u, v);
            }
            dp[i] = max(dp[i - 1], get(1, i));
            if (i < n) upd(i + 1, i + 1, dp[i]);
        }
        cout << dp[n];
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
