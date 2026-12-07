#include<bits/stdc++.h>
#include<cassert>
#define int long long 

using namespace std;
const int maxn = 5e5 + 5, mod = 1e9 + 7;
int N;

struct SOLVE{
    int n, k;
    vector<int> p;
    vector<vector<int>> order;

    int solve(vector<pair<int, int>> &range){
        int tot = -1;
        map<int, unordered_set<int>> mp;
        for(int i = 0; i < k; i++){
            int l = range[i].first, r = range[i].second;
            // assert(tot == -1 || r - l == tot);
            tot = r - l;
            for (int j = l; j < r; j++){
                mp[order[i][j]].emplace(j - l);
            }
        }
        if (tot == 1) return order[0][range[0].first];
        for (auto [u, v] : mp){
            if (v.size() <= 2){
                // choose root

                int range1, range2;

                if (v.size() == 1) range1 = *v.begin(), range2 = tot - range1 - 1;
                else{
                    range1 = *v.begin();
                    range2 = *next(v.begin());
                    if (range1 + range2 + 1 != tot) continue;
                }
                if (min(range1, range2) == 0) continue;
                
                set<int> s[2];
                int f = 0;
                vector<int> where(k);
                for(int i = 0; i < k; i++){
                    int l = range[i].first, r = range[i].second;
                    set<int> t[2];
                    int id = 0;
                    for (int j = l; j < r; j++){
                        if (order[i][j] == u){
                            id++;
                            where[i] = j;
                            continue;
                        }
                        t[id].emplace(order[i][j]);
                    }
                    if (t[0] > t[1]) swap(t[0], t[1]);
                    if (f == 0) s[0] = t[0], s[1] = t[1], f = 1;
                    else if (s[0] != t[0] || s[1] != t[1]) f = -1;
                }                
                if (f == -1) continue;
                vector<pair<int, int>> R[2];
                for (int i = 0; i < k; i++){
                    int id = 0;
                    if (s[1].count(order[i][range[i].first])) id = 1;
                    R[id].emplace_back(range[i].first, where[i]);
                    R[id ^ 1].emplace_back(where[i] + 1, range[i].second);
                }
                int LX = solve(R[0]), RX = solve(R[1]);
                if (min(LX, RX) != 0) {
                    p[LX] = u;
                    p[RX] = u;
                    return u;
                }
            }
        }
        return 0;
    }

    void solve(){
        cin >> n >> k;
        order.resize(k, vector<int>(n));
        for (int i = 0; i < k; i++)
            for (int j = 0; j < n; j++) 
                cin >> order[i][j];
        sort(order.begin(), order.end());
        order.erase(unique(order.begin(), order.end()), order.end());
        k = order.size();
        vector<pair<int, int>> range(k, {0, n});
        p.resize(n + 1);
        int x = solve(range);
        p[x] = -1;
        for (int i  = 1; i <= n; i++) cout << p[i] << " ";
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
