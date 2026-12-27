from decimal import *

n = int(input())
r = range(n)
a = bytearray(b'0') * n
p = 0
d = 49
while r:
    for i in r[p::2]:
        a[i] = d
        d ^= 1
    r, p = r[1 - p::2], p ^ len(r) % 2

getcontext().prec = n
b = Decimal(1 << 512)
v = [int(a[max(0, i - 512):i], 2) for i in range(n, 0, -512)]
while len(v) > 1:
    v += [0]
    v = [x + y * b for x, y in zip(v[::2], v[1::2])]
    b *= b
print(v[0])
