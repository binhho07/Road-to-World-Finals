// https://codeforces.com/problemset/problem/1156/E

#include<bits/stdc++.h>
#define int long long 

using namespace std;
const int maxn = 4e5 + 5, inf = 1e18;

struct SOLVE{
    int n, ans = 0;

    void solve(){
        cin >> n;
        vector<int> a(n + 2), l(n + 2), r(n + 2), pos(n + 2);
        for (int i = 1; i <= n; i++) cin >> a[i], pos[a[i]] = i;
        vector<int> st;
        st.emplace_back(0);
        a[0] = inf;
        a[n + 1] = inf;
        for (int i = 1; i <= n; i++){
            while (a[st.back()] < a[i]) st.pop_back();
            l[i] = st.back() + 1;
            st.emplace_back(i);
        }
        st.clear();
        st.emplace_back(n + 1);
        for (int i = n; i >= 1; i--){
            while (a[st.back()] < a[i]) st.pop_back();
            r[i] = st.back() - 1;
            st.emplace_back(i);
        }
        for (int i = 1; i <= n; i++){
            if (i - l[i] + 1 < r[i] - i + 1){
                for (int j = i; j >= l[i]; j--){
                    int p = pos[a[i] - a[j]];
                    if (i <= p && p <= r[i])
                        ans++;
                }   
            }
            else {
                for (int j = i; j <= r[i]; j++){
                    int p = pos[a[i] - a[j]];
                    if (l[i] <= p && p <= i)
                        ans++;
                }   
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
