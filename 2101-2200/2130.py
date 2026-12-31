from itertools import product

k = int(input())
for a in product('02468', repeat=4):
    for i, j in product('13579', repeat=2):
        n = int(''.join(a) + '12' + i + '4' + j)
        if n % k == 0:
            print(n, n // k)
