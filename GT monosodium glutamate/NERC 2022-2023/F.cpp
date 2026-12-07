#include<bits/stdc++.h>
#define int long long 

using namespace std;
const int maxn = 5e5 + 5, mod = 1e9 + 7;
int N;

struct SOLVE{
    int n, a, b;

    void solve(){
        cin >> n >> a >> b;
        if (n == 1) return cout << (a == b) << "\n" << a << ":" << b << "\n", void();
        int p = min(a, n - (b > 0)), q = min(b, n - p);
        vector<pair<int, int>> res(n);
        for (int i = 0; i < p + q;  i++) {
            if (i < p) res[i] = {1, 0};
            else res[i] = {0, 1};
        }
        if (p) res[0].first += a - p;
        if (q) res[p].second += b - q;

        cout << n - p - q << "\n";
        for (auto [x, y] : res) cout << x << ":" << y << "\n";    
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
