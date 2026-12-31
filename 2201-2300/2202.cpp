#include <bits/stdc++.h>
using namespace std;

using L = unsigned long long;
const int p = 1000000007;
int c[1001][1001], u[501], v[501];

L pw(L x, int n) {
    L r = 1;
    for (; n; n >>= 1) {
        if (n & 1)
            r = r * x % p;
        x = x * x % p;
    }
    return r;
}

int main() {
    for (int i = 0; i <= 1000; i++) {
        c[i][0] = 1;
        for (int j = 1; j <= i; j++)
            c[i][j] = (c[i - 1][j] + c[i - 1][j - 1]) % p;
    }
    int q, n, m;
    cin >> q;
    while (q--) {
        cin >> n >> m;
        if (n & m & 1) {
            cout << 0 << '\n';
            continue;
        }
        int *a = u, *b = v;
        for (int i = 0; i <= n / 2; i++)
            a[n / 2 - i] = i & 1 ? p - c[n - i][i] : c[n - i][i];
        for (int i = 0; i <= m / 2; i++)
            b[m / 2 - i] = c[m - i][i];
        n /= 2;
        m /= 2;
        L r = 1;
        while (m > 0) {
            if (n & m & 1)
                r = p - r;
            if (n >= m) {
                L h = p - pw(b[m], p - 2);
                int t = n;
                while (n > m) {
                    L x = a[n] * h % p;
                    L y = (a[n - 1] + x * b[m - 1]) % p * h % p;
                    int *z = a + n - m - 1;
                    z[0] = (z[0] + y * b[0]) % p;
                    for (int i = 1; i < m; i++)
                        z[i] = (z[i] + x * b[i - 1] + y * b[i]) % p;
                    n -= 2;
                }
                if (n == m) {
                    L x = a[n] * h % p;
                    for (int i = 0; i < m; i++)
                        a[i] = (a[i] + x * b[i]) % p;
                    n--;
                }
                while (n >= 0 && !a[n])
                    n--;
                r = r * pw(b[m], t - n) % p;
            }
            swap(n, m);
            swap(a, b);
        }
        cout << (m < 0 ? 0 : r * pw(b[0], n) % p) << '\n';
    }
}
