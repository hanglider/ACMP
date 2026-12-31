x, y = map(int, input().split())
z = min(4 * x, y - 1)
z -= (z - x) % 3
print(z if 4 * z >= x else 0)
