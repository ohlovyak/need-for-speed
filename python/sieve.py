#!/usr/bin/env python3
import sys
import time

def sieve(n: int) -> int:
    if n < 2:
        return 0
    is_prime = [True] * (n + 1)
    is_prime[0] = is_prime[1] = False
    count = 0
    for i in range(2, n + 1):
        if is_prime[i]:
            count += 1
            for j in range(i * 2, n + 1, i):
                is_prime[j] = False
    return count

def main():
    n = int(sys.argv[1]) if len(sys.argv) > 1 else 10_000_000
    start = time.perf_counter()
    result = sieve(n)
    ms = (time.perf_counter() - start) * 1000
    print(f"benchmark=sieve language=python time_ms={ms:.2f} result={result}")

if __name__ == "__main__":
    main()
