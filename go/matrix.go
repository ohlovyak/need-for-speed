package main

import (
	"fmt"
	"os"
	"strconv"
	"time"
)

func matmul(n int, A, B []float64, C []float64) {
	for i := 0; i < n; i++ {
		for k := 0; k < n; k++ {
			a := A[i*n+k]
			for j := 0; j < n; j++ {
				C[i*n+j] += a * B[k*n+j]
			}
		}
	}
}

func main() {
	n := 400
	if len(os.Args) > 1 {
		if v, err := strconv.Atoi(os.Args[1]); err == nil {
			n = v
		}
	}
	A := make([]float64, n*n)
	B := make([]float64, n*n)
	C := make([]float64, n*n)
	for i := range A {
		A[i] = 0.1
		B[i] = 0.2
	}
	start := time.Now()
	matmul(n, A, B, C)
	ms := time.Since(start).Seconds() * 1000
	var sum float64
	for _, x := range C {
		sum += x
	}
	fmt.Printf("benchmark=matrix language=go time_ms=%.2f result=%.0f\n", ms, sum)
}
