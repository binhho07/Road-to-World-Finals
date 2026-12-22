// https://atcoder.jp/contests/abc208/tasks/abc208_e

#include<bits/stdc++.h>
#define int long long 

using namespace std;
const int maxn = 1e5 + 5, mod = 1e9 + 7;
int N;

struct SOLVE{
    int n, p;

    void solve(){
        string n; int k;
        cin >> n >> k;
        map<int, int> f, g;
        int prod = 1;
        for (int i = 0; i < n.size(); i++){
            int d = n[i] - '0';
            g.clear();
            for (auto [p, c] : f) for (int j = 0; j < 10; j++)
                g[min(k + 1, p * j)] += c;
            if (i) for (int j = 1; j < 10; j++) g[j]++;
            for (int j = (i == 0); j < d; j++)
                g[min(k + 1, prod * j)]++;
            prod = min(k + 1, prod * d);
            f.swap(g);
        }
        int ans = prod <= k;
        for (auto [p, c] : f)
            ans += (p <= k) * c;
        cout << ans;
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
