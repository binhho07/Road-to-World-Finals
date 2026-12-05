// https://codeforces.com/contest/432/problem/C

#include<bits/stdc++.h>
#define int long long 

using namespace std;
const int maxn = 5e5 + 5, mod = 1e9 + 7;
int N = 5000;
int p[maxn], cp[maxn];

struct SOLVE{
    int n;
    vector<pair<int, int>> ans;
    vector<int> a, pos;

    void sieve(){
        for (int i = 2; i < maxn; i++) if (!p[i])
            for (int j = i * 2; j < maxn; j += i)
                p[j] = 1;
    }

    void swapping(int x, int y){
        while (y > x){
            int len = y - x + 1;
            int step = cp[len];
            int to = y - step + 1;
            swap(a[y], a[to]);
            swap(pos[a[y]], pos[a[to]]);
            ans.emplace_back(to, y);
            y = to;
        }
    }

    void solve(){
        sieve();
        cin >> n;
        a.resize(n + 1);
        pos.resize(n + 1);
        for (int i = 1; i <= n; i++) cin >> a[i], pos[a[i]] = i;
        for (int i = 2, cur; i < maxn; i++){
            if (!p[i]) cur = i;
            cp[i] = cur;
        }
        for (int i = 1; i <= n; i++){
            if (i == pos[i]) continue;
            int x = i, y = pos[i];
            if (x > y) swap(x, y);
            swapping(x, y);
        }
        cout << ans.size() << "\n";
        for (auto [u, v] : ans) cout << u << " " << v << "\n";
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
