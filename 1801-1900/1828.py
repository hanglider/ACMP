res = []
for j in range(int(input())):
	n, a, b = map(int, input().split())
	ans = (a//n)*(b//n)*n+(a%n+1)*(b//n)+(b%n+1)*(a//n)+max(0,(a%n)+(b%n)-n+1)
	res += [str(ans)]
print("\n".join(res))	