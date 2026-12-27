import math
a1, a2, a3, a4 = map(int, input().split())
kol = min(a1,a2) + min(a3,a4)
print(math.isqrt(kol))