#include <bits/stdc++.h>
using namespace std;
int main() {
    int N, K;
    cin >> N >> K;
    int M = 2 * N - K;
    int n_val = N;
    double comb = 1.0;
    int k = min(n_val, M - n_val);
    if (k < 0) k = 0;
    for (int i = 1; i <= k; i++) {
        comb *= (double)(M - k + i) / (double)i;
    }
    double prob = comb;
    for (int i = 0; i < M; i++) {
        prob *= 0.5;
    }
    cout << fixed << setprecision(12) << prob << endl;
    return 0;
}
