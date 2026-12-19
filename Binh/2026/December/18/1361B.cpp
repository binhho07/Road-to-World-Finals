// https://codeforces.com/problemset/problem/1361/B

#include<bits/stdc++.h>
#define int long long 

using namespace std;
const int maxn = 5005, mod = 1e9 + 7;

#define ia array<int, 2>
const ia mod2 = {2409235909, (int)1e9 + 9}, base = {631, 311};
ia mu[maxn];
 
ia operator - (ia a, ia b)
{
    ia c;
    for (int i = 0; i < 2; i++)
        c[i] = (a[i] - b[i] + mod2[i]) % mod2[i];
    return c;
}
 
ia operator + (ia a, ia b)
{
    ia c;
    for (int i = 0; i < 2; i++)
    {
        c[i] = (a[i] + b[i]);
        if (c[i] >= mod2[i])
            c[i] -= mod2[i];
    }
    return c;
}
 
ia operator * (ia a, ia b)
{
    ia c;
    for (int i = 0; i < 2; i++)
        c[i] = (a[i] * b[i]) % mod2[i];
    return c;
}
 
inline ia makepair(int c)
{
    ia tmp = {c, c};
    return tmp;
}

ia mu2(int X, int y){
    ia ans = {1, 1}, x = {X, X};
    while (y){
        for (int i = 0; i < 2; i++){
            if (y & 1) ans[i] = ans[i] * x[i] % mod2[i];
            x[i] = x[i] * x[i] % mod2[i];
        }
        y >>= 1;
    }
    return ans;
}

struct SOLVE{
    int n, p;
    string s;

    // 0 = '='
    // 1 = '>'

    void add(map<int, int> &A, ia& tot, int x){
        while (A.count(x) && A[x] == p - 1){
            A.erase(x);
            tot = tot - mu2(p, x) * makepair(p - 1);
            x++;
        }
        tot = tot + mu2(p, x);
        A[x]++;
    }

    int mu(int x, int y){
        int ans = 1;
        while (y){
            if (y & 1) ans = 1ll * ans * x % mod;
            x = 1ll * x * x % mod;
            y >>= 1;
        }
        return ans;
    }

    void solve(){
        cin >> n >> p;
        vector<int> a(n);
        for (int &i : a) cin >> i;
        if (p == 1){
            cout << (n & 1) << "\n";
            return;
        }
        sort(a.rbegin(), a.rend());
        map<int, int> A, B;
        ia totA = {0, 0}, totB = {0, 0};
        for (int &i : a){
            if (totA == totB){
                // add to A
                add(A, totA, i);
            }
            else add(B, totB, i);
        }
        long long ans = 0;
        for (auto [i, j] : A)
            ans = (ans + 1ll * mu(p, i) * j) % mod;
        for (auto [i, j] : B)
            ans = (ans - 1ll * mu(p, i) * j + 1ll * mod * mod) % mod;
        cout << ans << "\n";
    }
};

signed main(){
    ios_base::sync_with_stdio(false);
    cin.tie(0);
    #ifdef LOCAL
        freopen("test.inp", "r", stdin);
    #endif  
    int T = 1; 
    cin >> T;
    while (T--){
        SOLVE *x = new SOLVE();
        x -> solve();
        delete x;
    }
}
