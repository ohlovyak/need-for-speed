# Language Speed & Efficiency Benchmarks

A cross-language benchmark suite comparing **C**, **C++**, **Rust**, **Go**, **Java**, and **Python** on common algorithms. Measures execution time and memory allocation.

## Benchmarks

| Benchmark | Description | Default N | What it tests |
|-----------|-------------|-----------|---------------|
| **Sieve** | Sieve of Eratosthenes – count primes ≤ N | 10,000,000 | Array ops, loops, memory |
| **Fibonacci** | Iterative nth Fibonacci (repeated) | n=40, 10 runs | Simple arithmetic, loops |
| **Matrix** | N×N matrix multiplication | 400×400 | Memory access, FP ops |
| **Quicksort** | Sort N random integers | 2,000,000 | Recursion, memory, cache |
| **Mandelbrot** | Mandelbrot set iterations | 2000×2000, 50 iters | Heavy floating-point |

## Output Format

Each benchmark prints:

```
benchmark=<name> language=<lang> time_ms=<ms> result=<value>
```

Optional: `mem_mb=<mb>` when available.

## Quick Start

```bash
# Build all (requires compilers: gcc/clang, g++, rustc, go, javac, python3)
./build.sh

# Run all benchmarks
./run_all.sh

# Run single benchmark (e.g., sieve)
./run_all.sh sieve

# Compare results
./run_all.sh | tee results.txt
```

## Memory Measurement

To measure peak memory (RSS) on macOS:

```bash
/usr/bin/time -l ./c/bin/sieve 10000000 2>&1 | grep maximum
```

On Linux, use `time -v` instead of `time -l`.

## Requirements

- **C**: `gcc` or `clang`
- **C++**: `g++` or `clang++`
- **Rust**: `rustc` (or `cargo`)
- **Go**: `go`
- **Java**: `javac`, `java` (JDK)
- **Python**: `python3`

## Project Structure

```
speed-analysis/
├── build.sh           # Build all implementations
├── run_all.sh         # Run benchmarks, aggregate results
├── c/                 # C implementations
├── cpp/               # C++ implementations
├── rust/              # Rust implementations
├── go/                # Go implementations
├── java/              # Java implementations
└── python/            # Python implementations
```
