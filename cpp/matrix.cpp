#include <iostream>
#include <vector>
#include <chrono>
#include <cstdlib>
#include <cstring>

void matmul(int n, const std::vector<double> &A, const std::vector<double> &B, std::vector<double> &C) {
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
    int n = (argc > 1) ? std::atoi(argv[1]) : 400;
    std::vector<double> A(n * n, 0.1), B(n * n, 0.2), C(n * n, 0);
    auto start = std::chrono::high_resolution_clock::now();
    matmul(n, A, B, C);
    auto end = std::chrono::high_resolution_clock::now();
    double sum = 0;
    for (double x : C) sum += x;
    double ms = std::chrono::duration<double, std::milli>(end - start).count();
    std::cout << "benchmark=matrix language=cpp time_ms=" << ms << " result=" << (long long)sum << "\n";
    return 0;
}
