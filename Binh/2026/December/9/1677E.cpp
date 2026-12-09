// https://codeforces.com/problemset/problem/1677/E

#include<bits/stdc++.h>
#define int long long 
#define ii pair<int,int>

using namespace std;
const int maxn = 2e5 + 5, mod = 1e9 + 7;
int N;

struct BIT{
    vector<int> b1, b2;
    void init(int n){
        b1.assign(n + 2, 0);
        b2.assign(n + 2, 0);
    }
    inline void add(vector<int> &b, int x, int v){
        for (; x <= N; x += x & -x) b[x] += v;
    }
    inline int sum(vector<int> &b, int x){
        int s = 0;
        for (; x > 0; x -= x & -x) s += b[x];
        return s;
    }
    inline void upd(int l, int r, int v){
        add(b1, l, v), add(b1, r + 1, -v);
        add(b2, l, v * (l - 1)), add(b2, r + 1, -v * r);
    }
    inline int pre(int x){
        return sum(b1, x) * x - sum(b2, x);
    }
    inline int get(int l, int r){
        return pre(r) - pre(l - 1);
    }
};

struct SOLVE{
    int n, q;
    BIT coef, cst;

    inline void turn(int l, int r, int t, int on){
        if (l > r) return;
        coef.upd(l, r, on);
        cst.upd(l, r, -on * (t - 1));
    }

    void solve(){
        cin >> n >> q;
        N = n;
        vector<int> a(n + 1), pos(n + 1), range(n + 1), where(n + 1), alive(n + 1, 0), ans(q + 1);
        vector<vector<ii>> div(n + 1), ev(n + 1), qr(n + 1);
        for (int i = 1; i <= n; i++) cin >> a[i], pos[a[i]] = i;
        for (int x = 1; x * (x + 1) <= n; x++)
            for (int y = x + 1; x * y <= n; y++)
                div[x * y].emplace_back(min(pos[x], pos[y]), max(pos[x], pos[y]));
        for (int i = 1, u, v; i <= q; i++) cin >> u >> v, qr[v].emplace_back(u, i);
        coef.init(n), cst.init(n);
        vector<int> st = {0};
        a[0] = n + 1;
        for (int i = 1; i <= n; i++){
            while (a[st.back()] < a[i]){
                int s = st.back();
                turn(range[s], where[s], i, -1);
                alive[s] = 0;
                st.pop_back();
            }
            range[i] = st.back() + 1;
            where[i] = range[i] - 1;
            alive[i] = 1;
            st.emplace_back(i);
            for (auto [pj, pi] : div[a[i]]) if (pj >= range[i]){
                if (pi <= i) where[i] = max(where[i], pj);
                else ev[pi].emplace_back(i, pj);
            }
            turn(range[i], where[i], i, 1);
            for (auto [s, pj] : ev[i]) if (alive[s]){
                int cap = min(pj, s);
                if (cap > where[s]) turn(where[s] + 1, cap, i, 1), where[s] = cap;
            }
            for (auto [l, id] : qr[i])
                ans[id] = coef.get(l, i) * i + cst.get(l, i);
        }
        for (int i = 1; i <= q; i++) cout << ans[i] << "\n";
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
