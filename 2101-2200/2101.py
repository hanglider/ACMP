from math import comb

k, n = map(int, input().split())
print(sum(comb(n, i) for i in range(n + 1) if (2 * i - n) % k == 0) % 998244353)
