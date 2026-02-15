package main

import (
	"fmt"
	"os"
	"strconv"
	"time"
)

func sieve(n int) int {
	if n < 2 {
		return 0
	}
	isPrime := make([]bool, n+1)
	for i := 2; i <= n; i++ {
		isPrime[i] = true
	}
	count := 0
	for i := 2; i <= n; i++ {
		if isPrime[i] {
			count++
			for j := i * 2; j <= n; j += i {
				isPrime[j] = false
			}
		}
	}
	return count
}

func main() {
	n := 10_000_000
	if len(os.Args) > 1 {
		if v, err := strconv.Atoi(os.Args[1]); err == nil {
			n = v
		}
	}
	start := time.Now()
	result := sieve(n)
	ms := time.Since(start).Seconds() * 1000
	fmt.Printf("benchmark=sieve language=go time_ms=%.2f result=%d\n", ms, result)
}
