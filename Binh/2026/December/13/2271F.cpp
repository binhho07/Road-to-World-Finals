// https://codeforces.com/contest/2271/problem/F

#include<bits/stdc++.h>
#define int long long 

using namespace std;
const int maxn = 5e5 + 5, mod = 1e9 + 7;

struct SOLVE{
    int n;
    vector<int> a;

    void solve(){
        cin >> n;
        a.assign(n + 2, 0);
        for (int i = 1; i <= n; i++) cin >> a[i];
        vector<int> d(n + 2, 0), st;
        for (int i = n; i >= 1; i--){
            while (st.size() && a[st.back()] < a[i]) st.pop_back();
            if (st.size() && a[st.back()] == a[i]) d[i]++, d[st.back() + 1]--;
            st.emplace_back(i);
        }
        vector<int> cov(n + 2, 0);
        int lo = 0, hi = 0;
        for (int i = 1; i <= n; i++){
            cov[i] = cov[i - 1] + d[i];
            if (!cov[i]){
                if (!lo) lo = i;
                hi = i;
            }
        }
        for (int i = 1; i <= n; i++) cov[i] = cov[i] > 0;
        if (!lo) return cout << 0 << "\n", void();

        for (int R = lo + 1, mx = 0; R <= n; R++){
            mx = max(mx, a[R]);
            if (R >= hi && a[R] == mx) return cout << 1 << "\n" << lo << " " << a[R] << "\n", void();
        }
        for (int L = hi - 1, mx = 0; L >= 1; L--){
            mx = max(mx, a[L]);
            if (L <= lo && a[L] == mx) return cout << 1 << "\n" << hi << " " << a[L] << "\n", void();
        }

        int g = lo;
        for (int i = lo; i <= hi; i++) if (a[i] > a[g]) g = i;
        int s = 0, cnt = 0;
        for (int i = lo; i <= hi; i++){
            if (a[i] == a[g]) cnt++;
            else s = max(s, a[i]);
        }
        if (cnt == 1 && !cov[g]){
            set<int> lv;
            for (int L = lo, mx = s; L >= 1; L--) if (L != g){
                mx = max(mx, a[L]);
                if (a[L] == mx) lv.emplace(a[L]);
            }
            for (int R = hi, mx = s; R <= n; R++) if (R != g){
                mx = max(mx, a[R]);
                if (a[R] == mx && lv.count(a[R])) return cout << 1 << "\n" << g << " " << a[R] << "\n", void();
            }
        }
        cout << 2 << "\n" << 1 << " " << (int)1e9 << "\n" << n << " " << (int)1e9 << "\n";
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
