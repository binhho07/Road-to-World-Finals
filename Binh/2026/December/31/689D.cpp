// https://codeforces.com/problemset/problem/689/D

#include<bits/stdc++.h>
#define int long long 

using namespace std;
const int maxn = 2e5 + 5, lg2 = 18;

struct SOLVE{
    int n;
    int mx[lg2][maxn], mn[lg2][maxn];

    inline int qmax(int l, int r){
        int k = __lg(r - l + 1);
        return max(mx[k][l], mx[k][r - (1 << k) + 1]);
    }

    inline int qmin(int l, int r){
        int k = __lg(r - l + 1);
        return min(mn[k][l], mn[k][r - (1 << k) + 1]);
    }

    int first(int l, int d){
        int lx = l, rx = n, ans = n + 1;
        while (lx <= rx){
            int mid = (lx + rx) / 2;
            if (qmax(l, mid) - qmin(l, mid) >= d) ans = mid, rx = mid - 1;
            else lx = mid + 1;
        }
        return ans;
    }

    void solve(){
        cin >> n;
        for (int i = 1; i <= n; i++) cin >> mx[0][i];
        for (int i = 1; i <= n; i++) cin >> mn[0][i];
        for (int j = 1; j < lg2; j++)
            for (int i = 1; i + (1 << j) - 1 <= n; i++)
                mx[j][i] = max(mx[j - 1][i], mx[j - 1][i + (1 << (j - 1))]),
                mn[j][i] = min(mn[j - 1][i], mn[j - 1][i + (1 << (j - 1))]);
        int ans = 0;
        for (int l = 1; l <= n; l++) ans += first(l, 1) - first(l, 0);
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
//    cin >> T;
    while (T--){
        SOLVE *x = new SOLVE();
        x -> solve();
        delete x;
    }
}
