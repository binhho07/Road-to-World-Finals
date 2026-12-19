// https://codeforces.com/problemset/problem/1900/D

#include<bits/stdc++.h>
#define int long long 

using namespace std;

struct SOLVE{
    int n, p;
    string s;

    void solve(){
        cin >> n;
        vector<int> b(n);
        int ans = 0, mx = 0;
        for (int i = 0, x; i < n; i++)
            cin >> b[i], mx = max(mx, b[i]);
        vector<int> a(mx + 1), g(mx + 1), suf(mx + 2);
        for (int i = 0; i < n; i++)
            a[b[i]]++;
        for (int i = mx; i >= 1; i--)
            suf[i] = suf[i + 1] + a[i];
        for (int i = mx; i >= 1; i--){
            int sum = 0, sum2 = 0, sum3 = 0;
            for (int j = (mx / i) * i; j >= i; j -= i){
                int x = a[j]; 
                sum += x * sum2 
                    + (x * (x - 1) * (x - 2)) / 6 
                    + (x * (x - 1) / 2) * suf[j + 1];
                sum2 += x * suf[j + 1] + x * (x - 1) / 2;
                if (i != j) g[i] -= g[j]; 
            }
            g[i] += sum; 
            ans += g[i] * i; 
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
        SOLVE *x = new SOLVE();
        x -> solve();
        delete x;
    }
}
