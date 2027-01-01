// https://atcoder.jp/contests/abc140/tasks/abc140_e

#include<bits/stdc++.h>
#define int long long 

using namespace std;
const int maxn = 1e5 + 5, inf = 1e18;
int N;

struct ST{
    vector<int> mx, sum, lz;

    ST(){
        mx.assign(4 * N + 5, -inf);
        sum.assign(4 * N + 5, -inf);
        lz.assign(4 * N + 5, -1);
    }

    void change(int id, int l, int r, int val){
        mx[id] = val;
        sum[id] = val * (r - l + 1);
        lz[id] = val;
    }

    void down(int id, int l, int r){
        if (lz[id] == -1) return;
        int mid = (l + r) / 2;
        change(id * 2, l, mid, lz[id]);
        change(id * 2 + 1, mid + 1, r, lz[id]);
        lz[id] = -1;
    }

    void upd(int lx, int rx, int val, int id = 1, int l = 1, int r = N){
        if (lx > r || l > rx) return;
        if (lx <= l && r <= rx) return change(id, l, r, val);
        int mid = (l + r) / 2;
        down(id, l, r);
        upd(lx, rx, val, id * 2, l, mid);
        upd(lx, rx, val, id * 2 + 1, mid + 1, r);
        mx[id] = max(mx[id * 2], mx[id * 2 + 1]);
        sum[id] = sum[id * 2] + sum[id * 2 + 1];
    }

    int qmax(int lx, int rx, int id = 1, int l = 1, int r = N){
        if (lx > r || l > rx) return 0;
        if (lx <= l && r <= rx) return mx[id];
        int mid = (l + r) / 2;
        down(id, l, r);
        return max(qmax(lx, rx, id * 2, l, mid),
                qmax(lx, rx, id * 2 + 1, mid + 1, r));
    }

    int qsum(int lx, int rx, int id = 1, int l = 1, int r = N){
        if (lx > r || l > rx) return 0;
        if (lx <= l && r <= rx) return sum[id];
        int mid = (l + r) / 2;
        down(id, l, r);
        return qsum(lx, rx, id * 2, l, mid) +
                qsum(lx, rx, id * 2 + 1, mid + 1, r);
    }
};

struct SOLVE{
    int n, ans = 0;
    vector<int> a, lx, rx, ln, rn;

    void solve() {
        cin >> n;
        N = n;
        a.assign(n + 2, 0);
        for (int i = 1; i <= n; i++) cin >> a[i];
        ST fi, se;
        set<array<int, 3>> segment;
        for (int i = 1; i <= n; i++){
            //  update first
            int upd = i;
            {
                int l = 1, r = i - 1;
                while (l <= r){
                    int mid = (l + r) / 2;
                    if (fi.qmax(mid, i - 1) < a[i])
                        r = mid - 1, upd = mid;
                    else l = mid + 1;
                }
                fi.upd(upd, i, a[i]);
                while (segment.size() && (*segment.rbegin())[0] >= upd){
                    auto it = prev(segment.end());
                    auto seg = *it;
                    se.upd(seg[0], seg[1], seg[2]);
                    segment.erase(it);
                }
                segment.insert({upd, i, a[i]});
            }
            // update second
            {
                int l = 1, r = upd - 1, upd2 = i;
                while (l <= r){
                    int mid = (l + r) / 2;
                    if (se.qmax(mid, i - 1) < a[i])
                        r = mid - 1, upd2 = mid;
                    else l = mid + 1;
                }
                se.upd(upd2, upd - 1, a[i]);
            }
            ans += se.qsum(1, i - 1);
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
