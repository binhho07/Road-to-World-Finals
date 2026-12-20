// https://codeforces.com/contest/2283/problem/F

#include<bits/stdc++.h>
#define int long long 

using namespace std;
int N;

struct SOLVE{
    int n, p;
    vector<int> seg;

    void build(int id = 1, int l = 1, int r = N){
        if (l == r) return void(seg[id] = 1);
        int mid = (l + r) / 2;
        build(id * 2, l, mid);
        build(id * 2 + 1, mid + 1, r);
        seg[id] = seg[id * 2] + seg[id * 2 + 1];
    }

    void upd(int lx, int rx, int id = 1, int l = 1, int r = N){
        if (lx > r || l > rx || seg[id] == 0) return;
        if (lx <= l && r <= rx) return void(seg[id] = 0);
        int mid = (l + r) / 2;
        upd(lx, rx, id * 2, l, mid);
        upd(lx, rx, id * 2 + 1, mid + 1, r);
        seg[id] = seg[id * 2] + seg[id * 2 + 1];
    }

    int qry(int lx, int rx, int id = 1, int l = 1, int r = N){
        if (lx > r || l > rx || seg[id] == 0) return 0;
        if (lx <= l && r <= rx) return seg[id];
        int mid = (l + r) / 2;
        return qry(lx, rx, id * 2, l, mid) + qry(lx, rx, id * 2 + 1, mid + 1, r);
    }

    void solve(){
        cin >> n;
        N = n;
        seg.resize(4 * n + 5);
        build();
        vector<vector<pair<int, int>>> events(n + 1);
        vector<int> a(n + 1), b(n + 1, 1), l(n + 1), r(n + 1);
        for (int i = 2; i <= n; i++){
            cin >> l[i] >> r[i];
            events[r[i]].emplace_back(l[i], i);
        }
        int ans = 0;
        for (int i = 1; i <= n; i++){
            if (i > 1) upd(l[i], r[i]);
            for (auto [u, v] : events[i]){
                ans += qry(u, i);
            }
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
