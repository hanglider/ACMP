#pragma GCC optimize("O3,unroll-loops")
#include <bits/stdc++.h>
using namespace std;

int a[16][16], b[16][16], d[1 << 15][16][2];
char s[1000001], t[16][500001];

int main() {
    int n;
    ios::sync_with_stdio(false);
    cin >> n >> s;
    int l = strlen(s), m = 1 << (n - 1);
    for (int i = 0; i < l; i++)
        t[i % n][i / n] = s[i];
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            int u = 0, v = 0;
            for (int k = 0; k < l / n; k++) {
                u += t[i][k] != t[j][k];
                v += t[i][k] != t[j][k + 1];
            }
            a[i][j] = u;
            b[i][j] = v;
        }
    for (int i = 0; i < n - 1; i++) {
        d[0][i][0] = a[i][n - 1];
        d[0][i][1] = b[i][n - 1];
    }
    for (int x = 1; x < m; x++)
        for (int z = x == m - 1 ? m : m - 1 - x; z; z &= z - 1) {
            int i = __builtin_ctz(z);
            int u = l, v = l;
            for (int y = x; y; y &= y - 1) {
                int j = __builtin_ctz(y);
                int *p = d[x ^ (1 << j)][j];
                u = min(u, p[0] + a[i][j]);
                v = min({v, p[1] + a[i][j], p[0] + b[i][j]});
            }
            d[x][i][0] = u;
            d[x][i][1] = v;
        }
    cout << d[m - 1][n - 1][1];
}
