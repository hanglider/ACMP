#pragma GCC optimize("O3")
#include <bits/stdc++.h>
using namespace std;

using L = long long;
const int p = 998244353, m = 1 << 20;
int a[m], w[m], f[1001], g[501], s = 1;

L pw(L x, int n) {
    L y = 1;
    for (; n; n >>= 1) {
        if (n & 1)
            y = y * x % p;
        x = x * x % p;
    }
    return y;
}

template<bool t>
void nt() {
    for (int h = 1; h < s; h *= 2) {
        int d = t ? h : s / h / 2;
        for (int i = 0; i < s; i += 2 * d)
            for (int j = 0; j < d; j++) {
                int x = a[i + j], y = a[i + j + d];
                if (t)
                    y = 1LL * y * w[d + j] % p;
                int u = x + y, v = x - y;
                a[i + j] = u >= p ? u - p : u;
                if (v < 0)
                    v += p;
                a[i + j + d] = t ? v : 1LL * v * w[d + j] % p;
            }
    }
}

int main() {
    int n, c, l, r;
    cin >> n >> c >> l >> r;
    int b = n + 1;
    while (s < b * b)
        s *= 2;
    w[1] = a[0] = f[0] = 1;
    for (int i = 2; i < s; i *= 2) {
        L x = pw(3, (p - 1) / (2 * i));
        for (int j = i; j < 2 * i; j++)
            w[j] = j & 1 ? w[j / 2] * x % p : w[j / 2];
    }
    for (int i = 1; i <= n; i++)
        f[i] = 1LL * f[i - 1] * i % p;
    for (int i = 0; i <= n / c; i++)
        g[i] = pw(f[i], p - 2);
    for (int i = 1; i <= n / c; i++)
        for (int j = 1; j <= i; j++)
            a[i * b + j] = 1LL * f[i - 1] * g[i - j] % p * g[j - 1] % p * g[j] % p;
    nt<0>();
    for (int i = 0; i < s; i++)
        a[i] = pw(a[i], c);
    nt<1>();
    L z = 0;
    for (int i = l; i <= r; i++)
        for (int j = 1; j <= i; j++)
            z += 1LL * a[s - i * b - j] * f[j] % p * ((i - j) & 1 ? -1 : 1);
    cout << (z % p * pw(s, p - 2) % p + p) % p;
}
