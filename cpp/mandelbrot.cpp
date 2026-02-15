#include <iostream>
#include <chrono>
#include <cstdlib>

int mandel(double cr, double ci, int max_iter) {
    double zr = 0, zi = 0;
    for (int i = 0; i < max_iter; i++) {
        double zr2 = zr * zr, zi2 = zi * zi;
        if (zr2 + zi2 > 4.0) return i;
        zi = 2 * zr * zi + ci;
        zr = zr2 - zi2 + cr;
    }
    return max_iter;
}

int main(int argc, char **argv) {
    int size = (argc > 1) ? std::atoi(argv[1]) : 2000;
    int max_iter = (argc > 2) ? std::atoi(argv[2]) : 50;
    double xmin = -2.5, xmax = 1.0, ymin = -1.0, ymax = 1.0;
    auto start = std::chrono::high_resolution_clock::now();
    int count = 0;
    for (int y = 0; y < size; y++) {
        double cy = ymin + (ymax - ymin) * y / size;
        for (int x = 0; x < size; x++) {
            double cx = xmin + (xmax - xmin) * x / size;
            count += mandel(cx, cy, max_iter);
        }
    }
    auto end = std::chrono::high_resolution_clock::now();
    double ms = std::chrono::duration<double, std::milli>(end - start).count();
    std::cout << "benchmark=mandelbrot language=cpp time_ms=" << ms << " result=" << count << "\n";
    return 0;
}
