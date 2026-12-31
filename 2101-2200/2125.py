from collections import defaultdict

l, r, k = map(int, input().split())
r = str(r + 1)
m = 998244353
v = 1, 1, 1, 3, 1, 5, 1, 7, 1, 9
q = [1]
for x in q:
    q += [y for y in (3 * x, 5 * x, 7 * x) if k % y == 0 and y not in q]
q.sort()

d = defaultdict(int)
a = b = 1
for i, j in zip(map(int, str(l).zfill(len(r))), map(int, r)):
    for x in q:
        d[x] = (6 * d[x] + d[3 * x] + d[5 * x] + d[7 * x] + d[9 * x]) % m
    for p, c, s in (a, i, -1), (b, j, 1):
        for z in v[:c]:
            if k % (p * z) == 0:
                d[k // (p * z)] += s
    a *= v[i]
    b *= v[j]
print(d[1] % m)
