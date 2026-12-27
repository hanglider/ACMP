from functools import cache
@cache
def f(a, b):
    if any(b & m == m for m in (7, 56, 448, 73, 146, 292, 273, 84)):
        return -1, 0
    return max(((-f(b, a | 1 << i)[0], i) for i in range(9) if not (a | b) >> i & 1), default=(0, 0))
a = b = 0
p = int(input())
for j in range(p, 10, 2):
    if j > 1:
        x, y = map(int, input().split())
        b |= 1 << (x + 3 * y - 4)
    i = f(a, b)[1]
    a |= 1 << i
    print(i % 3 + 1, i // 3 + 1, flush=True)
