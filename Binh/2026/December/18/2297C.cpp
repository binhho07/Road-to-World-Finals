// https://codeforces.com/problemset/problem/2297/C

#include<bits/stdc++.h>
#define int long long 

using namespace std;
const int maxn = 5005, mod = 998244353;

struct SOLVE{
    int n;
    string s;
    
    void solve(){
        cin >> n;
        int ans;
        if (n == 1) ans = 1;
        else if (n % 4 == 3) ans = 0;
        else if (n % 4 == 0) ans = 1;
        else ans = 2;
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
