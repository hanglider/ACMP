a = list(map(int, input()))
n = len(a)
p = 998244353
b = [0]
c = 1
for k in range(n - 1, 0, -1):
    d = pow(n - k, -1, p)
    c = c * (k + 1) * d % p
    a = [((k - i) * a[i] + (i + 1) * a[i + 1]) * d % p for i in range(k)]
    b.append(sum(x * (c - x) for x in a) % p)
print(*b[::-1])
