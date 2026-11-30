// https://codeforces.com/contest/1922/problem/E

#include<bits/stdc++.h>
#define int long long
#define ii tuple<int, int, int>

using namespace std;
const int maxn = 5e5 + 5, mod = 1e9 + 7;
int N;

struct SOLVE{
    int n, p, ans = 0;
    vector<int> a, b;

    void solve(){
        int x; cin >> x;
        vector<int> events;
        while (x > 1){
            events.emplace_back(x % 2);
            if (x % 2 == 0){
                x /= 2;
            }
            else x--;
        }
        reverse(events.begin(), events.end());
        vector<int> ans;
        int cp = 0, cn = 0;
        for (int i : events){
            if (i) ans.emplace_back(--cn);
            else ans.emplace_back(++cp);
        }
        cout << ans.size() << "\n";
        for (int i : ans) cout << i << " ";
        cout << "\n";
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
