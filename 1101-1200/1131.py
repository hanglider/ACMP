def rec(x):
    return a*x**3 + b*x**2 + c*x + d 

a, b, c, d = map(int, input().split())

if a < 0:
    a *= -1
    b *= -1
    c *= -1
    d *= -1

l, r, f = 0, 0, 0
if d < 0:
    l = 0 
    r = 1e18
else:
    if d == 0:
        print(0)
        raise SystemExit
    else:
        f = 1
        l = -1e18
        r = 0 

eps = 0.000001
for i in range(1, 10000):
    m = (l+r) / 2
    val = rec(m)
    if abs(val) <= eps:
        print(m)
        raise SystemExit
    if f:
        if val > 0:
            r = m 
        else:
            l = m 
    else:
        if val < 0:
            l = m 
        else:
            r = m 

