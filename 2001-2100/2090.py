from operator import sub

s = input().encode()
k = int(input())
a = bytes(map(abs, map(sub, s, s[1:])))
m = j = 0
for i, x in enumerate(b'\0' + a):
    k -= x
    while k < 0:
        k += a[j]
        j += 1
    if not k:
        m = max(m, i - j + 1)
print(m or -1)
