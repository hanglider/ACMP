for s in list(open(0))[1:]:
    a, b, c = map(int, s.split())
    print(a + b // 2 + 1, end=' ')
