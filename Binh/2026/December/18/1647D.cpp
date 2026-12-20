// https://codeforces.com/problemset/problem/1647/D

#include<bits/stdc++.h>
#define int long long 

using namespace std;
const int maxn = 5005, mod = 998244353;

struct SOLVE{
    int n, m;
    string s;
    void solve(){
        cin >> n >> m;
        int cnt = 0, cnt2 = 0;
        while (n % m == 0){
            n /= m;
            cnt++;
        }
        map<int, int> fact;
        for (int i = 2; i * i <= n; i++){
            while (n % i == 0){
                cnt2++;
                n /= i;
                fact[i]++;
            }
        }        
        if (n > 1) cnt2++, fact[n]++;
        // cout << cnt << " " << cnt2 << "\n";
        int ans;
        if (cnt <= 1) ans = 0;
        else if (cnt2 <= 1){
            int mm = m;
            for (int i = 2; i * i <= mm; i++)
                while (mm % i == 0) mm /= i, fact[i]++;
            if (mm > 1) fact[mm]++;
            // for (auto [u, v] : fact) cout << u << " " << v << "\n";
            cnt--;
            vector<int> a(min(100ll, cnt) + 1, m);
            for (int i = 1; i <= min(100ll, cnt); i++){
                for (auto& [u, v] : fact){
                    while (v){
                        int nxt = a[i] * u;
                        if (__gcd(nxt / m, m) == m) break;
                        v--;
                        a[i] *= u;
                        // cout << "geti\n";
                    }
                }
            }
            int flag = 1;
            for (auto [u, v] : fact){
                if (v) flag = 0;
            }
            ans = flag;
        }
        else ans = 1;
        cout << (ans ? "YES\n" : "NO\n");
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
