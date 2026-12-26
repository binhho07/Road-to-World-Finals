// https://atcoder.jp/contests/abc282/tasks/abc282_h

#include<bits/stdc++.h>
#define int long long 

using namespace std;
const int maxn = 4e5 + 5, mod = 998244353;

struct SOLVE{
    int n, S, ans = 0;
    vector<int> a, b;

    void dnc(int l, int r){
        if (l > r) return;
        if (l == r) return void(ans += (a[l] + b[r] <= S));

        int mid = (l + r) / 2;

        // to the left then bs the right
        {
            vector<int> prefix_min(r - mid + 5, 1e18), prefix_sum(r - mid + 5, 0);
            for (int i = mid + 1; i <= r; i++)
                prefix_min[i - mid] = min(prefix_min[i - mid - 1], a[i]),
                prefix_sum[i - mid] = prefix_sum[i - mid - 1] + b[i];
            for (int i = mid, mn = a[mid], sum = 0; i >= l; i--){
                int pre2 = ans;
                mn = min(mn, a[i]);
                sum += b[i];
                int pt = mid - 1;
                int lx = mid + 1, rx = r, bs;
                while (lx <= rx){
                    int x = (lx + rx) / 2;
                    if (prefix_min[x - mid] >= mn)
                        pt = x, lx = x + 1;
                    else rx = x - 1;
                }
                int cur_sum = mn + sum;
                if (cur_sum <= S) ans++;
                lx = mid, rx = pt, bs = mid;
                while (lx <= rx){
                    int x = (lx + rx) / 2;
                    if (cur_sum + prefix_sum[x - mid] <= S)
                        bs = x, lx = x + 1;
                    else rx = x - 1;
                }               
                ans += bs - mid;
            }

            
        }

        // to the right then bs the left
        {
            vector<int> suffix_min(mid - l + 5, 1e18), suffix_sum(mid - l + 5, 0);
            for (int i = mid; i >= l; i--)
                suffix_min[i - l] = min(suffix_min[i - l + 1], a[i]),
                suffix_sum[i - l] = suffix_sum[i - l + 1] + b[i];
            int pre = ans;
            for (int i = mid + 1, mn = a[mid + 1], sum = 0; i <= r; i++){
                mn = min(mn, a[i]);
                sum += b[i];
                int pt = mid + 1;
                int lx = l, rx = mid, bs;
                while (lx <= rx){
                    int x = (lx + rx) / 2;
                    if (suffix_min[x - l] > mn){
                        pt = x, rx = x - 1;
                    }
                    else lx = x + 1;
                }
                int cur_sum = mn + sum;
                lx = pt, rx = mid, bs = mid + 1;
                while (lx <= rx){
                    int x = (lx + rx) / 2;
                    if (cur_sum + suffix_sum[x - l] <= S)
                        bs = x, rx = x - 1;
                    else lx = x + 1;
                }
                ans += mid - bs + 1;
            }
        }

        dnc(l, mid - 1);
        dnc(mid + 1, r);
    }

    void solve(){
        cin >> n >> S;
        a.resize(n + 5);
        b.resize(n + 5);
        for (int i = 1; i <= n; i++) cin >> a[i];
        for (int i = 1; i <= n; i++) cin >> b[i];
        dnc(1, n);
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
