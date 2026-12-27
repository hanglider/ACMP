def binpow(a, n):  
  if n == 0:
    return [[1, 0], [0, 1]]
  if n % 2 == 1:
    return pr(binpow(a, n - 1), a)
  b = binpow(a, n // 2)
  return pr(b, b)
 
def pr(a, b):
  c = [[0]*2 for i in range(2)] 
  for r in range(len(a)):
    for i in range(len(a)):
      for j in range(len(a)):
        c[i][j] += a[i][r] * b[r][j]
  return c

def f2(n):
  if n == 0:
      print(0)
      return
  a = [[0, 1],
       [1, 1]]
  t = binpow(a, n-1)
  return t[0][0] + t[0][1]

print(f2(int(input())))