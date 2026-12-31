#include <bits/stdc++.h>
using namespace std;

using B = bitset<101>;
struct T {
    int a[26], l, p, d, q;
    B b;
} t[100002];
B f[100001];
int a[100001];
string s;
int i;

int go(int x) {
    while (s[i - t[x].l - 1] != s[i])
        x = t[x].p;
    return x;
}

int main() {
    int k, m = 1, v = 1;
    cin >> s >> k;
    int n = s.size();
    reverse(s.begin(), s.end());
    s = '#' + s;
    t[0].l = -1;
    f[0][0] = 1;
    for (i = 1; i <= n; i++) {
        int c = s[i] - 'A', x = go(v);
        if (!t[x].a[c]) {
            t[x].a[c] = ++m;
            T &u = t[m];
            u.l = t[x].l + 2;
            int y = u.p = x ? t[go(t[x].p)].a[c] : 1;
            u.d = u.l - t[y].l;
            u.q = u.d == t[y].d ? t[y].q : y;
        }
        a[i] = v = t[x].a[c];
        for (int j = v; j > 1; j = t[j].q) {
            T &u = t[j];
            u.b = f[i - t[u.q].l - u.d];
            if (u.d == t[u.p].d)
                u.b |= t[u.p].b;
            f[i] |= u.b << 1;
        }
    }
    if (!f[n][k]) {
        cout << "NO";
        return 0;
    }
    cout << "YES\n";
    while (k--) {
        int x = a[n];
        while (!f[n - t[x].l][k])
            x = t[x].p;
        n -= t[x].l;
        cout << s.substr(n + 1, t[x].l) << '\n';
    }
}
