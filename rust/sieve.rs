use std::env;
use std::time::Instant;

fn sieve(n: usize) -> usize {
    if n < 2 {
        return 0;
    }
    let mut is_prime = vec![true; n + 1];
    is_prime[0] = false;
    is_prime[1] = false;
    let mut count = 0usize;
    for i in 2..=n {
        if is_prime[i] {
            count += 1;
            let mut j = i * 2;
            while j <= n {
                is_prime[j] = false;
                j += i;
            }
        }
    }
    count
}

fn main() {
    let n: usize = env::args()
        .nth(1)
        .and_then(|s| s.parse().ok())
        .unwrap_or(10_000_000);
    let start = Instant::now();
    let result = sieve(n);
    let ms = start.elapsed().as_secs_f64() * 1000.0;
    println!("benchmark=sieve language=rust time_ms={:.2} result={}", ms, result);
}
