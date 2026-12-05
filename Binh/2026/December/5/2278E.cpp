// https://codeforces.com/problemset/problem/2278/E

#include<bits/stdc++.h>
#define int long long 

using namespace std;
const int maxn = 5e5 + 5, mod = 1e9 + 7;

struct SOLVE{
    int n;
    vector<int> a;
    vector<int> od, ev;
    void solve(){
        cin >> n;
        a.resize(n + 1);
        int sum = 0;
        for (int i = 1; i <= n; i++){
            cin >> a[i];
            sum += a[i];
            if (i & 1) od.emplace_back(a[i]);
            else ev.emplace_back(a[i]);
        }
        sort(od.begin(), od.end());
        sort(ev.begin(), ev.end());
        for (int k = 0; k < (int)min(od.size(), ev.size()) && od[k] + ev[k] < 0; k++)
            sum -= 2 * (od[k] + ev[k]);
        cout << sum << "\n";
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
