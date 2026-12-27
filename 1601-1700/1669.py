w, h, l, v, n, *a = map(int, open(0).read().split())
print(min(v, max(0, v + sum(a) - w * h * l)))
