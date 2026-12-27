from decimal import Decimal
l, v, d, p = map(int, input().split())
print(f'{Decimal(l * (v + d)) / v:.{p}f}')
