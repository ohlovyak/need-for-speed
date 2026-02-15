use std::env;
use std::time::Instant;

fn partition(a: &mut [i32], lo: usize, hi: usize) -> usize {
    let p = a[hi];
    let mut i = lo;
    for j in lo..hi {
        if a[j] <= p {
            a.swap(i, j);
            i += 1;
        }
    }
    a.swap(i, hi);
    i
}

fn quicksort(a: &mut [i32], lo: usize, hi: usize) {
    if lo < hi {
        let p = partition(a, lo, hi);
        if p > 0 {
            quicksort(a, lo, p - 1);
        }
        quicksort(a, p + 1, hi);
    }
}

fn main() {
    let n: usize = env::args().nth(1).and_then(|s| s.parse().ok()).unwrap_or(2_000_000);
    let mut state: u64 = 42;
    let mut a: Vec<i32> = (0..n)
        .map(|_| {
            state = state.wrapping_mul(1103515245).wrapping_add(12345) & 0x7fffffff;
            state as i32
        })
        .collect();
    let start = Instant::now();
    quicksort(&mut a, 0, n - 1);
    let ms = start.elapsed().as_secs_f64() * 1000.0;
    let sum: i64 = a.iter().map(|&x| x as i64).sum();
    println!("benchmark=quicksort language=rust time_ms={:.2} result={}", ms, sum);
}
