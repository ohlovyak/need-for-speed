#!/usr/bin/env python3
import sys
import time

def matmul(n: int, A: list, B: list, C: list) -> None:
    for i in range(n):
        for k in range(n):
            a = A[i * n + k]
            for j in range(n):
                C[i * n + j] += a * B[k * n + j]

def main():
    n = int(sys.argv[1]) if len(sys.argv) > 1 else 400
    A = [0.1] * (n * n)
    B = [0.2] * (n * n)
    C = [0.0] * (n * n)
    start = time.perf_counter()
    matmul(n, A, B, C)
    ms = (time.perf_counter() - start) * 1000
    result = sum(C)
    print(f"benchmark=matrix language=python time_ms={ms:.2f} result={result:.0f}")

if __name__ == "__main__":
    main()
