s, k = open(0).read().split()
k = int(k)
R = [(.5, 0)] * (k + 1)
c = 0
m = 9 ** 9
for i, x in enumerate(s):
    w = 'ADOPQRBB'.count(x)
    if w:
        R[c % (k + 1)] = c, i
        c += w
        b, j = R[(c - k) % (k + 1)]
        if b == c - k:
            m = min(m, i - j + 1)
print(m % 9 ** 9 or -1)
