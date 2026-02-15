#!/usr/bin/env python3
import sys
import time

def mandel(cr: float, ci: float, max_iter: int) -> int:
    zr, zi = 0.0, 0.0
    for i in range(max_iter):
        zr2, zi2 = zr * zr, zi * zi
        if zr2 + zi2 > 4.0:
            return i
        zi = 2 * zr * zi + ci
        zr = zr2 - zi2 + cr
    return max_iter

def main():
    size = int(sys.argv[1]) if len(sys.argv) > 1 else 2000
    max_iter = int(sys.argv[2]) if len(sys.argv) > 2 else 50
    xmin, xmax, ymin, ymax = -2.5, 1.0, -1.0, 1.0
    start = time.perf_counter()
    count = 0
    for y in range(size):
        cy = ymin + (ymax - ymin) * y / size
        for x in range(size):
            cx = xmin + (xmax - xmin) * x / size
            count += mandel(cx, cy, max_iter)
    ms = (time.perf_counter() - start) * 1000
    print(f"benchmark=mandelbrot language=python time_ms={ms:.2f} result={count}")

if __name__ == "__main__":
    main()
