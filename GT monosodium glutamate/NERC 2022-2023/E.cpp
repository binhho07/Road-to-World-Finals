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


void solve() {
    int n;
    cin >> n;

    vector<int> al;

    vector<vector<int> > a(n);

    for (int i = 0; i < n; i++) {
        int k;
        cin >> k;

        a[i] = vector<int>(k);

        for (int j = 0; j < k; j++) {
            cin >> a[i][j];
            al.push_back(a[i][j]);
        }
    }

    sort(all(al));

    int spl = 0;
    int mrg = n - 1;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < a[i].size(); j++) {
            a[i][j] = lower_bound(all(al), a[i][j]) - al.begin();
        }
        for (int j = 1; j < a[i].size(); j++) {
            spl += (a[i][j] != a[i][j - 1] + 1);
            mrg += (a[i][j] != a[i][j - 1] + 1);
        }
    }

    cout << spl << " " << mrg << endl;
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
