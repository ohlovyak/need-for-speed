#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void swap(int *a, int *b) {
    int t = *a; *a = *b; *b = t;
}

int partition(int *a, int lo, int hi) {
    int p = a[hi], i = lo;
    for (int j = lo; j < hi; j++) {
        if (a[j] <= p) swap(&a[i++], &a[j]);
    }
    swap(&a[i], &a[hi]);
    return i;
}

void quicksort(int *a, int lo, int hi) {
    if (lo < hi) {
        int p = partition(a, lo, hi);
        quicksort(a, lo, p - 1);
        quicksort(a, p + 1, hi);
    }
}

int main(int argc, char **argv) {
    int n = (argc > 1) ? atoi(argv[1]) : 2000000;
    int *a = (int *)malloc(n * sizeof(int));
    srand(42);
    for (int i = 0; i < n; i++) a[i] = rand();
    clock_t start = clock();
    quicksort(a, 0, n - 1);
    clock_t end = clock();
    long long sum = 0;
    for (int i = 0; i < n; i++) sum += a[i];
    double ms = (double)(end - start) / CLOCKS_PER_SEC * 1000;
    printf("benchmark=quicksort language=c time_ms=%.2f result=%lld\n", ms, sum);
    free(a);
    return 0;
}
