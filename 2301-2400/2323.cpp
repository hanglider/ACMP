#pragma GCC optimize("O3")
#include <bits/stdc++.h>
using namespace std;

using L = long long;
const int p = 998244353, m = 1 << 21;
int a[m], b[m], w[m], s = 1;
char t[1000001];

template<bool r>
void nt(int *f) {
    for (int h = 1; h < s; h *= 2) {
        int d = r ? h : s / h / 2;
        for (int i = 0; i < s; i += 2 * d)
            for (int j = 0; j < d; j++) {
                int x = f[i + j], y = f[i + j + d];
                if (r)
                    y = 1LL * y * w[d + j] % p;
                int u = x + y, v = x - y;
                f[i + j] = u >= p ? u - p : u;
                if (v < 0)
                    v += p;
                f[i + j + d] = r ? v : 1LL * v * w[d + j] % p;
            }
    }
}

int main() {
    scanf("%s", t);
    int n = strlen(t);
    for (int i = 0; i < n; i++)
        a[i] = t[i] == '2';
    scanf("%s", t);
    int k = strlen(t);
    for (int i = 0; i < k; i++)
        b[k - i - 1] = t[i] == '2';
    while (s < n + k)
        s *= 2;
    w[1] = 1;
    for (int i = 2; i < s; i *= 2) {
        L x = 1, y = 3;
        for (int j = (p - 1) / (2 * i); j; j >>= 1) {
            if (j & 1)
                x = x * y % p;
            y = y * y % p;
        }
        for (int j = i; j < 2 * i; j++)
            w[j] = j & 1 ? w[j / 2] * x % p : w[j / 2];
    }
    nt<0>(a);
    nt<0>(b);
    for (int i = 0; i < s; i++)
        a[i] = 1LL * a[i] * b[i] % p;
    nt<1>(a);
    int z = n + k;
    for (int i = 0; i < n + k - 1; i++)
        if (!a[-i & (s - 1)])
            z = min(z, max({n, k, i + 1, n + k - i - 1}));
    cout << z;
}
