#include <bits/stdc++.h>

using namespace std;

int const MOD = int(1e9 + 7);

int add(int x, int y) {
  // return x + y >= MOD ? x + y - MOD : x + y;
  return (x + y) % MOD;
}

int const N = 8;
using state_t = array<int, N>;

struct Hasher {
  size_t operator()(state_t const& st) const {
    size_t res = 0;
    int f = 1;
    for (int i = 0; i < N; ++i) {
      f *= i + 1;
      res += (st[i] - 1) * f;
    }
    return res;
  }
};

int main() {
  int n, m;
  cin >> n >> m;

  vector<bool> a(N + 1);
  for (int i = 0; i < m; ++i) {
    int x;
    cin >> x;
    a[x] = true;
  }
  // vector<map<state_t, int>> dp(n + 1);
  vector<unordered_map<state_t, int, Hasher>> dp(n + 1);
  state_t initialState{};
  for (int i = 1; i <= N; ++i) {
    initialState[i - 1] = i;
  }
  dp[0][initialState] = 1;
  for (int len = 0; len < n; ++len) {
    for (auto[state, val] : dp[len]) {
      for (int num = 1; num <= N; ++num) {
        if (a[num] && state[num - 1] == num) {
          state_t newState{};
          for (int j = 1; j <= N; ++j) {
            newState[j - 1] = min(state[j - 1] + 1, j);
          }
          newState[num - 1] = 1;
          dp[len + 1][newState] = add(dp[len + 1][newState], val);
        }
      }
    }
  }
  int ans = 0;
  for (auto[state, val] : dp[n]) {
    ans = add(ans, val);
  }
  cout << ans << '\n';
  return 0;
}