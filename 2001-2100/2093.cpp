#include <bits/stdc++.h>
using namespace std;

const int m = 1000005;
int a[m], b[m], c[m], d[m], f[m];

int main() {
    string s;
    cin >> s;
    s += '@';
    int n = s.size(), k = 91;
    for (int i = 0; i < n; i++)
        f[c[i] = s[i]]++;
    partial_sum(f, f + k, f);
    for (int i = 0; i < n; i++)
        a[--f[c[i]]] = i;
    for (int h = 1; h < 1000; h *= 2) {
        fill_n(f, k, 0);
        for (int i = 0; i < n; i++) {
            b[i] = (a[i] + n - h) % n;
            f[c[i]]++;
        }
        partial_sum(f, f + k, f);
        for (int i = n - 1; i >= 0; i--)
            a[--f[c[b[i]]]] = b[i];
        k = 1;
        d[a[0]] = 0;
        for (int i = 1; i < n; i++) {
            int x = a[i], y = a[i - 1];
            k += c[x] != c[y] || c[(x + h) % n] != c[(y + h) % n];
            d[x] = k - 1;
        }
        if (k == n)
            break;
        copy_n(d, n, c);
    }
    int *l = a + 1, *r = a + n;
    char p = 0;
    for (int i = 0; ; i++) {
        int *u = l, m = 0;
        while (l < r) {
            char x = s[*l + i];
            int *t = partition_point(l, r, [&](int j) {
                return s[j + i] == x;
            });
            if (x != '@' && t - l > m) {
                u = l;
                m = t - l;
            }
            l = t;
        }
        l = u;
        r = l + m;
        char x = s[*l + i];
        if (m == 1 || x == p) {
            cout << i + 1 << ' ' << x;
            break;
        }
        p = x;
    }
}
