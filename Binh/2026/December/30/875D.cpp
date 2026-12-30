// https://codeforces.com/problemset/problem/875/D

#include<bits/stdc++.h>
#define int long long 

using namespace std;
const int maxn = 4e5 + 5, inf = 1e18;

struct SOLVE{
    int n, ans = 0, ans2 = 0;
    vector<int> a, pro, sfo;


    void dnc(int l, int r){
        if (l >= r) return;

        int mid = (l + r) / 2;

        sfo[mid + 1] = 0;
        for (int i = mid; i >= l; i--){
            sfo[i] = sfo[i + 1] | a[i];
        }

        pro[mid] = 0;
        int px = mid + 1, po = mid + 1;
        for (int i = mid + 1, mx = a[mid + 1], suf = 0; i <= r; i++){
            mx = max(mx, a[i]);
            pro[i] = pro[i - 1] | a[i];
            while (px > l && mx > a[px - 1]) px--;
            int lx = l, rx = mid, bs = px - 1;
            while (lx <= rx){
                int x = (lx + rx) / 2;
                if ((mx | sfo[x] | pro[i]) > mx)
                    lx = x + 1, bs = x;
                else rx = x - 1;
            }
            ans += max(0ll, bs - px + 1);
        }

        px = mid, po = mid;
        for (int i = mid, mx = a[mid], pre = 0; i >= l; i--){
            mx = max(mx, a[i]);
            while (px < r && mx >= a[px + 1]) px++;
            int lx = mid + 1, rx = r, bs = px + 1;
            while (lx <= rx){
                int x = (lx + rx) / 2;
                if ((mx | pro[x] | sfo[i]) > mx)
                    rx = x - 1, bs = x;
                else lx = x + 1;
            }
            ans += max(0ll, px - bs + 1);
        }

        dnc(l, mid);
        dnc(mid + 1, r);
    }

    void solve(){
        cin >> n;
        a.resize(n + 5); pro.resize(n + 5); sfo.resize(n + 5);
        for (int i = 1; i <= n; i++) cin >> a[i];
        dnc(1, n);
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
        SOLVE *x = new SOLVE();
        x -> solve();
        delete x;
    }
}
