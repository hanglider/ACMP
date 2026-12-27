n = int(input())
k = int(input())
s = "1" + "0"*(n-1)
for i in range(int(s), int(s)*10-1):
	if i % k == 0:
		print(i)
		raise SystemExit
print("NO")