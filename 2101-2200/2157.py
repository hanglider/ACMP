_, *a = map(int, open(0).read().split())
p = [2e9]
s = [2e9]
for v, w in zip(a, a[:0:-1]):
    p += min(p[-1], v),
    s += min(s[-1], w),
m = min(a)
l = r = a.index(m)
x = m
while 1:
    x = max(x, min(p[l], s[~r], -m))
    if p[l] < s[~r]:
        l -= 1
        v = a[l]
    elif s[~r] < 2e9:
        r += 1
        v = a[r]
    else:
        break
    m = max(m, v)
print(x)
