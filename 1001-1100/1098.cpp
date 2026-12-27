#include <iostream>
using namespace std;
int n, q, r, a[10], d[10][10][10];
long long g(int h, int k, int c, int *b) {
    if (!k)
        return 1;
    long long s = 0;
    for (; h >= k; h--) {
        int t = b[h - 1] & c;
        if (k == 1)
            s += __builtin_popcount(t);
        else
            for (; t; t &= t - 1)
                s += g(h - 1, k - 1, c ^ (t & -t), b);
    }
    return s;
}
long long f(int h, int k, int c, int *b) {
    if (!k) {
        int m = 0;
        for (int j = 0; j < n; j++)
            if (b[j] & c)
                b[m++] = b[j];
        return g(m, r, c, b);
    }
    long long s = 0;
    for (; h >= k; h--)
        for (int t = b[h - 1] & c; t; t &= t - 1) {
            int i = __builtin_ctz(t), e[10];
            if (k == q && 2 * i >= n)
                break;
            for (int j = 0; j < n; j++)
                e[j] = b[j] & d[h - 1][i][j];
            s += f(h - 1, k - 1, c ^ (1 << i), e) * (1 + (k == q && 2 * i + 1 < n));
        }
    return s;
}
int main() {
    cin >> n >> q >> r;
    for (int i = 0; i < n; i++) {
        a[i] = (1 << n) - 1;
        for (int j = 0; j < n; j++)
            for (int l = 0; l < n; l++) {
                int x = abs(i - l);
                if (x)
                    d[i][j][l] = ~((1 << (j + x)) | (1 << j) >> x);
            }
    }
    cout << (q + r > n ? 0 : f(n, q, a[0], a));
}
