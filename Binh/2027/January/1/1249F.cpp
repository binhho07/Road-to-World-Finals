// https://codeforces.com/contest/1249/problem/F

#include<bits/stdc++.h>
#define int long long

using namespace std;
const int maxn = 205;
int n, K;
int f[maxn][maxn], dp[maxn][maxn], a[maxn];
vector<int> adj[maxn];

void merge(int x, int y)
{
    for (int i = 0; i <= n; i++)
        f[x][i] = 0;
    for (int i = 0; i <= n; i++)
        for (int j = 0; j <= n; j++)
        {
            int k = min(i, j + 1);
            if (i + j + 1 <= K) continue;
            f[x][k] = max(f[x][k], dp[x][i] + dp[y][j]);
        }
    swap(dp[x], f[x]);
}

void dfs(int x = 1, int p = 0)
{
    dp[x][0] = a[x];
    for (int i : adj[x]) if (i != p)
    {
        dfs(i, x);
        merge(x, i);
    }
}

signed main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);
//    freopen("test.inp", "r", stdin);
//    freopen("test.out", "w", stdout);
    cin >> n >> K;
    for (int i = 1; i <= n; i++)
        cin >> a[i];
    for (int i = 1, u, v; i < n; i++)
        cin >> u >> v,
        adj[u].emplace_back(v),
        adj[v].emplace_back(u);
    dfs();
    cout << *max_element(dp[1], dp[1] + n + 1);
}
