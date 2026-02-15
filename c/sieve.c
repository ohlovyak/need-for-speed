#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include <string.h>

int sieve(int n) {
    if (n < 2) return 0;
    bool *is_prime = (bool *)calloc(n + 1, sizeof(bool));
    if (!is_prime) return -1;
    for (int i = 2; i <= n; i++) is_prime[i] = true;

    int count = 0;
    for (int i = 2; i <= n; i++) {
        if (is_prime[i]) {
            count++;
            for (int j = i * 2; j <= n; j += i) is_prime[j] = false;
        }
    }
    free(is_prime);
    return count;
}

int main(int argc, char **argv) {
    int n = (argc > 1) ? atoi(argv[1]) : 10000000;
    clock_t start = clock();
    int result = sieve(n);
    clock_t end = clock();
    double ms = (double)(end - start) / CLOCKS_PER_SEC * 1000;
    printf("benchmark=sieve language=c time_ms=%.2f result=%d\n", ms, result);
    return 0;
}
