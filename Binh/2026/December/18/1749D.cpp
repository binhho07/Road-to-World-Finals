// https://codeforces.com/problemset/problem/1749/D

#include<bits/stdc++.h>
#define int long long 

using namespace std;
const int maxn = 5005, mod = 998244353;

struct SOLVE{
    int n, m, flag = 0;
    string s;
    void solve(){
        cin >> n >> m;
        int gcd = 2;
        int ans = m % mod, full = m % mod, cur = m % mod, cur2 = m % mod;
        for (int i = 2; i <= n; i++){
            if (__gcd(gcd, i) == 1){
                if (!flag && gcd * i <= m){
                    gcd *= i;
                }  
                else {
                    gcd = (m + 1);   
                    flag = 1;
                }       
            }   
            cur2 = (cur2 * ((m / gcd) % mod)) % mod;
            cur = (cur * (m % mod)) % mod;
            ans = (ans + cur2) % mod;
            full = (full + cur) % mod;
        }
        cout << (full - ans + mod) % mod;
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
