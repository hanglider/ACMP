a, b = map(int, input().split())
if max(a,b) % min(a,b) == 0:
	print(1)
else:
	print(666)