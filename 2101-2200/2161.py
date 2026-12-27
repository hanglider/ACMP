n = int(input())
p = n + 1
print(p if all(p % d for d in range(2, int(p ** .5) + 1)) else 1)