#include <bits/stdc++.h>
#define int long long

using namespace std;
 
string same, closer, further;

const int A = 1e6;
int Q = 0;

string diddy(int x, int y) {
    ++Q;
    cout << x << ' ' << y << endl;
    string s;
    getline(cin, s);
    if (s.back() == '!') {
        exit(0);
    }
    return s;
}

void solve(int x0, int y0, int x1, int y1) {
    if (x1 - x0 <= 1 && y1 - y0 <= 1) {
        for (int x = x0; x <= x1; ++x) {
            for (int y = y0; y <= y1; ++y) {
                diddy(x, y);
            }
        }
        return;
    }
    int xm = (x0 + x1) / 2;
    int ym = (y0 + y1) / 2;
    diddy(xm, ym);
    int upper = 0;
    int righter = 0;
    string resU = diddy(xm, ym + 1);
    string resR = diddy(xm + 1, ym + 1);
    if (resU == closer) {
        upper = 1;
    }
    if (resR == closer) {
        righter = 1;
    }
    if (upper && righter) {
        solve(xm + 1, ym + 1, x1, y1);
    }
    else if (!upper && righter) {
        solve(xm + 1, y0, x1, ym);
    }
    else if (upper && !righter) {
        solve(x0, ym + 1, xm, y1);
    }
    else {
        solve(x0, y0, xm, ym);
    }
}

signed main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    diddy(0, 0);
    same = diddy(0, 0);
    closer = diddy(1, 1);

    if (same == closer) {
        diddy(0, 1);
        diddy(1, 0);
    }

    solve(0, 0, A, A);
}
