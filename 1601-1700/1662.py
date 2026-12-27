def w():
    n = (r*r - y*y)**0.5 + x 
    m = -1*(r*r - y*y)**0.5 + x 
    a = []
    a.append(n)
    a.append(m)
    return sorted(a)
    #такие х в кот у = 0 

x, y, r = map(float, input().split())
if abs(y) > r:
    print(0)
elif abs(y) ==  r:
    print(1)
    print('%.6f' % x)
else:
    print(2)
    a = w()
    for i in a:
        print('%.6f' %  i)