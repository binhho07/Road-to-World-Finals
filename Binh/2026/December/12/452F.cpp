#include<bits/stdc++.h>
#define int long long

using namespace std;
const int maxn = 3e5 + 5, mod = 1e9 + 11, base = 269;
int n;
int a[maxn], mu[maxn];
array<int, 2> seg[4 * maxn];

void upd(int pos, int id = 1, int l = 1, int r = n)
{
    if (l == r) return seg[id] = {1, 1}, void();
    int mid = (l + r) / 2;
    if (pos <= mid) upd(pos, id * 2, l, mid);
    else upd(pos, id * 2 + 1, mid + 1, r);
    seg[id][0] = (seg[id * 2][0] * mu[r - mid] + seg[id * 2 + 1][0]) % mod;
    seg[id][1] = (seg[id * 2][1] + seg[id * 2 + 1][1] * mu[mid - l + 1]) % mod;
}

int qryx(int lx, int rx, int id = 1, int l = 1, int r = n)
{
    if (lx > r || l > rx) return 0;
    if (lx <= l && r <= rx) return seg[id][0];
    int mid = (l + r) / 2;
    int intersection_r = max(0ll, min(r, rx) - max(mid + 1, lx) + 1);
    return (qryx(lx, rx, id * 2, l, mid) * mu[intersection_r] + qryx(lx, rx, id * 2 + 1, mid + 1, r)) % mod;
}

int qryn(int lx, int rx, int id = 1, int l = 1, int r = n)
{
    if (lx > r || l > rx) return 0;
    if (lx <= l && r <= rx) return seg[id][1];
    int mid = (l + r) / 2;
    int intersection_l = max(0ll, min(mid, rx) - max(l, lx) + 1);
    return (qryn(lx, rx, id * 2 + 1, mid + 1, r) * mu[intersection_l] + qryn(lx, rx, id * 2, l, mid)) % mod;
}


signed main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);
//    freopen("test.inp", "r", stdin);
//    freopen("test.out", "w", stdout);
    cin >> n;
    mu[0] = 1;
    for (int i = 1; i <= n; i++)
        cin >> a[i], mu[i] = mu[i - 1] * base % mod;
    for (int i = 1; i <= n; i++)
    {
        int val = a[i];
        int range = min(val - 1, n - val);
        if (qryx(val - range, val + range) != qryn(val - range, val + range))
            return cout << "YES", 0;
        upd(val);
    }
    cout << "NO";
}
