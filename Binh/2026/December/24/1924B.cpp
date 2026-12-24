// https://codeforces.com/contest/1924/problem/B

#include<bits/stdc++.h>
#define int long long 
#define ull unsigned long long

using namespace std;
const int maxn = 3e5 + 5, mod = 1e9 + 7;
int N;

struct SOLVE{
    int n, m, q;
    ull seg[4 * maxn], la[4 * maxn], lb[4 * maxn], init[maxn];

    inline ull sumi(int l, int r){
        return (ull)(l + r) * (r - l + 1) / 2;
    }

    inline void change(int id, int l, int r, ull a, ull b){
        seg[id] += a * (r - l + 1) + b * sumi(l, r);
        la[id] += a, lb[id] += b;
    }

    inline void down(int id, int l, int r){
        if (!la[id] && !lb[id]) return;
        int mid = (l + r) / 2;
        change(id * 2, l, mid, la[id], lb[id]);
        change(id * 2 + 1, mid + 1, r, la[id], lb[id]);
        la[id] = lb[id] = 0;
    }

    void build(int id = 1, int l = 1, int r = N){
        if (l == r) return seg[id] = init[l], void();
        int mid = (l + r) / 2;
        build(id * 2, l, mid);
        build(id * 2 + 1, mid + 1, r);
        seg[id] = seg[id * 2] + seg[id * 2 + 1];
    }

    void upd(int lx, int rx, ull a, ull b, int id = 1, int l = 1, int r = N){
        if (lx > rx || lx > r || l > rx) return;
        if (lx <= l && r <= rx) return change(id, l, r, a, b);
        down(id, l, r);
        int mid = (l + r) / 2;
        upd(lx, rx, a, b, id * 2, l, mid);
        upd(lx, rx, a, b, id * 2 + 1, mid + 1, r);
        seg[id] = seg[id * 2] + seg[id * 2 + 1];
    }

    ull get(int lx, int rx, int id = 1, int l = 1, int r = N){
        if (lx > r || l > rx) return 0;
        if (lx <= l && r <= rx) return seg[id];
        down(id, l, r);
        int mid = (l + r) / 2;
        return get(lx, rx, id * 2, l, mid) + get(lx, rx, id * 2 + 1, mid + 1, r);
    }

    void solve(){
        cin >> n >> m >> q;
        N = n;
        vector<int> x(m);
        map<int, int> hb;
        for (int &i : x) cin >> i;
        for (int i = 0, v; i < m; i++) cin >> v, hb[x[i]] = v;
        for (auto it = hb.begin(); next(it) != hb.end(); it++){
            auto [L, vl] = *it;
            int R = next(it) -> first;
            for (int i = L + 1; i < R; i++) init[i] = vl * (R - i);
        }
        build();
        for (int t, a, b; q--;){
            cin >> t >> a >> b;
            if (t == 1){
                auto it = hb.lower_bound(a);
                int R = it -> first;
                auto [L, vl] = *prev(it);
                upd(L + 1, a, -(ull)(vl * (R - a)), 0);
                upd(a + 1, R - 1, (ull)((b - vl) * R), -(ull)(b - vl));
                hb[a] = b;
            }
            else cout << (int)get(a, b) << "\n";
        }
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
