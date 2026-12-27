n, p = map(int, input().split())
print('[' + ('*' * (n * p // 100)).ljust(n, '.') + ']')
