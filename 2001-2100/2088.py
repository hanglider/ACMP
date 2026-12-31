s = bytes(map('ADOPQRBB'.count, input()))
k = int(input())
j = 0
m = 9 ** 9
for i, x in enumerate(s):
    k -= x
    while k <= 0:
        if not k:
            m = min(m, i - j + 1)
        k += s[j]
        j += 1
print(m % 9 ** 9 or -1)
