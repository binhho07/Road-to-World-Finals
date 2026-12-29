// https://codeforces.com/problemset/problem/1849/E

#include<bits/stdc++.h>
#define int long long 

using namespace std;
const int maxn = 1e6 + 5, mod = 1e9 + 7;

struct SOLVE{
    int n, ans = 0;
    vector<int> a, rmx, rmn, cnt;

    void dnc(int l, int r){
        if (l >= r) return;
        int mid = (l + r) / 2;

        for (int j = mid + 1, mx = j, mn = j; j <= r; j++){
            if (a[j] > a[mx]) mx = j;
            if (a[j] < a[mn]) mn = j;
            rmx[j] = a[mx], rmn[j] = a[mn];
            cnt[j] = (j > mid + 1 ? cnt[j - 1] : 0) + (mx > mn);
        }

        for (int i = mid, mx = i, mn = i, p1 = mid + 1, p2 = mid + 1; i >= l; i--){
            if (a[i] > a[mx]) mx = i;
            if (a[i] < a[mn]) mn = i;
            while (p1 <= r && rmx[p1] < a[mx]) p1++;
            while (p2 <= r && rmn[p2] > a[mn]) p2++;
            int lo = min(p1, p2), hi = max(p1, p2);
            if (mx > mn) ans += lo - (mid + 1);
            if (p1 < p2) ans += p2 - p1;
            if (hi <= r) ans += cnt[r] - (hi > mid + 1 ? cnt[hi - 1] : 0);
        }

        dnc(l, mid);
        dnc(mid + 1, r);
    }

    void solve(){
        cin >> n;
        a.resize(n + 1), rmx.resize(n + 1), rmn.resize(n + 1), cnt.resize(n + 1);
        for (int i = 1; i <= n; i++) cin >> a[i];
        dnc(1, n);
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
//    cin >> T;
    while (T--){
        SOLVE *x = new SOLVE();
        x -> solve();
        delete x;
    }
}
