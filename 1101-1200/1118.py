h,a,b =map(int, input().split())
n = 1
if a < h:
	n += (h-a)//(a-b)
	if (h-a)%(a-b) > 0: 
		n += 1
print(n)