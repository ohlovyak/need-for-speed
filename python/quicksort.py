#!/usr/bin/env python3
import random
import sys
import time

def partition(a: list, lo: int, hi: int) -> int:
    p = a[hi]
    i = lo
    for j in range(lo, hi):
        if a[j] <= p:
            a[i], a[j] = a[j], a[i]
            i += 1
    a[i], a[hi] = a[hi], a[i]
    return i

def quicksort(a: list, lo: int, hi: int) -> None:
    if lo < hi:
        p = partition(a, lo, hi)
        quicksort(a, lo, p - 1)
        quicksort(a, p + 1, hi)

def main():
    n = int(sys.argv[1]) if len(sys.argv) > 1 else 2_000_000
    rng = random.Random(42)
    a = [rng.randint(0, 2**31 - 1) for _ in range(n)]
    start = time.perf_counter()
    quicksort(a, 0, n - 1)
    ms = (time.perf_counter() - start) * 1000
    result = sum(a)
    print(f"benchmark=quicksort language=python time_ms={ms:.2f} result={result}")

if __name__ == "__main__":
    main()
