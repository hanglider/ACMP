a, b, c, d = map(int, input().split())
print(sum(max(0, min(b // i, d // 2 - i) - max(i - 1, (a - 1) // i, (c - 1) // 2 - i)) for i in range(1, int(b ** .5) + 1)))
