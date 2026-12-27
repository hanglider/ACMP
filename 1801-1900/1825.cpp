#include <iostream>
using namespace std;
int a[10000000];
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n, f, m, p, b = 1000000001, t = 0;
    long long x, y, z;
    cin >> n >> f;
    m = n;
    if (f == 2)
        cin >> m >> x >> y >> z;
    for (int i = 0; i < m; i++)
        cin >> a[i];
    for (int i = m; i < n; i++)
        a[i] = (x * a[i - 2] + y * a[i - 1] + z) % 1000000000 + 1;
    for (int i = 2 * n; i--; ) {
        t = max(a[i % n], t - 1);
        if (i < n && t < b) {
            b = t;
            p = i + 1;
        }
    }
    cout << b << ' ' << p;
}
