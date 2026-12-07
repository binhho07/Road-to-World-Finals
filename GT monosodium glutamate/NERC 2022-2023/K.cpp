#include <bits/stdc++.h>
#define int long long

using namespace std;

int f(int n, int k, vector<pair<int, int>> &ans) {
    if (k == n - 1) {
        if (n == 3) {
            ans.push_back({1, 3});
            ans.push_back({2, 3});
        }
        else if (n == 4) {
            ans.push_back({1, 4});
            ans.push_back({2, 4});
            ans.push_back({2, 3});
            ans.push_back({3, 4});
        }
        else {
            f(n - 2, k - 2, ans);
            for (int i = 1; i < n; ++i) {
                ans.push_back({i, n});
            }
        }
        return n;
    }
    int x = f(n - 1, k, ans);
    ans.push_back({x, n});
    return x;
}

void solve() {
    int n, k;
    cin >> n >> k;
    if (n == 1) {
        cout << "YES" << '\n';
        cout << 0 << '\n';
        return;
    }
    if (n == k) {
        cout << "NO" << '\n';
        return;
    }
    if (k == 1) {
        if (n == 2) {
            cout << "YES" << '\n';
            cout << 1 << '\n';
            cout << "1 2" << '\n';
            return;
        }
        cout << "YES" << '\n';
        cout << n << '\n';
        for (int i = 1; i <= n - 1; ++i) {
            cout << i << ' ' << i + 1 << '\n';
        }
        cout << 1 << ' ' << n << '\n';
        return;
    }
    vector<pair<int, int>> ans;
    f(n, k, ans);
    cout << "YES" << '\n';
    cout << ans.size() << '\n';
    for (auto i : ans) {
        cout << i.first << ' ' << i.second << '\n';
    }
}

signed main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    int t = 1;
    // cin >> t;
    while (t--) solve();
}
