s, t, k = open(0, 'rb').read().split()
a = [len(s)] * 91
for x in t:
    a[x] = int(k)
j = m = 0
for i, x in enumerate(s):
    a[x] -= 1
    while a[x] < 0:
        a[s[j]] += 1
        j += 1
    if i - j >= m:
        m = i - j + 1
print(m)
