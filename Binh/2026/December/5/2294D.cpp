// https://codeforces.com/contest/2294/problem/D

#include<bits/stdc++.h>
#define int long long 

using namespace std;
const int maxn = 5e5 + 5, mod = 1e9 + 7;

struct SOLVE{
    int n;
    vector<int> a;
    void solve(){
        cin >> n;
        a.resize(n);
        for (int &i : a) cin >> i;
        vector<int> f(1 << 7, n + 1);
        f[0] = 0;
        int res = 0;
        for (int i = 0; i < n; i++)
            for (int j = 0; j < 1 << 7; j++){
                if (f[j] + 1 < f[j | a[i]]){
                    f[j | a[i]] = f[j] + 1;
                }
            }        
        int k = n;
        for (int mask = 0; mask < 1 << 7; mask++){
            int F = 0, cnt = 0;
            for (int x : a) if (x & ~mask) F |= x, cnt++;
            for (int j = mask;; j = (j - 1) & mask){
                if ((F | j) > mask) k = min(k, cnt + f[j]);
                if (!j) break;
            }
        }
        cout << n - k << "\n";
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
