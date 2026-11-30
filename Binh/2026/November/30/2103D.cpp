// https://codeforces.com/contest/2103/problem/D

#include<bits/stdc++.h>
#define int long long
#define ii tuple<int, int, int>

using namespace std;
const int maxn = 5e5 + 5, mod = 1e9 + 7;
int N;

struct SOLVE{
    int n, p, ans = 0;
    vector<int> f;
    void upd(int x){
        for (int i = x; i <= n; i += i & -i)
            f[i]++;
    }

    int get(int l, int r){
        if (l > r) return 0;
        l--;
        int ans = 0;
        for (int i = r; i > 0; i -= i & -i)
            ans += f[i];
        for (int i = l; i > 0; i -= i & -i)
            ans -= f[i];
        return ans;
    }

    void solve(){
        cin >> n;
        f.resize(n + 1);
        vector<int> a(n + 1), ans(n + 1);
        vector<vector<int>> layer(n + 1);
        for (int i = 1; i <= n; i++){
            cin >> a[i];
            if (a[i] == -1) continue;
            layer[a[i]].emplace_back(i);
        }
        int r = n, l = 1;
        for (int i = 1; i <= n; i++){
            vector<vector<int>> seg;
            for (int j : layer[i])
                if (seg.size() && get(seg.back().back() + 1, j - 1) == (j - seg.back().back() - 1))
                    seg.back().emplace_back(j);
                else seg.push_back({j});
            if (seg.empty()) continue;
            int mx = seg.back().back();
            int cur, d;
            if (i & 1) cur = r, d = -1;
            else cur = l, d = 1;
            for (auto v : seg){
                if (get(v.back() + 1, n) == (n - v.back())){
                    reverse(v.begin(), v.end());
                }
                for (int j : v) if (a[j] == i)
                        ans[j] = cur,
                        cur += d,
                        upd(j);
            }
            if (i & 1) r = cur;
            else l = cur;
        }
        for (int i = 1; i <= n; i++) if (a[i] == -1) ans[i] = l;
        for (int i = 1; i <= n; i++) cout << ans[i] << " ";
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
