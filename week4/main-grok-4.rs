use std::time::Instant;

fn lcg(seed: u64, a: u64, c: u64, m: u64) -> impl Iterator<Item = u64> {
    let mut value = seed;
    std::iter::repeat_with(move || {
        value = (a.wrapping_mul(value).wrapping_add(c)) % m;
        value
    })
}

fn max_subarray_sum(n: usize, seed: u64, min_val: i64, max_val: i64) -> i64 {
    let range = (max_val - min_val + 1) as u64;
    let lcg_gen = lcg(seed, 1664525, 1013904223, 1u64 << 32);
    let random_numbers: Vec<i64> = lcg_gen
        .take(n)
        .map(|v| (v % range) as i64 + min_val)
        .collect();
    let mut max_sum = i64::MIN;
    for i in 0..n {
        let mut current_sum = 0i64;
        for j in i..n {
            current_sum += random_numbers[j];
            if current_sum > max_sum {
                max_sum = current_sum;
            }
        }
    }
    max_sum
}

fn total_max_subarray_sum(n: usize, initial_seed: u64, min_val: i64, max_val: i64) -> i64 {
    let mut total_sum = 0i64;
    let mut lcg_gen = lcg(initial_seed, 1664525, 1013904223, 1u64 << 32);
    for _ in 0..20 {
        let seed = lcg_gen.next().unwrap();
        total_sum += max_subarray_sum(n, seed, min_val, max_val);
    }
    total_sum
}

fn main() {
    let n = 10000usize;
    let initial_seed = 42u64;
    let min_val = -10i64;
    let max_val = 10i64;
    let start = Instant::now();
    let result = total_max_subarray_sum(n, initial_seed, min_val, max_val);
    let elapsed = start.elapsed();
    println!("Total Maximum Subarray Sum (20 runs): {}", result);
    println!("Execution Time: {:.6} seconds", elapsed.as_secs_f64());
}