n = int(input())
if n in (1, 4) or n % 4 == 2:
    print('No')
else:
    print('Yes')
    a = 2 - n % 2
    x = (n // a + a) // 2
    print(x, abs(x - a))
