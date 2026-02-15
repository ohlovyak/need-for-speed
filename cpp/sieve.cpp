#include <iostream>
#include <vector>
#include <chrono>
#include <cstdlib>

int sieve(int n) {
    if (n < 2) return 0;
    std::vector<bool> is_prime(n + 1, true);
    is_prime[0] = is_prime[1] = false;
    int count = 0;
    for (int i = 2; i <= n; i++) {
        if (is_prime[i]) {
            count++;
            for (int j = i * 2; j <= n; j += i) is_prime[j] = false;
        }
    }
    return count;
}

int main(int argc, char **argv) {
    int n = (argc > 1) ? std::atoi(argv[1]) : 10000000;
    auto start = std::chrono::high_resolution_clock::now();
    int result = sieve(n);
    auto end = std::chrono::high_resolution_clock::now();
    double ms = std::chrono::duration<double, std::milli>(end - start).count();
    std::cout << "benchmark=sieve language=cpp time_ms=" << ms << " result=" << result << "\n";
    return 0;
}
