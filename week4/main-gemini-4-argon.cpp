
#include <iostream>
#include <iomanip>
#include <chrono>
#include <thread>
#include <vector>
#include <arm_neon.h>

// Parallelized & SIMD-vectorized calculation for Apple Silicon (ARM64)
double calculate(long long iterations, double param1, double param2) {
    unsigned int num_threads = std::thread::hardware_concurrency();
    if (num_threads == 0) num_threads = 10;

    std::vector<std::thread> threads;
    std::vector<double> partial_sums(num_threads, 0.0);

    auto worker = [&](unsigned int tid, long long start, long long end) {
        // Unroll 8 iterations per loop using 4x float64x2_t accumulators
        // to hide instruction latency and maximize throughput.
        float64x2_t sum0 = vdupq_n_f64(0.0);
        float64x2_t sum1 = vdupq_n_f64(0.0);
        float64x2_t sum2 = vdupq_n_f64(0.0);
        float64x2_t sum3 = vdupq_n_f64(0.0);

        float64x2_t vp1 = vdupq_n_f64(param1);
        float64x2_t vp2 = vdupq_n_f64(param2);
        float64x2_t vones = vdupq_n_f64(1.0);
        float64x2_t vstep2 = vdupq_n_f64(2.0);
        float64x2_t vstep8 = vdupq_n_f64(8.0);

        double start_d = static_cast<double>(start);
        float64x2_t vi0 = {start_d, start_d + 1.0};
        float64x2_t vi1 = vaddq_f64(vi0, vstep2);
        float64x2_t vi2 = vaddq_f64(vi1, vstep2);
        float64x2_t vi3 = vaddq_f64(vi2, vstep2);

        long long i = start;
        for (; i + 7 <= end; i += 8) {
            float64x2_t base0 = vmulq_f64(vi0, vp1);
            float64x2_t base1 = vmulq_f64(vi1, vp1);
            float64x2_t base2 = vmulq_f64(vi2, vp1);
            float64x2_t base3 = vmulq_f64(vi3, vp1);

            float64x2_t j1_0 = vsubq_f64(base0, vp2);
            float64x2_t j2_0 = vaddq_f64(base0, vp2);
            float64x2_t j1_1 = vsubq_f64(base1, vp2);
            float64x2_t j2_1 = vaddq_f64(base1, vp2);
            float64x2_t j1_2 = vsubq_f64(base2, vp2);
            float64x2_t j2_2 = vaddq_f64(base2, vp2);
            float64x2_t j1_3 = vsubq_f64(base3, vp2);
            float64x2_t j2_3 = vaddq_f64(base3, vp2);

            // (-1 / j1) + (1 / j2)
            float64x2_t term0 = vsubq_f64(vdivq_f64(vones, j2_0), vdivq_f64(vones, j1_0));
            float64x2_t term1 = vsubq_f64(vdivq_f64(vones, j2_1), vdivq_f64(vones, j1_1));
            float64x2_t term2 = vsubq_f64(vdivq_f64(vones, j2_2), vdivq_f64(vones, j1_2));
            float64x2_t term3 = vsubq_f64(vdivq_f64(vones, j2_3), vdivq_f64(vones, j1_3));

            sum0 = vaddq_f64(sum0, term0);
            sum1 = vaddq_f64(sum1, term1);
            sum2 = vaddq_f64(sum2, term2);
            sum3 = vaddq_f64(sum3, term3);

            vi0 = vaddq_f64(vi0, vstep8);
            vi1 = vaddq_f64(vi1, vstep8);
            vi2 = vaddq_f64(vi2, vstep8);
            vi3 = vaddq_f64(vi3, vstep8);
        }

        sum0 = vaddq_f64(sum0, sum1);
        sum2 = vaddq_f64(sum2, sum3);
        sum0 = vaddq_f64(sum0, sum2);

        double local_sum = vgetq_lane_f64(sum0, 0) + vgetq_lane_f64(sum0, 1);

        // Handle remaining iterations
        for (; i <= end; ++i) {
            double id = static_cast<double>(i);
            double j1 = id * param1 - param2;
            local_sum -= (1.0 / j1);
            double j2 = id * param1 + param2;
            local_sum += (1.0 / j2);
        }

        partial_sums[tid] = local_sum;
    };

    long long chunk = iterations / num_threads;
    long long rem = iterations % num_threads;
    long long current_start = 1;

    for (unsigned int t = 0; t < num_threads; ++t) {
        long long current_end = current_start + chunk - 1 + (t < rem ? 1 : 0);
        threads.emplace_back(worker, t, current_start, current_end);
        current_start = current_end + 1;
    }

    for (auto& th : threads) {
        th.join();
    }

    double result = 1.0;
    for (double s : partial_sums) {
        result += s;
    }

    return result;
}

int main() {
    auto start_time = std::chrono::high_resolution_clock::now();
    
    double result = calculate(200'000'000, 4.0, 1.0) * 4.0;
    
    auto end_time = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double> elapsed = end_time - start_time;

    std::cout << std::fixed << std::setprecision(12) << "Result: " << result << "\n";
    std::cout << std::fixed << std::setprecision(6) << "Execution Time: " << elapsed.count() << " seconds\n";

    return 0;
}
