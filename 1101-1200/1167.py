s = []
for c in input():
    if c == ')':
        f, a, b = s[-3:]
        s[-3:] = [min(a, b) if f == 'm' else max(a, b)]
    elif c not in '(,':
        s.append(c)
print(*s)
