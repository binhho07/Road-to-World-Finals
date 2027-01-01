// https://codeforces.com/problemset/problem/2045/I

#include<bits/stdc++.h>
#define int long long 

using namespace std;
const int maxn = 1e5 + 5, inf = 1e18;
int N;

struct SOLVE{
    int n, M, ans = 0;
    vector<int> f;

    void upd(int x, int val){
        for (int i = x; i <= n; i += i & -i)
            f[i] += val;
    }

    int qry(int r){
        int ans = 0;
        for (int i = r; i > 0; i -= i & -i)
            ans += f[i];
        return ans;
    }

    void solve() {
        cin >> n >> M;
        N = n;
        f.resize(n + 1);
        map<int, int> mp;
        for (int i = 1; i <= n; i++) {
            int x;
            cin >> x;
            if (mp.count(x)){
                upd(mp[x], -1);
                ans += qry(i) - qry(mp[x] - 1);
            }
            else ans += M - 1;
            mp[x] = i;
            upd(i, 1);
        }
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
