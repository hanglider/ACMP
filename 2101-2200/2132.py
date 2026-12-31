from fnmatch import fnmatch

n = int(input())
s = input()
a = []
b = [(1, 1, 60)]
for p in 2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53:
    a += b
    c = []
    for x, d, k in b:
        for i in range(1, k + 1):
            x *= p
            if x > n:
                break
            c.append((x, d * (i + 1), i))
    b = c
m = f = 0
for x, d, k in sorted(a):
    if d > m:
        m = d
        if fnmatch(str(x), s):
            print(x, d)
            f = 1
if not f:
    print(-1, -1)
