#include<bits/stdc++.h>
#define int long long 

using namespace std;
const int maxn = 5e5 + 5, mod = 1e9 + 7;
int N;

struct SOLVE{
    int n;

    void solve(){
        cin >> n;
        vector<int> a(n), p(n), q(n);
        for (int i = 0, x; i < n; i++)
            cin >> x, a[x - 1] = i;
        set<int> cand;
        for (int i = 0; i < n; i++) cand.emplace(i);
        auto it = cand.begin();
        for (int i = 0; i < n; i++){
            if (cand.empty()) return cout << "Impossible\n", void();
            if (it == cand.end()) it = cand.begin();
            int cnt = 0;
            while (((*it) == i || (*it) == a[i])){
                it++;
                if (it == cand.end()) it = cand.begin();
                cnt++;
                if (cnt > 10) break;
            }
            if (cnt > 10){
                int c = *cand.begin(), j = 0;
                while (j < i && (q[j] == i || q[j] == a[i] || c == j || c == a[j])) j++;
                if (j == i) return cout << "Impossible\n", void();
                q[i] = q[j], p[q[i]] = a[i];
                q[j] = c, p[c] = a[j];
                cand.erase(c);
                it = cand.begin();
                continue;
            }
            it++;
            q[i] = *(prev(it));
            p[*prev(it)] = a[i];
            cand.erase(prev(it));
        }
        cout << "Possible\n";
        for (int i : p) cout << i + 1 << " "; cout << "\n";
        for (int i : q) cout << i + 1 << " "; cout << "\n";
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
