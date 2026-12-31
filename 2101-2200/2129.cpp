#pragma GCC optimize("O3")
#include <bits/stdc++.h>
using namespace std;

using L = long long;
const int b = 100000;
int a[10], g[b], v[b], h, m = 1, k;
L n;
char o[b], *p = o;

void put(L i) {
    p = to_chars(p, p + 16, i).ptr;
    *p++ = ' ';
    p = to_chars(p, p + 16, i / k).ptr;
    *p++ = '\n';
    if (p - o > b - 40) {
        fwrite(o, 1, p - o, stdout);
        p = o;
    }
}

void go(L x, int f, int l) {
    if (!f || x * b > n)
        return;
    if (l) {
        for (int i = !x; i < 10; i++) {
            int y = (f & h) | ((f & a[i]) << 1);
            go(x * 10 + i, y | ((y & h) << 1), l - 1);
        }
    } else {
        x *= b;
        int r = (k - x % k) % k;
        if (v[r] & f)
            for (int i = r; i < b && x + i <= n; i += k)
                if (f & g[i])
                    put(x + i);
    }
}

int main() {
    string s;
    cin >> n >> s >> k;
    for (char c : s) {
        if (c == '*' && h & (m >> 1))
            continue;
        if (m >= 1 << 25)
            return 0;
        if (c == '*')
            h |= m;
        else
            for (int i = 0; i < 10; i++)
                if (c == '?' || c == '0' + i)
                    a[i] |= m;
        m *= 2;
    }
    for (int i = 0; i < b; i++) {
        int x = m | ((m >> 1) & h), y = i;
        for (int j = 0; j < 5; j++) {
            x = (x & h) | ((x >> 1) & a[y % 10]);
            x |= (x >> 1) & h;
            if (y && y < 10 && i % k == 0 && x & 1)
                put(i);
            y /= 10;
        }
        g[i] = x;
        v[i % k] |= x;
    }
    for (int i = 1; i <= 7; i++)
        go(0, 1 + 2 * (h & 1), i);
    fwrite(o, 1, p - o, stdout);
}
