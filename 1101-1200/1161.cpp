#include <iostream>
using namespace std;
int z[1000000];
int main() {
    string s;
    cin >> s;
    cout << 0;
    for (int i = 1, l = 0, r = 0; i < s.size(); i++) {
        int &k = z[i];
        if (i < r)
            k = min(r - i, z[i - l]);
        while (s[k] == s[i + k])
            k++;
        if (i + k > r) {
            l = i;
            r = i + k;
        }
        cout << ' ' << k;
    }
}
