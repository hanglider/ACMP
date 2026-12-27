#include <bits/stdc++.h>
using namespace std;
int rev(int x) {
    int r = 0;
    while (x > 0) {
        r = r * 10 + x % 10;
        x /= 10;
    }
    return r;
}
vector<bool> sieve(int n) {
    vector<bool> is_prime(n + 1, true);
    is_prime[0] = is_prime[1] = false;
    for (int i = 2; i * i <= n; ++i) {
        if (is_prime[i]) {
            for (long long j = (long long)i * i; j <= n; j += i) {
                is_prime[j] = false;
            }
        }
    }
    return is_prime;
}

const int prefix[] = {
    0, 4229, 8263, 8264, 13507, 13508, 13514, 13514, 28654, 28655,
    34404, 36739, 39222, 41955, 44939, 48128, 51492, 55052, 58837, 62847,
    67006, 67007, 67007, 67007, 67007, 67007, 67007, 67007, 67007, 67007,
    67008, 73039, 78537, 83640, 88458, 92944, 97046, 100846, 104216, 107272,
    109957, 109957, 109957, 109957, 109957, 109957, 109957, 109957, 109957, 109957,
    109957, 109959, 109960, 109960, 109962, 109963, 109963, 109963, 109963, 109963,
    109967, 109968, 109968, 109968, 109968, 109968, 109968, 109968, 109968, 109969,
    109969, 120209, 130990, 142365, 154019, 166327, 179116, 192482, 206350, 220818,
    235870, 235870, 235870, 235870, 235870, 235870, 235870, 235870, 235870, 235870,
    235870, 241178, 246423, 251403, 256285, 261093, 265709, 270236, 274575, 278868,
    283124
};

int main() {
    int n;
    cin >> n;
    int block = n / 1000000;
    int ans = prefix[block];
    auto prime = sieve(10000);
    vector<int> primes;
    for (int i = 2; i <= 10000; ++i)
        if (prime[i]) primes.push_back(i);

    for (int x = block * 1000000 + 2; x <= n; x += 2) {
        int y = rev(x);
        if (y >= x) continue;
        int r = x % y;
        if (r < 2 || (r != 2 && r % 2 == 0)) continue;
        bool ok = true;
        for (int p : primes) {
            if (p * p > r) break;
            if (r % p == 0) {
                ok = false;
                break;
            }
        }
        ans += ok;
    }
    cout << ans << '\n';
    return 0;
}
