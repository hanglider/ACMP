#pragma GCC optimize("O3")
#include <bits/stdc++.h>
using namespace std;

using L = long long;
const int p = 6972593, b = 10000;
const L h = 1LL * p * p;
int f[p];
L u[b], v[b + 1];

char in[7000000], o[1700000], *s = in;

int rd() {
    while (*s < '0')
        s++;
    int x = 0;
    while (*s >= '0')
        x = x * 10 + *s++ - '0';
    return x;
}

L c(L x, int y) {
    L r = 1;
    while (y) {
        int a = x % p, t = y % p;
        if (a < t)
            return 0;
        r = r * f[a] % p * f[p - 1 - t] % p * f[p - 1 - a + t] % p;
        if (a & 1)
            r = -r;
        x /= p;
        y /= p;
    }
    return r;
}

int main() {
    fread(in, 1, sizeof in, stdin);
    char *t = o;
    f[0] = u[0] = v[0] = 1;
    for (int i = 1; i < p; i++)
        f[i] = 1LL * f[i - 1] * i % p;
    for (int i = 1; i < b; i++)
        u[i] = u[i - 1] * 2 % h;
    for (int i = 1; i <= b; i++)
        v[i] = (__int128)v[i - 1] * u[b - 1] * 2 % h;
    for (int q = rd(); q; q--) {
        int n = rd(), m = rd(), k = rd();
        L x = (__int128)v[n / b] * u[n % b] % h;
        L a = c(x, m), y = x % p;
        if (~m & 1) {
            L w = c((x + (x & 1) * h) / 2, m / 2);
            a += (m & 2 ? -w : w) * (k ? -1 : y - 1);
        }
        L z = 1LL * f[y - 1] * f[p - 1 - y] % p;
        if (~y & 1)
            z = -z;
        t = to_chars(t, o + sizeof o, int((a % p * z % p + p) % p)).ptr;
        *t++ = '\n';
    }
    fwrite(o, 1, t - o, stdout);
}
