#include <iostream>
#include <chrono>
#include <cstdlib>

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
    int n = (argc > 1) ? std::atoi(argv[1]) : 40;
    int runs = (argc > 2) ? std::atoi(argv[2]) : 10;
    auto start = std::chrono::high_resolution_clock::now();
    long long result = 0;
    for (int i = 0; i < runs; i++) result = fib(n);
    auto end = std::chrono::high_resolution_clock::now();
    double ms = std::chrono::duration<double, std::milli>(end - start).count();
    std::cout << "benchmark=fibonacci language=cpp time_ms=" << ms << " result=" << result << "\n";
    return 0;
}
