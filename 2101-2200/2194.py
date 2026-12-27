from fractions import Fraction
from math import isqrt

ds = [
    Fraction(2 * i + 1, 2048).limit_denominator(16).as_integer_ratio()
    for i in range(1024)
]

for n in map(int, open(0).read().split()):
    n += 1
    h = isqrt(n)
    g = 2 * n * (n - 1) + h * h * (h - 1)
    l = min(h, 3 * isqrt(isqrt(n) * isqrt(isqrt(n))))
    s = sum((q := n // k) * (q + 2 * k - 3) for k in range(1, l + 1))
    l += 1
    while l <= h:
        w = max(16, isqrt(l**3 // n))
        r = min(l + w, h)
        m = (r + l) // 2
        d, f = divmod(n, m * m)
        u, b = ds[f * 1024 // (m * m)]
        a = d * b + u
        bn = b * n
        left = a * l + bn // l
        right = a * r + bn // r
        t = left if a * l * l >= bn else right if a * r * r <= bn else isqrt(4 * a * bn)
        for k in range(l, min(r + 1, l + b)):
            q = (t - a * k) // b
            v = (r - k) // b + 1
            j = v * (v - 1) // 2
            s += (
                v * q * (q + 2 * k - 3)
                + j * (2 * q * (b - a) - a * (2 * k - 3))
                + a * (a - 2 * b) * j * (2 * v - 1) // 3
            )
        inv = pow(a, -1, b) if b > 1 else 0
        for c in range(t + 1, max(left, right) + 1):
            z = (c * inv - l) % b + l
            v = (r - z) // b + 1
            disc = c * c - 4 * a * bn
            acc = v * (2 * ((c - a * z) // b + z - 2) + (v - 1) * (b - a))
            if disc > 0:
                root = isqrt(disc - 1)
                lo = max(z, (c - root + 2 * a - 1) // (2 * a))
                hi = min(r, (c + root) // (2 * a))
                lo += (z - lo) % b
                if lo <= hi:
                    v = (hi - lo) // b + 1
                    acc -= v * (2 * ((c - a * lo) // b + lo - 2) + (v - 1) * (b - a))
            s += acc
        l = r + 1
    s = g - s
    k = 2
    while k * k * k <= n:
        q = n // (k * k)
        while q:
            s -= 2 * (k - 1) * q
            q //= k
        k += 1
    for j in range(1, n // (k * k) + 1):
        q = isqrt(n // j)
        s -= q * (q - 1) - (k - 1) * (k - 2)
    print(sum(map(int, str(s // 2))), end=" ")
