#include <bits/stdc++.h>
using namespace std;

const int n = 10000000;
bool a[n];
char b[11000000];

int main() {
    string s;
    cin >> s;
    for (int i = 2; i * i < n; i++)
        if (!a[i])
            for (int j = i * i; j < n; j += i)
                a[j] = true;
    char *p = b;
    for (int i = 2; i < n; i++) {
        if (a[i])
            continue;
        string t = to_string(i);
        int j = 0, k = 0, h = -1, l = 0;
        while (t[j]) {
            if (s[k] == '*') {
                h = ++k;
                l = j;
            } else if (s[k] == '?' || s[k] == t[j]) {
                j++;
                k++;
            } else if (h < 0)
                break;
            else {
                j = ++l;
                k = h;
            }
        }
        while (s[k] == '*')
            k++;
        if (!t[j] && !s[k]) {
            int x = 1;
            for (char c : t)
                x *= c - '0';
            p = copy(t.begin(), t.end(), p);
            *p++ = ' ';
            p = to_chars(p, b + sizeof b, x).ptr;
            *p++ = '\n';
        }
    }
    fwrite(b, 1, p - b, stdout);
}
