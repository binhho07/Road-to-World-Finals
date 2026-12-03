#include<bits/stdc++.h>
#define int long long

using namespace std;
const int maxn = 5e5 + 5, mod = 998244353;
int n, m, k;
int pf[30][maxn], bound[30][maxn];

int cal(int *a, int *bound)
{
    vector<int> pf(n + 5, 0), dp(n + 5, 0);
    dp[0] = pf[0] = 1;
    for (int i = 1, l = -1; i <= n + 1; i++)
    {
        if (a[i] == 0)
            dp[i] = (pf[i - 1] - (l <= 0 ? 0 : pf[l - 1]) + mod) % mod;
        l = max(bound[i], l);
        pf[i] = (pf[i - 1] + dp[i]) % mod;
    }
    return dp[n + 1];
}

signed main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);
//    freopen("test.inp", "r", stdin);
//    freopen("test.out", "w", stdout);
    cin >> n >> k >> m;
    memset(bound, -1, sizeof bound);
    for (int i = 1; i <= m; i++)
    {
        int l, r, x; cin >> l >> r >> x;
        for (int j = 0; j < k; j++)
            if (x >> j & 1)
                pf[j][l]++,
                pf[j][r + 1]--;
            else bound[j][r] = max(bound[j][r], l);
    }
    int ans = 1;
    for (int i = 0; i < k; i++)
    {
        for (int j = 1; j <= n + 1; j++)
            pf[i][j] += pf[i][j - 1];
        ans = (ans * cal(pf[i], bound[i])) % mod;
    }
    cout << ans;
}
 
