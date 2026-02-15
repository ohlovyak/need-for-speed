use std::env;
use std::time::Instant;

fn fib(n: u64) -> u64 {
    if n <= 1 {
        return n;
    }
    let (mut a, mut b) = (0u64, 1u64);
    for _ in 2..=n {
        let t = a + b;
        a = b;
        b = t;
    }
    b
}

fn main() {
    let n: u64 = env::args().nth(1).and_then(|s| s.parse().ok()).unwrap_or(40);
    let runs: usize = env::args().nth(2).and_then(|s| s.parse().ok()).unwrap_or(10);
    let start = Instant::now();
    let mut result = 0u64;
    for _ in 0..runs {
        result = fib(n);
    }
    let ms = start.elapsed().as_secs_f64() * 1000.0;
    println!("benchmark=fibonacci language=rust time_ms={:.2} result={}", ms, result);
}
