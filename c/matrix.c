#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void matmul(int n, double *A, double *B, double *C) {
    for (int i = 0; i < n; i++) {
        for (int k = 0; k < n; k++) {
            double a = A[i * n + k];
            for (int j = 0; j < n; j++) {
                C[i * n + j] += a * B[k * n + j];
            }
        }
    }
}

int main(int argc, char **argv) {
    int n = (argc > 1) ? atoi(argv[1]) : 400;
    double *A = (double *)calloc(n * n, sizeof(double));
    double *B = (double *)calloc(n * n, sizeof(double));
    double *C = (double *)calloc(n * n, sizeof(double));
    for (int i = 0; i < n * n; i++) {
        A[i] = 0.1; B[i] = 0.2;
    }
    clock_t start = clock();
    matmul(n, A, B, C);
    clock_t end = clock();
    double sum = 0;
    for (int i = 0; i < n * n; i++) sum += C[i];
    double ms = (double)(end - start) / CLOCKS_PER_SEC * 1000;
    printf("benchmark=matrix language=c time_ms=%.2f result=%.0f\n", ms, sum);
    free(A); free(B); free(C);
    return 0;
}
