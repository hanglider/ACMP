#include <iostream>
using namespace std;
int a[200000];
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n, m, l, r;
    cin >> n;
    for (int i = 0; i < n; i++) {
        cin >> a[n + i];
    }
    for (int i = n - 1; i; i--)
        a[i] = max(a[i * 2], a[i * 2 + 1]);
    cin >> m;
    while (m--) {
        cin >> l >> r;
        l += n - 1;
        r += n;
        int p = 0;
        while (l < r) {
            if (l % 2)
                p = max(p, a[l++]);
            if (r % 2)
                p = max(p, a[--r]);
            l /= 2;
            r /= 2;
        }
        cout << p << ' ';
    }
}
