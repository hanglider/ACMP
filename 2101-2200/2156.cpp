#include <bits/stdc++.h>
using namespace std;

const int p = 998244353;
int d[1000003], a[1000001];

int main() {
    int n;
    cin >> n;
    n /= 2;
    for (int i = 2; i <= n + 1; i++)
        for (int j = i; j <= n + 1; j += i)
            d[j + 1]++;
    long long x = 1, s = 0;
    a[1] = 1;
    for (int i = 0; i <= n; i++) {
        if (i > 1)
            a[i] = p - 1LL * (p / i) * a[p % i] % p;
        if (i)
            x = x * (2 * n - i + 1) % p * a[i] % p;
        int j = n - i;
        s += x * (d[j] - 2 * d[j + 1] + d[j + 2]);
    }
    cout << (s % p + p) % p;
}
