// https://atcoder.jp/contests/panasonic2020/tasks/panasonic2020_e

#include<bits/stdc++.h>
#define int long long
#define ii tuple<int, int, int>

using namespace std;
const int maxn = 5e5 + 5;
int N;

struct SOLVE{
    int n, p, ans = 0, mod;
    vector<int> a, b;
    string s[3];
    bool com[3][3][2005];

    bool check(int u, int v, int i, int j){
        if (i + s[u].size() <= j) return 1;
        return com[u][v][j - i];
    }

    void solve(){
        memset(com, 0, sizeof com);
        for (int i = 0; i < 3; i++) cin >> s[i];
        int ans = s[0].size() + s[1].size() + s[2].size();
        for (int u = 0; u < 3; u++) for (int v = 0; v < 3; v++) if (u != v){
            for (int i = 0; i <= s[u].size(); i++){
                com[u][v][i] = 1;
                for (int j = 0; i + j < s[u].size() && j < s[v].size(); j++){
                    if (s[u][i + j] != s[v][j] && s[u][i + j] != '?' && s[v][j] != '?')
                        com[u][v][i] = 0;
                }
            }
        } 
        for (int u = 0; u < 3; u++) for (int v = 0; v < 3; v++) if (u != v){
            int w = 3 - u - v;
            // u -> v -> w
            for (int i = 0; i <= s[u].size(); i++) if (check(u, v, 0, i)) {
                for (int j = i; j <= max((int)(i + s[v].size()), (int)s[u].size()); j++) 
                        if (check(v, w, i, j) && check(u, w, 0, j)){
                            int len = max({(int)s[u].size(), 
                                    i + (int)s[v].size(),
                                    j + (int)s[w].size()});
                            ans = min(ans, len);
                        }
                
            }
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
    //cin >> T;
    while (T--){
        SOLVE x;
        x.solve();
    }
}





