#!/usr/bin/env bash
# Build all benchmark implementations (skips languages without compilers)

set -e
cd "$(dirname "$0")"

echo "Building benchmarks..."

# C
mkdir -p c/bin
echo "  [C]"
if command -v gcc &>/dev/null; then
    gcc -O3 -o c/bin/sieve c/sieve.c 2>/dev/null || true
    gcc -O3 -o c/bin/fibonacci c/fibonacci.c 2>/dev/null || true
    gcc -O3 -o c/bin/matrix c/matrix.c 2>/dev/null || true
    gcc -O3 -o c/bin/quicksort c/quicksort.c 2>/dev/null || true
    gcc -O3 -o c/bin/mandelbrot c/mandelbrot.c 2>/dev/null || true
elif command -v clang &>/dev/null; then
    clang -O3 -o c/bin/sieve c/sieve.c 2>/dev/null || true
    clang -O3 -o c/bin/fibonacci c/fibonacci.c 2>/dev/null || true
    clang -O3 -o c/bin/matrix c/matrix.c 2>/dev/null || true
    clang -O3 -o c/bin/quicksort c/quicksort.c 2>/dev/null || true
    clang -O3 -o c/bin/mandelbrot c/mandelbrot.c 2>/dev/null || true
fi

# C++
mkdir -p cpp/bin
echo "  [C++]"
if command -v g++ &>/dev/null; then
    g++ -O3 -o cpp/bin/sieve cpp/sieve.cpp 2>/dev/null || true
    g++ -O3 -o cpp/bin/fibonacci cpp/fibonacci.cpp 2>/dev/null || true
    g++ -O3 -o cpp/bin/matrix cpp/matrix.cpp 2>/dev/null || true
    g++ -O3 -o cpp/bin/quicksort cpp/quicksort.cpp 2>/dev/null || true
    g++ -O3 -o cpp/bin/mandelbrot cpp/mandelbrot.cpp 2>/dev/null || true
elif command -v clang++ &>/dev/null; then
    clang++ -O3 -o cpp/bin/sieve cpp/sieve.cpp 2>/dev/null || true
    clang++ -O3 -o cpp/bin/fibonacci cpp/fibonacci.cpp 2>/dev/null || true
    clang++ -O3 -o cpp/bin/matrix cpp/matrix.cpp 2>/dev/null || true
    clang++ -O3 -o cpp/bin/quicksort cpp/quicksort.cpp 2>/dev/null || true
    clang++ -O3 -o cpp/bin/mandelbrot cpp/mandelbrot.cpp 2>/dev/null || true
fi

# Rust
echo "  [Rust]"
mkdir -p rust/bin
if command -v rustc &>/dev/null; then
    rustc -O -o rust/bin/sieve rust/sieve.rs 2>/dev/null || true
    rustc -O -o rust/bin/fibonacci rust/fibonacci.rs 2>/dev/null || true
    rustc -O -o rust/bin/matrix rust/matrix.rs 2>/dev/null || true
    rustc -O -o rust/bin/quicksort rust/quicksort.rs 2>/dev/null || true
    rustc -O -o rust/bin/mandelbrot rust/mandelbrot.rs 2>/dev/null || true
else
    echo "    (skipped - rustc not configured)"
fi

# Go
echo "  [Go]"
mkdir -p go/bin
if command -v go &>/dev/null; then
    go build -o go/bin/sieve go/sieve.go 2>/dev/null || true
    go build -o go/bin/fibonacci go/fibonacci.go 2>/dev/null || true
    go build -o go/bin/matrix go/matrix.go 2>/dev/null || true
    go build -o go/bin/quicksort go/quicksort.go 2>/dev/null || true
    go build -o go/bin/mandelbrot go/mandelbrot.go 2>/dev/null || true
fi

# Java
echo "  [Java]"
mkdir -p java/bin
if command -v javac &>/dev/null; then
    javac -d java/bin java/*.java 2>/dev/null || true
fi

echo "Done. Run ./run_all.sh to execute benchmarks."
