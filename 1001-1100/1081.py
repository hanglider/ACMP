n = int(input())
a = list(map(int, input().split()))
prev = [0]*(n+1)
for i in range(1,n+1):
    prev[i] = prev[i-1] + a[i-1]
for _ in range(int(input())):
    l, r = map(int, input().split())
    print(prev[r]-prev[l-1],end=' ')