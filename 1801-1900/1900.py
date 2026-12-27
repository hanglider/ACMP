n = (int(input()) + 1) // 2
s = 1
b = 10 ** 6
for i in range(1, n, b):
    m = min(b, n - i)
    a = bytearray(m)
    for p in range(3, int((2 * n) ** .5) + 1, 2):
        j = max(p * p // 2 - i, (p // 2 - i) % p)
        a[j::p] = b'1' * ((m - j + p - 1) // p)
    s += a.count(0)
print(s)
