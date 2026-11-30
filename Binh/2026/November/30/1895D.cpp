// https://codeforces.com/contest/1895/problem/D

#include<bits/stdc++.h>
#define int long long
#define ii tuple<int, int, int>

using namespace std;
const int maxn = 5e5 + 5, mod = 1e9 + 7;
int N;

struct SOLVE{
    int n, p, ans = 0;
    vector<int> a, b;

    struct node{
        vector<int> c;
        bool mark;
        node(){
            c.resize(2, 0);
            mark = false;
        }
    };

    vector<node> T{1};

    void add(int x){
        int cur = 0;
        for (int i = 19; i >= 0; i--){
            int nxt = x >> i & 1;
            if (!T[cur].c[nxt]) {
                T[cur].c[nxt] = T.size();
                T.emplace_back(node());
            }
            cur = T[cur].c[nxt];
            T[cur].mark = true;
        }
    }

    int get(int x){
        int cur = 0;
        int ans = 0;
        for (int i = 19; i >= 0; i--){
            int nxt = (x >> i & 1) ^ 1;
            ans += 1 << i;
            if (!T[cur].c[nxt]) {
                nxt ^= 1;
                ans -= 1 << i;
            }
            cur = T[cur].c[nxt];
        }
        return ans;
    }

    void solve(){
        cin >> n;
        vector<int> a(n);
        for (int i = 1; i < n; i++){
            cin >> a[i];
            a[i] ^= a[i - 1];
            add(a[i]);
        }
        for (int i = 0; i < n; i++){
            if (get(i) >= n) continue;
            cout << i;
            for (int j = 1; j < n; j++)
                cout << " " << (i ^ a[j]);
            break;
        }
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
