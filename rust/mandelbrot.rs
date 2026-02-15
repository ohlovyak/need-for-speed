use std::env;
use std::time::Instant;

fn mandel(cr: f64, ci: f64, max_iter: usize) -> usize {
    let (mut zr, mut zi) = (0.0f64, 0.0f64);
    for i in 0..max_iter {
        let zr2 = zr * zr;
        let zi2 = zi * zi;
        if zr2 + zi2 > 4.0 {
            return i;
        }
        zi = 2.0 * zr * zi + ci;
        zr = zr2 - zi2 + cr;
    }
    max_iter
}

fn main() {
    let size: usize = env::args().nth(1).and_then(|s| s.parse().ok()).unwrap_or(2000);
    let max_iter: usize = env::args().nth(2).and_then(|s| s.parse().ok()).unwrap_or(50);
    let (xmin, xmax, ymin, ymax) = (-2.5, 1.0, -1.0, 1.0);
    let start = Instant::now();
    let mut count = 0usize;
    for y in 0..size {
        let cy = ymin + (ymax - ymin) * (y as f64) / (size as f64);
        for x in 0..size {
            let cx = xmin + (xmax - xmin) * (x as f64) / (size as f64);
            count += mandel(cx, cy, max_iter);
        }
    }
    let ms = start.elapsed().as_secs_f64() * 1000.0;
    println!("benchmark=mandelbrot language=rust time_ms={:.2} result={}", ms, count);
}
