#include <bits/stdc++.h>
#include <unordered_map>
#include <unordered_set>
#include <chrono>
#include <random>
#include <iostream>
#define sqr(x) (x)*(x)
#define IOS ios::sync_with_stdio(0); cout.tie(0); cin.tie(0); cout.setf(ios::fixed); cout.precision(10);
#define int long long
#define pii pair<int,int>
//#define double long double
//#define local
using namespace std;
using namespace chrono;
mt19937_64 rnd(chrono::steady_clock::now().time_since_epoch().count());
int32_t main() {
    IOS;
    int n;
    cin >> n;
    map<int, int>pos;
    pos[0] = 0;
    int ans = 0;
    int pref = 0;
    for (int i = 1; i <= n; i++) {
        int x;
        cin >> x;
        pref += x;
        if (pos.find(pref) != pos.end()) ans = max(ans, i - pos[pref]);
        else pos[pref] = i;
    }
    cout << ans << "\n";
}