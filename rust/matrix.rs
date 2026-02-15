use std::env;
use std::time::Instant;

fn matmul(n: usize, a: &[f64], b: &[f64], c: &mut [f64]) {
    for i in 0..n {
        for k in 0..n {
            let a_ik = a[i * n + k];
            for j in 0..n {
                c[i * n + j] += a_ik * b[k * n + j];
            }
        }
    }
}

fn main() {
    let n: usize = env::args().nth(1).and_then(|s| s.parse().ok()).unwrap_or(400);
    let a: Vec<f64> = vec![0.1; n * n];
    let b: Vec<f64> = vec![0.2; n * n];
    let mut c: Vec<f64> = vec![0.0; n * n];
    let start = Instant::now();
    matmul(n, &a, &b, &mut c);
    let ms = start.elapsed().as_secs_f64() * 1000.0;
    let sum: f64 = c.iter().sum();
    println!("benchmark=matrix language=rust time_ms={:.2} result={:.0}", ms, sum);
}
