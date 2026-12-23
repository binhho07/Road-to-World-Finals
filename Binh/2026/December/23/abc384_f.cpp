// https://atcoder.jp/contests/abc384/tasks/abc384_f

#include<bits/stdc++.h>
#define int long long 

using namespace std;
const int maxn = 1e5 + 5, mod = 1e9 + 7;
int N;
int cnt[1 << 26], sum[1 << 26];

struct SOLVE{
    int n, p;

    int mu(int x, int y){
        int ans = 1;
        while (y--)
            ans *= x;
        return ans;
    }

    void solve(){
        cin >> n;
        vector<int> a(n);
        for (int& i : a) cin >> i;
        int ans = 0;
        for (int i : a){
            while (i % 2 == 0){
                i >>= 1;
            }
            ans += i;
        }
        vector<int> T(30);
        for (int i = 0; i < 26; i++){
            int k = 1 << i;
            fill(cnt, cnt + k + 1, 0);
            fill(sum, sum + k + 1, 0);
            for (int j : a){
                int inv = (-j % k + k) % k;
                T[i] += sum[inv] + cnt[inv] * j;
                sum[j % k] += j;
                cnt[j % k]++;
            }
            if (i > 0){
                ans += (T[i - 1] - T[i]) / (1 << (i - 1));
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
    // cin >> T;
    while (T--){
        SOLVE *x = new SOLVE();
        x -> solve();
        delete x;
    }
}
