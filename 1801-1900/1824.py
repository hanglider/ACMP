n = int(input())
*a, = map(int, input().split())
q = int(input())
t = sum(a)
c = 0
ans = []
for i in range(q):
    s = list(map(int, input().split()))
    if len(s) == 3:
        cur = (s[1] - 1 - c) % n
        t += s[2]
        t -= a[cur]
        a[cur] = s[2]
    else:
        c += s[1]
        c = c % n
    ans.append(str(t))
print("\n".join(ans))