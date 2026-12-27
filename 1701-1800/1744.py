n = int(input())
a = list(map(int, input().split()))
prev = []
prev.append(a[0])
for i in range(1,n):
    prev.append(prev[i-1]+a[i])
pref = prev[0]
suf = prev[n-1]-pref
m = suf * pref
mid = 0
for i in range(1,n-1):
    pref += a[i]
    suf -= a[i]
    t = pref * suf
    if t > m:
        m = t
        mid = i
print(mid+1)