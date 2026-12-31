#include <bits/stdc++.h>
using namespace std;

using L = unsigned long long;
L f[2501][10];

string go(string s, L k) {
    int n = s.size(), m = n / 2, l = (m + 1) / 2;
    if (n == 1) {
        if (s == "?")
            return k <= 9 ? to_string(k) : "-1";
        return k == 1 && s != "0" ? s : "-1";
    }
    if (n % 4 != 3)
        return "-1";
    char c = s[m];
    L t = 1, r = c == '?' ? 9 : 1;
    fill_n(f[l], 10, 0);
    for (int i = l - 1; i >= 0; i--) {
        char x = '?';
        for (int j : {i, m - 1 - i, m + 1 + i, n - 1 - i})
            if (s[j] != '?') {
                if (x != '?' && x != s[j])
                    return "-1";
                x = s[j];
            }
        L z = 0;
        for (int j = 0; j < 10; j++) {
            f[i][j] = x == '?' || x == '0' + j ? min(k, t - f[i + 1][j]) : 0;
            z += f[i][j];
        }
        t = z;
    }
    char p = '0';
    for (int i = 0; i < l; i++) {
        int j = 0;
        for (; j < 10; j++) {
            char x = '0' + j;
            if (x == p || (!i && x == c))
                continue;
            L z = f[i][j] * r;
            if (k > z)
                k -= z;
            else {
                p = x;
                s[i] = s[m - 1 - i] = s[m + 1 + i] = s[n - 1 - i] = x;
                break;
            }
        }
        if (j == 10)
            return "-1";
    }
    if (c == '?') {
        c = '0' + k - 1;
        s[m] = c + (c >= s[0]);
    }
    return s;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int q;
    cin >> q;
    while (q--) {
        L k;
        string s;
        cin >> k >> s;
        cout << go(s, k) << '\n';
    }
}
