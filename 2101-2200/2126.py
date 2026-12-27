I = open(0).read().split()
n = int(I[0])
a = sorted(map(int, I[1:]))
ans = 0
for i in range(n):
    j = i + 1
    ai = a[i]
    for k in range(i + 1, n):
        ak = a[k]
        while j < k and ai + a[j] <= ak:
            j += 1
        ans += k - j
print(ans % 998244353)