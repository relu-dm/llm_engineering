use std::io::{self, Write};
use std::time::Instant;

#[derive(Clone, Copy)]
struct Summary {
    sum: i64,
    prefix: i64,
    suffix: i64,
    best: i64,
}

impl Summary {
    const EMPTY: Self = Self {
        sum: 0,
        prefix: i64::MIN / 4,
        suffix: i64::MIN / 4,
        best: i64::MIN / 4,
    };

    #[inline(always)]
    fn push(&mut self, value: i64) {
        self.sum += value;
        self.prefix = self.prefix.max(self.sum);
        self.suffix = self.suffix.max(0) + value;
        self.best = self.best.max(self.suffix);
    }

    #[inline(always)]
    fn concat(self, other: Self) -> Self {
        Self {
            sum: self.sum + other.sum,
            prefix: self.prefix.max(self.sum + other.prefix),
            suffix: other.suffix.max(other.sum + self.suffix),
            best: self.best.max(other.best).max(self.suffix + other.prefix),
        }
    }
}

#[inline(always)]
fn next(state: &mut u32) -> u32 {
    *state = state.wrapping_mul(1_664_525).wrapping_add(1_013_904_223);
    *state
}

fn main() {
    let start = Instant::now();

    const N: usize = 10_000;
    const RUNS: usize = 20;

    let mut state = 42u32;
    next(&mut state);

    // Consecutive seeds produce overlapping windows of one LCG sequence.
    let mut first = [0i64; RUNS - 1];
    for value in &mut first {
        *value = (next(&mut state) % 21) as i64 - 10;
    }

    let mut left = [Summary::EMPTY; RUNS];
    for i in (0..RUNS - 1).rev() {
        let value = first[i];
        let single = Summary {
            sum: value,
            prefix: value,
            suffix: value,
            best: value,
        };
        left[i] = single.concat(left[i + 1]);
    }

    let mut common = Summary::EMPTY;
    for _ in RUNS - 1..N {
        common.push((next(&mut state) % 21) as i64 - 10);
    }

    let mut right = Summary::EMPTY;
    let mut result = 0i64;

    for (i, &prefix) in left.iter().enumerate() {
        if i != 0 {
            right.push((next(&mut state) % 21) as i64 - 10);
        }
        result += prefix.concat(common).concat(right).best;
    }

    let elapsed = start.elapsed().as_secs_f64();

    let stdout = io::stdout();
    let mut out = io::BufWriter::new(stdout.lock());
    writeln!(out, "Total Maximum Subarray Sum (20 runs): {}", result).unwrap();
    writeln!(out, "Execution Time: {:.6} seconds", elapsed).unwrap();
}