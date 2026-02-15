package main

import (
	"fmt"
	"os"
	"strconv"
	"time"
)

func mandel(cr, ci float64, maxIter int) int {
	zr, zi := 0.0, 0.0
	for i := 0; i < maxIter; i++ {
		zr2, zi2 := zr*zr, zi*zi
		if zr2+zi2 > 4.0 {
			return i
		}
		zi = 2*zr*zi + ci
		zr = zr2 - zi2 + cr
	}
	return maxIter
}

func main() {
	size, maxIter := 2000, 50
	if len(os.Args) > 1 {
		if v, err := strconv.Atoi(os.Args[1]); err == nil {
			size = v
		}
	}
	if len(os.Args) > 2 {
		if v, err := strconv.Atoi(os.Args[2]); err == nil {
			maxIter = v
		}
	}
	xmin, xmax, ymin, ymax := -2.5, 1.0, -1.0, 1.0
	start := time.Now()
	count := 0
	for y := 0; y < size; y++ {
		cy := ymin + (ymax-ymin)*float64(y)/float64(size)
		for x := 0; x < size; x++ {
			cx := xmin + (xmax-xmin)*float64(x)/float64(size)
			count += mandel(cx, cy, maxIter)
		}
	}
	ms := time.Since(start).Seconds() * 1000
	fmt.Printf("benchmark=mandelbrot language=go time_ms=%.2f result=%d\n", ms, count)
}
