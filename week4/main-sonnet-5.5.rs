use std::time::Instant;

fn max_subarray_sum(n: usize, seed: u64, min_val: i64, max_val: i64) -> i64 {
    let m: u64 = 1u64 << 32;
    let range = (max_val - min_val + 1) as u64;
    let mut v = seed;
    let mut best = i64::MIN;
    let mut cur: i64 = 0;
    for i in 0..n {
        v = (1664525u64 * v + 1013904223u64) % m;
        let x = (v % range) as i64 + min_val;
        if i == 0 || cur < 0 {
            cur = x;
        } else {
            cur += x;
        }
        if cur > best {
            best = cur;
        }
    }
    best
}

fn main() {
    let start = Instant::now();
    let n = 10000usize;
    let m: u64 = 1u64 << 32;
    let mut v: u64 = 42;
    let mut total: i64 = 0;
    for _ in 0..20 {
        v = (1664525u64 * v + 1013904223u64) % m;
        total += max_subarray_sum(n, v, -10, 10);
    }
    let el = start.elapsed().as_secs_f64();
    println!("Total Maximum Subarray Sum (20 runs): {}", total);
    println!("Execution Time: {:.6} seconds", el);
}