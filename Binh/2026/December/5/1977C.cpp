// https://codeforces.com/problemset/problem/1977/C

#include<bits/stdc++.h>
#define int long long 

using namespace std;
const int maxn = 5e5 + 5, mod = 1e9 + 7;

struct SOLVE{
    int n, m, okay = 0;
    vector<int> a, b;

    int lcm(int x, int y){
        x /= __gcd(x, y);
        if (x > LLONG_MAX / y) return okay = 1;
        return x * y;
    }

    void solve(){
        cin >> n;
        int l = 0;
        a.resize(n);
        for (int &i : a){
            cin >> i;
            if (!l) l = i;
            else l = lcm(l, i);
        }
        int mx = *max_element(a.begin(), a.end());
        if (mx != l || okay) return cout << n << "\n", void();
        vector<pair<int, int>> d;
        for (int i = 2; i * i <= mx; i++){
            if (mx % i == 0){
                int cnt = 0;
                while (mx % i == 0){
                    mx /= i;
                    cnt++;
                }
                d.emplace_back(i, cnt);
            }
        }
        if (mx > 1) d.emplace_back(mx, 1);
        vector<int> cand = {1};
        for (auto [u, v] : d){
            int cs = cand.size();
            for (int i = 0; i < cs; i++){
                int cur = 1;
                for (int j = 0; j < v; j++){
                    cur *= u;
                    cand.emplace_back(cand[i] * cur);
                }
            }
        }
        int ans = 0;
        for (int c : cand){
            bool found = false;
            for (int i : a) if (c == i){
                found = true;
            }
            if (found) continue;
            int l = 0, cnt = 0;
            for (int i : a) if (c % i == 0){
                if (!l) l = i;
                else l = lcm(l, i);
                cnt++;
            }
            if (l == c){
                ans = max(ans, cnt);
            }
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
