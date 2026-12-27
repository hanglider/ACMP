def f(x):
    s = 0
    for i in range(n):
        if z[i] >= x:
            s += a[i]*x
        else:
            s += a[i]*z[i] + b[i]*(x-z[i])
    return s

n, p = map(int, input().split())
a, z, b = [], [], []
for _ in range(n):
    zz, aa, bb = map(int, input().split())
    z.append(zz)
    a.append(aa)
    b.append(bb)

l, r = 1, int(1e18)
while r > l + 1:
    x = (l+r) // 2
    if f(x) >= p:
        r = x
    else:
        l = x

print(r)