#!/usr/bin/env bash
# Run all benchmarks (or a specific one) and print results

set -e
cd "$(dirname "$0")"

BENCH=${1:-all}
BENCHMARKS="sieve fibonacci matrix quicksort mandelbrot"
LANGUAGES="c cpp rust go java python"

# Java class names (capitalize first letter)
java_class() {
    case $1 in
        sieve) echo Sieve ;;
        fibonacci) echo Fibonacci ;;
        matrix) echo Matrix ;;
        quicksort) echo Quicksort ;;
        mandelbrot) echo Mandelbrot ;;
        *) echo "$1" ;;
    esac
}

run() {
    local bench=$1
    local lang=$2
    local out
    case $lang in
        c)       [ -x c/bin/$bench ] && out=$(./c/bin/$bench 2>/dev/null) ;;
        cpp)     [ -x cpp/bin/$bench ] && out=$(./cpp/bin/$bench 2>/dev/null) ;;
        rust)    [ -x rust/bin/$bench ] && out=$(./rust/bin/$bench 2>/dev/null) ;;
        go)      [ -x go/bin/$bench ] && out=$(./go/bin/$bench 2>/dev/null) ;;
        java)    [ -f java/bin/$(java_class $bench).class ] && out=$(java -cp java/bin $(java_class $bench) 2>/dev/null) ;;
        python)  out=$(python3 python/${bench}.py 2>/dev/null) ;;
        *)       return 1 ;;
    esac
    echo "${out:-}"
}

echo "=== Language Benchmarks ==="
echo ""

for bench in $BENCHMARKS; do
    if [[ "$BENCH" != "all" && "$BENCH" != "$bench" ]]; then
        continue
    fi
    echo "--- $bench ---"
    for lang in $LANGUAGES; do
        printf "  %-6s " "$lang:"
        result=$(run "$bench" "$lang")
        if [[ -n "$result" ]]; then
            echo "$result"
        else
            echo "(not built)"
        fi
    done
    echo ""
done
