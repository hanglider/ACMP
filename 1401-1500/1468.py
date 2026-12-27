x = int(input())
if x == 0:
	print(1)
	raise SystemExit
if x > 0:
	print(x-1)
else:
	if (abs(x) >= int(10**(len(str(x))-2))-1) and (abs(x) < int(10**(len(str(x))-2))+2):
		if x % 2 == 0:
			print(x+1)
		else:
			print(x+2)
	else:
		if x % 2 == 0:
			print(x-1)
		else:
			print(x-2)