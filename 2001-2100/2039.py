from math import comb as c, factorial as f

n, p, q = map(int, input().split())
m = n - p
s = 0
for k in range(q, m + 1):
    a = sum((-1) ** i * c(k, i) * f(m - i) for i in range(k + 1))
    s += c(m, k) * c(10 - n, m - k) * a
print(c(n, p) * s)
