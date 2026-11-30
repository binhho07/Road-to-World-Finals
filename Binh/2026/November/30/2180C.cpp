// https://codeforces.com/contest/2180/problem/C

#include<bits/stdc++.h>
#define int long long
#define ii tuple<int, int, int>

using namespace std;
const int maxn = 5e5 + 5, mod = 1e9 + 7;
int N;

struct SOLVE{
    int n, p, ans = 0;

    void pr(int x){
        string s = "";
        for (int i = 4; i >= 0; i--)
            s += (char)((x >> i & 1) + '0');
        cout << s << " ";
    }

    void solve(){
        int n, k;
        cin >> n >> k;
        if (k & 1){
            for (int i = 1; i <= k; i++)
                cout << n << " ";
            cout << "\n";
            return;
        }
        vector<int> ans(k, 0), bit;
        for (int i = 0; i < k; i++) ans[i] = n;
        for (int i = 31; i >= 0; i--)
            if (n >> i & 1){
                bit.emplace_back(i);
            }
        int id = 0;
        for (int i : bit){
            if (id == k) id = 0;
            ans[id] ^= (1ll << i);
            id++;
        }
        for (int i = 0; i <= 31; i++){
            if (n >> i & 1) continue;
            int last = 0, cnt = 0;
            for (int j = 0; j < k; j++)
                if ((ans[j] ^ (1ll << i)) <= n){
                    cnt++;
                    ans[j] ^= (1ll << i);
                    last = j;
                }
            if (cnt & 1){
                ans[last] ^= (1ll << i);
            }
        }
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
