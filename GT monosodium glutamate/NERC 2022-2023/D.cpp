#include <iostream>
#include <vector>
#include <iomanip>
#include <set>
#include <map>
#include <algorithm>
#include <random>
#include <complex>
#include <bitset>
#include <queue>
#include <unordered_set>
#include <chrono>
 
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>

using namespace std;
using namespace __gnu_pbds;

// #pragma GCC optimize("O3,unroll-loops")
// #pragma GCC target("avx2,bmi,bmi2,popcnt,lzcnt")

using ll = long long;

#define int long long
#define all(x) x.begin(), x.end()
#define rall(x) x.rbegin(), x.rend()
#define ff first
#define ss second
#define ordered_set tree < int ,  null_type ,  less<int>,  rb_tree_tag ,  tree_order_statistics_node_update >
// #define double long double
#define endl "\n"

const ll INF = 1e18;

const int MOD = 998244353;

vector<vector<int> > g;
vector<int> clr;

vector<int> mt;
vector<int> used;

bool dfs(int v) {
    if (used[v]) {
        return false;
    }
    used[v] = true;
    for (auto u: g[v]) {
        if (mt[u] == -1 || dfs(mt[u])) {
            mt[u] = v;
            return true;
        }
    }
    return false;
}

vector<vector<int> > ng;

int fnd(int v) {
    used[v] = 1;
    int ans = 1;
    for (auto u: ng[v]) {
        if (!used[u]) {
            ans += fnd(u);
        }
    }
    return ans;
}

void solve() {
    int n, m;
    cin >> n >> m;

    vector<vector<int> > a(n, vector<int>(m, -1));

    int c = 0;

    for (int i = 0; i < n; i++) {
        string s;
        cin >> s;

        for (int j = 0; j < m; j++) {
            if (s[j] == '.') {
                a[i][j] = c;
                c++;
                clr.push_back(1 - 2 * ((i + j) % 2));
            }
        }
    }

    if (c > 2000) {
        cout << 1000'000 << endl;
        return;
    }

    g.resize(c);

    vector<pair<int, int> > mv = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (a[i][j] == -1) {
                continue;
            }
            for (auto [di, dj]: mv) {
                int ni = i + di;
                int nj = j + dj;
                if (ni < 0 || ni >= n || nj < 0 || nj >= m) {
                    continue;
                }
                if (a[ni][nj] != -1) {
                    g[a[i][j]].push_back(a[ni][nj]);
                }
            }
        }
    }

    int ans = c / 2 * (c / 2 - 1);

    mt = {};
    mt.resize(c, -1);


    for (int i = 0; i < c; i++) {
        if (clr[i] == -1) {
            used = {};
            used.resize(c, 0);
            dfs(i);
        }
    }

    ng = {};
    ng.resize(c);

    for (int i = 0; i < c; i++) {
        if (clr[i] == 1) {
            for (auto it: g[mt[i]]) {
                ng[i].push_back(it);
            }
        }
    }

    for (int i = 0; i < c; i++) {
        if (clr[i] == 1) {
            used = {};
            used.resize(c, 0);
            ans += c / 2 - fnd(i);
        }
    }

    cout << min(1000'000ll, ans) << endl;
}


signed main() {
#ifdef LOCAL
    freopen("input.txt", "r", stdin);
    freopen("output.txt", "w", stdout);
#else
#endif

    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);


    int t = 1;
    // cin >> t;

    while (t--) {
        solve();
    }
}
