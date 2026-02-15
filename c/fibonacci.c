#include <stdio.h>
#include <stdlib.h>
#include <time.h>

long long fib(int n) {
    if (n <= 1) return n;
    long long a = 0, b = 1;
    for (int i = 2; i <= n; i++) {
        long long t = a + b;
        a = b;
        b = t;
    }
    return b;
}

int main(int argc, char **argv) {
    int n = (argc > 1) ? atoi(argv[1]) : 40;
    int runs = (argc > 2) ? atoi(argv[2]) : 10;
    clock_t start = clock();
    long long result = 0;
    for (int i = 0; i < runs; i++) result = fib(n);
    clock_t end = clock();
    double ms = (double)(end - start) / CLOCKS_PER_SEC * 1000;
    printf("benchmark=fibonacci language=c time_ms=%.2f result=%lld\n", ms, result);
    return 0;
}
