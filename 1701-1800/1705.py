n, m, a, b, c = map(int, input().split())
print((n * m - 1) * c + 2 * (min(n, m) - 1) * min(a, b))
