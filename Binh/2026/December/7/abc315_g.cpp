// https://atcoder.jp/contests/abc315/tasks/abc315_g

#include<bits/stdc++.h>
#define int long long 

using namespace std;
const int maxn = 5e5 + 5, mod = 1e9 + 7;

struct SOLVE{
    int n, a, b, c, x;

    int fl(int p, int q){
        return p / q - ((p % q != 0) && ((p < 0) != (q < 0)));
    }

    int ext(int a, int b, int &u, int &v){
        if (!b) return u = 1, v = 0, a;
        int g = ext(b, a % b, v, u);
        v -= a / b * u;
        return g;
    }

    void solve(){
        cin >> n >> a >> b >> c >> x;
        int u, v, g = ext(a, b, u, v);
        int A = a / g, B = b / g, inv = ((u % B) + B) % B, ans = 0;
        for (int k = 1; k <= n; k++){
            int r = x - c * k;
            if (r < a + b) break;
            if (r % g) continue;
            r /= g;
            int i0 = (r % B) * inv % B;
            int lo = max(1LL, -fl(-(r - B * n), A)), hi = min(n, fl(r - B, A));
            if (lo > hi) continue;
            ans += fl(hi - i0, B) - fl(lo - 1 - i0, B);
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
//    cin >> T;
    while (T--){
        SOLVE x;
        x.solve();
    }
}
