// https://codeforces.com/problemset/problem/1691/D

#include<bits/stdc++.h>
#define int long long 

using namespace std;
const int maxn = 4e5 + 5, inf = 1e18;
int N;

struct SOLVE{
    int n, ans = 0, ans2 = 0;
    vector<int> a, lz, seg;

    void change(int id, int val){
        lz[id] += val;
        seg[id] += val;
    }

    void down(int id){
        if (lz[id] == 0) return;
        change(id * 2, lz[id]);
        change(id * 2 + 1, lz[id]);
        lz[id] = 0;
    }

    void upd(int lx, int rx, int val, int id = 1, int l = 1, int r = N){
        // if (id == 1) cout << lx << " " << rx << " " << val << " UPD\n";
        if (lx > r || l > rx) return;
        if (lx <= l && r <= rx) return change(id, val);
        down(id);
        int mid = (l + r) / 2;
        upd(lx, rx, val, id * 2, l, mid);
        upd(lx, rx, val, id * 2 + 1, mid + 1, r);
        seg[id] = max(seg[id * 2], seg[id * 2 + 1]);
    }

    void solve(){
        cin >> n;
        N = n;
        a.resize(n + 5); seg.resize(4 * n + 5); lz.resize(4 * n + 5);
        a[0] = inf;
        vector<int> st = {0};
        int ans = 1;
        for (int i = 1; i <= n; i++) {
            cin >> a[i];
            if (ans == 0) continue;
            upd(1, i, a[i]);
            while (a[st.back()] <= a[i]){
                upd(st.end()[-2] + 1, st.back(), a[st.back()]);
                // cout << i << " " << st.end()[-2] + 1
                //  << " " << st.back() << " " << seg[1] << " sys\n";
                st.pop_back();
            }
            upd(st.back() + 1, i, -a[i]);
            st.emplace_back(i);
            if (seg[1] > 0) ans = 0;
        }
        cout << (ans ? "YES\n" : "NO\n");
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
