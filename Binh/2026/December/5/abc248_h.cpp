// https://atcoder.jp/contests/abc248/tasks/abc248_h

#include<bits/stdc++.h>
#define int long long 

using namespace std;
const int maxn = 5e5 + 5, mod = 1e9 + 7;
int N;

struct SOLVE{
    int n, k;

    struct node{
        int mn, lz;
        int c[4];
        node(){
            mn = maxn;
            lz = 0;
            memset(c, 0, sizeof c);
            c[0] = 1;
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
        seg[id].mn += val;
        seg[id].lz += val;
    }

    node merge(node& a, node& b){
        node x;
        x.mn = min(a.mn, b.mn);
        x.c[0] = 0;
        for (int i = 0; i < 4; i++){
            if (a.mn + i - x.mn < 4) x.c[a.mn + i - x.mn] += a.c[i];
            if (b.mn + i - x.mn < 4) x.c[b.mn + i - x.mn] += b.c[i];
        }
        return x;
    }


    void upd(int lx, int rx, int val, int id = 1, int l = 1, int r = N){
        if (lx > r || l > rx) return;
        if (lx <= l && r <= rx) return change(id, val);
        down(id);
        int mid = (l + r) / 2;
        upd(lx, rx, val, id * 2, l, mid);
        upd(lx, rx, val, id * 2 + 1, mid + 1, r);
        seg[id] = merge(seg[id * 2], seg[id * 2 + 1]);
    }

    int get(int pos, int id = 1, int l = 1, int r = N){
        if (l == r) return seg[id].mn;
        down(id);
        int mid = (l + r) / 2;
        if (pos <= mid) return get(pos, id * 2, l, mid);
        return get(pos, id * 2 + 1, mid + 1, r);
    }

    // max(l, r) - min(l, r) - (R - L)

    void solve(){
        cin >> n >> k;
        N = n;
        vector<int> a(n + 1);
        seg.resize(4 * n + 5);
        for (int i = 1; i <= n; i++) cin >> a[i];
        vector<int> smn, smx;
        smn.emplace_back(0);
        smx.emplace_back(0);
        int ans = 0;
        for (int i = 1; i <= n; i++){

            // set to zero
            upd(i, i, -maxn);

            // update - (R - L)
            upd(1, i - 1, -1);

            // update min
            {
                int pre_min = 0, where = i;
                while (smn.back() != 0 && a[smn.back()] > a[i]) {
                    upd(smn.back() + 1, where, pre_min);
                    pre_min = a[smn.back()];
                    where = smn.back();
                    smn.pop_back();
                }
                upd(smn.back() + 1, where, pre_min);
                upd(smn.back() + 1, i, -a[i]);
                smn.emplace_back(i);
            }

            // update max
            {
                int pre_max = 0, where = i;
                while (smx.back() != 0 && a[smx.back()] < a[i]) {
                    upd(smx.back() + 1, where, -pre_max);
                    pre_max = a[smx.back()];
                    where = smx.back();
                    smx.pop_back();
                }
                upd(smx.back() + 1, where, -pre_max);
                upd(smx.back() + 1, i, a[i]);
                smx.emplace_back(i);
            }

            for (int i = 0; i <= k; i++)
                if (seg[1].mn + i <= k) ans += seg[1].c[i];
        }
        cout << ans;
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
