x = input()
k = int(input())
n = len(x)
print(min(s for i in range(10) for j in range(10) for p in range(n) if (s := str(i) * p + str(j if k else i) + str(i) * (n - p - 1)) >= x))
