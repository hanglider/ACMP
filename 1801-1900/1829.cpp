#include <bits/stdc++.h>
using namespace std;
using L = long long;
const L s = 1000000000000;
L a[100000], b[100000];
L f(L m, L y) {
    return m / s * y + m % s * y / s;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n, q;
    cin >> n >> q;
    for (int i = 0; i < n; i++)
        cin >> a[i];
    for (int i = 0; i < n; i++)
        cin >> b[i];
    sort(a, a + n);
    sort(b, b + n);
    while (q--) {
        L k, l = 0, r = s * a[n - 1];
        cin >> k;
        while (r - l > 1) {
            L m = (l + r) / 2, t = 0;
            int j = 0;
            for (int i = 0; i < n; i++) {
                while (j < n && a[j] <= f(m, b[i]))
                    j++;
                t += j;
            }
            if (t < k)
                l = m;
            else
                r = m;
        }
        for (int i = 0; i < n; i++) {
            L x = f(r, b[i]);
            if (x > f(l, b[i]) && binary_search(a, a + n, x)) {
                L g = gcd(x, b[i]);
                cout << x / g << ' ' << b[i] / g << '\n';
                break;
            }
        }
    }
}
