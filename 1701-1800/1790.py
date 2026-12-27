m, n = map(int, input().split())
a = [0] * n
t = 0
for t, i in sorted((j * x + (j - 1) // z * y, i) for i in range(n) for x, z, y in [map(int, input().split())] for j in range(1, m + 1))[:m]:
    a[i] += 1
print(t)
print(*a)
