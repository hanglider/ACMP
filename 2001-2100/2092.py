a, b, c, k = open(0).read().splitlines()
d = {(i, j): i not in b for i in a for j in a if i != j}
for _ in range(int(k) - 2):
    t = {i: sum(d[j, i] for j in a if j != i) for i in a}
    d = {(i, j): t[i] - (i in c) * d[j, i] for i, j in d}
print(sum(d[i, j] for i, j in d if j not in b))
