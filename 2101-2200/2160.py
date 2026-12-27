import sys

def max_parts(k: int) -> int:
    return 1 + k + k * (k - 1) // 2 + k * (k - 1) * (k - 2) // 6

def main() -> None:
    data = sys.stdin.read().strip().split()
    if not data:
        return
    n = int(data[0])
    k = 0
    while max_parts(k) < n:
        k += 1
    print(k)

if __name__ == "__main__":
    main()