// https://codeforces.com/problemset/problem/1744/F

#include<bits/stdc++.h>
#include <cassert>
#define int long long 

using namespace std;
const int maxn = 1e6 + 5, mod = 998244353;
int N;
struct SOLVE{
    int n, p;

    int overlap(int lx, int rx, int l, int r){
        return max(min(r, rx) - max(l, lx) + 1, 0ll);
    }

    int sum_overlap(int lx, int rx, int l, int r){
        r = min(r, rx);
        l = max(l, lx);
        if (l > r) return 0;
        return (r - l + 1) * (r + l) / 2;
    }

    int get(int l, int r, int u, int v, int lx, int rx){
        //ans += max(0ll, min(u, r - len) - max(l, v - len)) with lx <= len <= rx

        int ans = 0;

        // case u - l
        // u <= r - len && l >= v - len
        // v - l <= len <= r - u
        ans += max(0ll, overlap(v - l, r - u, lx, rx) * (u - l));

        // case u - (v - len)
        // u > v - len -> len > v - u
        // u <= r - len && l < v - len
        // len <= r - u
        // len < v - l
        // len <= min(r - u, v - l - 1)
        if (overlap(v - u + 1, min(r - u, v - l - 1), lx, rx) > 0)
            ans += max(0ll, overlap(v - u + 1, min(r - u, v - l - 1), lx, rx) * (u - v) 
                + sum_overlap(v - u + 1, min(r - u, v - l - 1), lx, rx));

        // case r - len - l
        // r - len - l > 0 -> len < r - l
        // u > r - len && l >= v - len
        // r - u < len && v - l <= len
        // len >= max(r - u + 1, v - l)
        if (overlap(max(v - l, r - u + 1), r - l - 1, lx, rx) > 0)
            ans += max(0ll, overlap(max(v - l, r - u + 1), r - l - 1, lx, rx) * (r - l)
                - sum_overlap(max(v - l, r - u + 1), r - l - 1, lx, rx));

        // case r - len - (v - len) = r - v
        // u > r - len && v - len > l
        // r - u < len && len < v - l
        // r - u + 1 <= len <= v - l - 1
        ans += max(0ll, overlap(r - u + 1, v - l - 1, lx, rx) * (r - v));
        return ans;
    }

    void solve(){
        cin >> n;
        vector<int> a(n), pos(n);
        for (int i = 0; i < n; i++)
            cin >> a[i], pos[a[i]] = i + 1;
        int u = pos[0], v = u;
        int ans = 0;
        for (int mex = 1; mex <= n; mex++){
            u = min(u, pos[mex - 1]);
            v = max(v, pos[mex - 1]);
            int l = 0, r = n + 1;
            if (mex < n){
                if (u <= pos[mex] && pos[mex] <= v){
                    continue;
                }
                if (pos[mex] > v)
                    r = pos[mex];
                else l = pos[mex];
            }
            if (v - u + 1 > 2 * mex){
                continue;
            }

            ans += get(l, r, u, v, v - u + 1, 2 * mex);
        }

        cout << ans << "\n";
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
        SOLVE *x = new SOLVE();
        x -> solve();
        delete x;
    }
}
