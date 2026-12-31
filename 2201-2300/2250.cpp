#include <bits/stdc++.h>
using namespace std;

int a[1 << 18], d[19][1 << 18];

int main() {
    int m = 1;
    for (int n = 1; n <= 18; n++) {
        int *p = a + m / 2, *q = a + m, j = 0;
        q[0] = 1;
        for (int i = 1; i < m; i++) {
            int x = p[j] + q[j];
            if (i - j < m / 2 && p[i - j] < x)
                q[i] = p[i - j];
            else {
                q[i] = x;
                j++;
            }
        }
        m *= 2;
        int *b = d[n];
        copy_n(a, m, b);
        sort(b, b + m);
        for (int i = 1; i < m; i++)
            b[i] += b[i - 1];
    }
    int z, n, k;
    scanf("%d", &z);
    while (z--) {
        scanf("%d%d", &n, &k);
        if (k >> n)
            puts("-1 -1");
        else {
            int x = d[n][k], y = (x - min(n, k)) / 2;
            printf("%d %d\n", x - y, y);
        }
    }
}
