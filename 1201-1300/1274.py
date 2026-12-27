n, s = map(int, input().split())
a = list(map(int, input().split()))
l = h = a[-1]
x = y = s
for p in reversed(a):
    l = min(l, p)
    h = max(h, p)
    k, r = divmod(s, p)
    x = min(x, k * l + r)
    y = max(y, k * h + r)
print(x, y)
