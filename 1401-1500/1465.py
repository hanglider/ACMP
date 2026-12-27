l, r = 1, 10 ** 9
while 1:
    m = (l + r) // 2
    print(m, flush=True)
    s = input()
    if s == '=':
        break
    if s == '<':
        r = m - 1
    else:
        l = m + 1
