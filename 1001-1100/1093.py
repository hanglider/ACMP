n = int(input())
g = [{j for j, x in enumerate(input().split()) if x == '1'} for i in range(n)]
a = [0] * n
def f(s):
    if not s:
        print(*a)
        exit()
    i = max((len({a[j] for j in g[i]} - {0}), len(g[i]), i) for i in s)[2]
    for c in k - {a[j] for j in g[i]}:
        a[i] = c
        f(s - {i})
    a[i] = 0
for m in range(1, 5):
    k = set(range(1, m + 1))
    f(set(range(n)))
