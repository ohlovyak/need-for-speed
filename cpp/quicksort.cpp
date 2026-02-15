#include <iostream>
#include <vector>
#include <cstdlib>
#include <chrono>

void swap(int &a, int &b) {
    int t = a; a = b; b = t;
}

int partition(std::vector<int> &a, int lo, int hi) {
    int p = a[hi], i = lo;
    for (int j = lo; j < hi; j++) {
        if (a[j] <= p) swap(a[i++], a[j]);
    }
    swap(a[i], a[hi]);
    return i;
}

void quicksort(std::vector<int> &a, int lo, int hi) {
    if (lo < hi) {
        int p = partition(a, lo, hi);
        quicksort(a, lo, p - 1);
        quicksort(a, p + 1, hi);
    }
}

int main(int argc, char **argv) {
    int n = (argc > 1) ? std::atoi(argv[1]) : 2000000;
    std::vector<int> a(n);
    std::srand(42);
    for (int i = 0; i < n; i++) a[i] = std::rand();
    auto start = std::chrono::high_resolution_clock::now();
    quicksort(a, 0, n - 1);
    auto end = std::chrono::high_resolution_clock::now();
    long long sum = 0;
    for (int x : a) sum += x;
    double ms = std::chrono::duration<double, std::milli>(end - start).count();
    std::cout << "benchmark=quicksort language=cpp time_ms=" << ms << " result=" << sum << "\n";
    return 0;
}
