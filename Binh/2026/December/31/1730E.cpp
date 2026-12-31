// https://codeforces.com/problemset/problem/1730/E

#include<bits/stdc++.h>
#define int long long 

using namespace std;
const int maxn = 1e6 + 5, lg2 = 18;
int pt[maxn];
vector<int> pos[maxn], d[maxn];


struct SOLVE{
    int n, ans = 0;
    vector<int> a, lx, rx, ln, rn;

    void solve() {
        cin >> n;
        a.assign(n + 2, 0);
        lx.assign(n + 2, 0), rx.assign(n + 2, 0);
        ln.assign(n + 2, 0), rn.assign(n + 2, 0);
        for (int i = 1; i <= n; i++) cin >> a[i], pos[a[i]].emplace_back(i);
        vector<int> st;
        for (int i = 1; i <= n; i++){
            while (st.size() && a[st.back()] < a[i]) st.pop_back();
            lx[i] = st.size() ? st.back() + 1 : 1;
            st.emplace_back(i);
        }
        st.clear();
        for (int i = n; i >= 1; i--){
            while (st.size() && a[st.back()] <= a[i]) st.pop_back();
            rx[i] = st.size() ? st.back() - 1 : n;
            st.emplace_back(i);
        }
        st.clear();
        for (int i = 1; i <= n; i++){
            while (st.size() && a[st.back()] >= a[i]) st.pop_back();
            ln[i] = st.size() ? st.back() + 1 : 1;
            st.emplace_back(i);
        }
        st.clear();
        for (int i = n; i >= 1; i--){
            while (st.size() && a[st.back()] >= a[i]) st.pop_back();
            rn[i] = st.size() ? st.back() - 1 : n;
            st.emplace_back(i);
        }

        for (int i = 1; i <= n; i++){
            for (int div : d[a[i]]){
                if (pt[div] >= 0){
                    int p = pos[div][pt[div]];
                    int lr = max(lx[i], ln[p]);
                    int rr = min(rx[i], rn[p]);
                    int x = min(i, p), y = max(i, p);
                    if (lr <= x && y <= rr) 
                        ans += (rr - y + 1) * (x - lr + 1);
                }
                if (pt[div] + 1 < pos[div].size()){
                    int p = pos[div][pt[div] + 1];
                    int lr = max(lx[i], ln[p]);
                    int rr = min(rx[i], rn[p]);
                    int x = min(i, p), y = max(i, p);
                    if (pt[div] >= 0) lr = max(lr, pos[div][pt[div]] + 1);
                    if (lr <= x && y <= rr) 
                        ans += (rr - y + 1) * (x - lr + 1);
                    // cout << i << " " << p << " ?\n";
                }
            }
            pt[a[i]]++;
        }
        cout << ans << "\n";
        for (int i = 1; i <= n; i++)
            pt[a[i]] = -1, pos[a[i]].clear();
    }
};

signed main(){
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    #ifdef LOCAL
        freopen("test.inp", "r", stdin);
    #endif  
    for (int i = 1; i < maxn; i++)
        for (int j = i; j < maxn; j += i)
            d[j].emplace_back(i);
    memset(pt, -1, sizeof pt);
    int T = 1; 
    cin >> T;
    while (T--){
        SOLVE *x = new SOLVE();
        x -> solve();
        delete x;
    }
}
