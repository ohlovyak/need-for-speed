package main

import (
	"fmt"
	"math/rand"
	"os"
	"strconv"
	"time"
)

func partition(a []int, lo, hi int) int {
	p := a[hi]
	i := lo
	for j := lo; j < hi; j++ {
		if a[j] <= p {
			a[i], a[j] = a[j], a[i]
			i++
		}
	}
	a[i], a[hi] = a[hi], a[i]
	return i
}

func quicksort(a []int, lo, hi int) {
	if lo < hi {
		p := partition(a, lo, hi)
		quicksort(a, lo, p-1)
		quicksort(a, p+1, hi)
	}
}

func main() {
	n := 2_000_000
	if len(os.Args) > 1 {
		if v, err := strconv.Atoi(os.Args[1]); err == nil {
			n = v
		}
	}
	rng := rand.New(rand.NewSource(42))
	a := make([]int, n)
	for i := range a {
		a[i] = rng.Int()
	}
	start := time.Now()
	quicksort(a, 0, n-1)
	ms := time.Since(start).Seconds() * 1000
	var sum int64
	for _, x := range a {
		sum += int64(x)
	}
	fmt.Printf("benchmark=quicksort language=go time_ms=%.2f result=%d\n", ms, sum)
}
