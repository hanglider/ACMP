#include <bits/stdc++.h>
using namespace std;
struct P {
    long long x, y;
    int i;
    bool h() const {
        return y < 0 || (!y && x < 0);
    }
    bool operator<(P b) const {
        if (h() != b.h())
            return h() < b.h();
        if (x * b.y != y * b.x)
            return x * b.y > y * b.x;
        return x * x + y * y < b.x * b.x + b.y * b.y;
    }
};
int x[1000], y[1000], c[1000], f[1000000], d[1000000];
vector<int> g[1000000], s;
int main() {
    int n, t;
    cin >> n >> t;
    string a(n, 'R');
    for (int i = 0; i < n; i++)
        cin >> x[i] >> y[i];
    for (int j = 0; j < n; j++) {
        vector<P> v;
        for (int i = 0; i < n; i++)
            if (i != j)
                v.push_back({x[i] - x[j], y[i] - y[j], i});
        sort(v.begin(), v.end());
        for (P p : v) {
            int k = lower_bound(v.begin(), v.end(), P{-p.x, -p.y, 0}, [](P u, P b) {
                return u.h() != b.h() ? u.h() < b.h() : u.x * b.y > u.y * b.x;
            }) - v.begin();
            int u = p.i * n + j, w = j * n + v[(k + t - 1) % (n - 1)].i;
            f[u] = w;
            g[w].push_back(u);
            d[w]++;
        }
    }
    for (int i = 0; i < n * n; i++)
        if (!d[i] && i / n != i % n)
            s.push_back(i);
    while (!s.empty()) {
        int u = f[s.back()];
        s.pop_back();
        if (!--d[u])
            s.push_back(u);
    }
    for (int i = 0; i < n * n; i++)
        if (d[i]) {
            a[i / n] = 'G';
            s.push_back(i);
        }
    while (!s.empty()) {
        int u = s.back();
        s.pop_back();
        if (u < 0) {
            c[~u / n]--;
            continue;
        }
        int i = u / n;
        if (c[i]++ && a[i] == 'R')
            a[i] = 'B';
        s.push_back(~u);
        for (int j : g[u])
            if (!d[j])
                s.push_back(j);
    }
    cout << a;
}
