s = input()
a = "2"
t = 1
while a != s:
    t += 1
    a += str(2**t)
print(t)