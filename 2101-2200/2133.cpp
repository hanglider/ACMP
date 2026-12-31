#pragma GCC optimize("O3")
#include <bits/stdc++.h>
using namespace std;

using L = long long;
bool a[1000001];
vector<int> p;
vector<unsigned long long> u;
int f[10], h, m = 1, k, t, z;
L n;

void go(L x, int w, int l, int r) {
    if (!w)
        return;
    if (l > 0) {
        for (int i = !x; i < 10; i++) {
            int y = ((w & f[i]) << 1) | (i & 1 ? w & h : 0);
            go(x * 10 + i, y | ((y & h) << 1), l - 1, r);
        }
        return;
    }
    for (L y = r ? x / 10 : x; y; y /= 10) {
        int i = y % 10;
        x = x * 10 + i;
        w = ((w & f[i]) << 1) | (i & 1 ? w & h : 0);
        w |= (w & h) << 1;
    }
    if (x > n || x % k || !(w & m))
        return;
    L y = x, s = 1;
    int d = 1;
    int e = sqrt(y);
    for (int j = 0; j < p.size() && p[j] <= e; j++)
        if (y * u[j] < u[j]) {
            int i = p[j];
            L b = 1;
            int c = 1;
            do {
                y /= i;
                b = b * i + 1;
                c++;
            } while (y % i == 0);
            s *= b;
            d *= c;
            e = sqrt(y);
        }
    if (y > 1) {
        d *= 2;
        s *= y + 1;
    }
    if (d > t) {
        cout << x << ' ' << s << '\n';
        z++;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    cin >> n >> k >> t >> s;
    for (char c : s) {
        if (c == '*') {
            if (h & (m >> 1))
                continue;
            h |= m;
        } else if (c == '?') {
            for (int i = 1; i < 10; i += 2)
                f[i] |= m;
        } else
            f[c - '0'] |= m;
        m *= 2;
    }
    for (int i = 2; 1LL * i * i <= n; i++)
        if (!a[i]) {
            p.push_back(i);
            u.push_back(~0ULL / i + 1);
            for (int j = 2 * i; j <= 1000000; j += i)
                a[j] = true;
        }
    for (int i = 1; i <= 12; i++)
        go(0, 1 + 2 * (h & 1), (i + 1) / 2, i & 1);
    if (!z)
        cout << "-1 -1";
}
