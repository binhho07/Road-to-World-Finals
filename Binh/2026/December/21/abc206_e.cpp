// https://atcoder.jp/contests/abc206/tasks/abc206_e

#include<bits/stdc++.h>
#define int long long 

using namespace std;
int N;

struct SOLVE{
    int n, p;

    void solve(){
        int L, R; cin >> L >> R;
        vector<int> a(R + 1), g(R + 1);
        for (int i = L; i <= R; i++)
            a[i]++;
        int ans = 0;
        for (int i = R; i >= 2; i--){
            int cnt = 0;
            for (int j = i * 2; j <= R; j += i){
                g[i] -= g[j];
                cnt += a[j];
            }            
            ans += g[i] + cnt * (cnt - 1);
            cnt += a[i];
            g[i] += cnt * (cnt - 1);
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
