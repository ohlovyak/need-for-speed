package main

import (
	"fmt"
	"os"
	"strconv"
	"time"
)

func fib(n int) int64 {
	if n <= 1 {
		return int64(n)
	}
	a, b := int64(0), int64(1)
	for i := 2; i <= n; i++ {
		a, b = b, a+b
	}
	return b
}

func main() {
	n, runs := 40, 10
	if len(os.Args) > 1 {
		if v, err := strconv.Atoi(os.Args[1]); err == nil {
			n = v
		}
	}
	if len(os.Args) > 2 {
		if v, err := strconv.Atoi(os.Args[2]); err == nil {
			runs = v
		}
	}
	start := time.Now()
	var result int64
	for i := 0; i < runs; i++ {
		result = fib(n)
	}
	ms := time.Since(start).Seconds() * 1000
	fmt.Printf("benchmark=fibonacci language=go time_ms=%.2f result=%d\n", ms, result)
}
