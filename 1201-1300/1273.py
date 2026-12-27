n, x, y = (int(i) - 1 for i in open(0).read().split())
d = 0
while n >= 0:
    a = x >> n & 1
    b = y >> n & 1
    d = d * 4 + (3 * a ^ b)
    if not b:
        x, y = y ^ -a, x ^ -a
    n -= 1
print(d)
