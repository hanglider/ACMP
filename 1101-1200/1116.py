a, b, c, d, e, f = map(int, open(0).read().split())
print((d - a) * 3600 + (e - b) * 60 + f - c)
