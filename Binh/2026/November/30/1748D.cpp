// https://codeforces.com/contest/1748/problem/D

#include<bits/stdc++.h>
#define int long long
#define ii tuple<int, int, int>

using namespace std;
const int maxn = 5e5 + 5, mod = 1e9 + 7;
int N;

struct SOLVE{
    int n;
    void solve(){
        int a, b, d, k;
        cin >> a >> b >> d;
        for (int i = 0; i < 30; i++)
            if (d >> i & 1){
                k = i;
                break;
            }
        a = a | b;
        if (a & ((1 << k) - 1)) return cout << "-1\n", void();
        int ans = 0;
        for (int i = k; i < 60; i++)
            if ((a >> i & 1) && !(ans >> i & 1)){
                ans += d * (1ll << (i - k));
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
    cin >> T;
    while (T--){
        SOLVE x;
        x.solve();
    }
}
