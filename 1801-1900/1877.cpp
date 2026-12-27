#include <bits/stdc++.h>
using namespace std;
using P = pair<int, int>;
P a[200002];
int n, q;
P f(int l, int r) {
    P t{};
    for (l += n, r += n; l < r; l /= 2, r /= 2) {
        if (l & 1)
            t = max(t, a[l++]);
        if (r & 1)
            t = max(t, a[--r]);
    }
    return t;
}
int g(int l, int r, int d) {
    if (l < 0 || r > n)
        return 0;
    auto [x, i] = f(l, r);
    int b = d ? r : l - 1;
    int y = b < 0 || b == n ? n + 1 : a[n + b].first;
    int u = f(l, i).first, v = f(i + 1, r).first;
    if (d)
        swap(u, v);
    return (x < y ? abs(i - b) - 1 : 0) + (u < v && v < y);
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin >> n >> q;
    for (int i = 0; i < n; i++) {
        cin >> a[n + i].first;
        a[n + i].second = i;
    }
    for (int i = n - 1; i; i--)
        a[i] = max(a[i * 2], a[i * 2 + 1]);
    while (q--) {
        int p, k;
        cin >> p >> k;
        cout << (k == 1 ? 1 : g(p - k, p, 0) + g(p - 1, p + k - 1, 1)) << '\n';
    }
}
