a, b, k, m, x = map(int, input().split())
l, r = 0, 1e121.__trunc__()
while r > l + 1:
	mid = (r + l) // 2
	if x - (a*mid + k*mid) + (a*(mid//b)) + (k*(mid//m)) <= 0:
		r = mid
	else:
		l = mid
print(r)