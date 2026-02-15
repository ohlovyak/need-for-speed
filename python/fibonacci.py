#!/usr/bin/env python3
import sys
import time

def fib(n: int) -> int:
    if n <= 1:
        return n
    a, b = 0, 1
    for _ in range(2, n + 1):
        a, b = b, a + b
    return b

def main():
    n = int(sys.argv[1]) if len(sys.argv) > 1 else 40
    runs = int(sys.argv[2]) if len(sys.argv) > 2 else 10
    start = time.perf_counter()
    result = 0
    for _ in range(runs):
        result = fib(n)
    ms = (time.perf_counter() - start) * 1000
    print(f"benchmark=fibonacci language=python time_ms={ms:.2f} result={result}")

if __name__ == "__main__":
    main()
