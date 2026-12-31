s = input().encode()
a = [0] * 91
m = 9 ** 9
j = k = 0
for i, x in enumerate(s):
    k += not a[x]
    a[x] += 1
    while k == 26:
        m = min(m, i - j + 1)
        y = s[j]
        a[y] -= 1
        k -= not a[y]
        j += 1
print(m % 9 ** 9 or -1)
