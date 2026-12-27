s = input()
t = s[0]
for i in s:
	if i != t:
		print("YES")
		raise SystemExit
print('NO')