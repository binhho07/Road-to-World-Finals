#include<bits/stdc++.h>
using namespace std;
const int MX = 2000;

int n, m;
int a[MX][MX];
bitset<MX> S[MX], B[1000];

int main(){
    ios_base::sync_with_stdio(false); cin.tie(0);
    cin >> n >> m;
    for (int i = 0; i < n; i++) for (int k = 0; k < m; k++) cin >> a[i][k];
    for (int k = 0; k < m; k++){
        for (int i = 0; i < n; i++) B[a[i][k]][i] = 1;
        for (int i = 0; i < n; i++) S[i] ^= B[a[i][k]];
        for (int i = 0; i < n; i++) B[a[i][k]].reset();
    }
    long long tot = 0;
    for (int i = 0; i < n; i++) tot += S[i].count();
    if (m & 1) tot -= n;                                    
    cout << tot / 2 << "\n";
}
