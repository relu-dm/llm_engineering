#include <chrono>
#include <cstdio>

#if defined(__aarch64__) || defined(__arm64__)
#include <arm_neon.h>

static inline void accumulate(double& result, float64x2_t reciprocal) {
    result -= vgetq_lane_f64(reciprocal, 0);
    result += vgetq_lane_f64(reciprocal, 1);
}
#endif

static double calculate() {
    constexpr int iterations = 200'000'000;
    double result = 1.0;

#if defined(__aarch64__) || defined(__arm64__)
    const float64x2_t one = vdupq_n_f64(1.0);
    const float64x2_t step = vdupq_n_f64(32.0);

    float64x2_t d0 = {3.0, 5.0};
    float64x2_t d1 = {7.0, 9.0};
    float64x2_t d2 = {11.0, 13.0};
    float64x2_t d3 = {15.0, 17.0};
    float64x2_t d4 = {19.0, 21.0};
    float64x2_t d5 = {23.0, 25.0};
    float64x2_t d6 = {27.0, 29.0};
    float64x2_t d7 = {31.0, 33.0};

    for (int i = 0; i < iterations; i += 8) {
        const float64x2_t r0 = vdivq_f64(one, d0);
        const float64x2_t r1 = vdivq_f64(one, d1);
        const float64x2_t r2 = vdivq_f64(one, d2);
        const float64x2_t r3 = vdivq_f64(one, d3);
        const float64x2_t r4 = vdivq_f64(one, d4);
        const float64x2_t r5 = vdivq_f64(one, d5);
        const float64x2_t r6 = vdivq_f64(one, d6);
        const float64x2_t r7 = vdivq_f64(one, d7);

        d0 = vaddq_f64(d0, step);
        d1 = vaddq_f64(d1, step);
        d2 = vaddq_f64(d2, step);
        d3 = vaddq_f64(d3, step);
        d4 = vaddq_f64(d4, step);
        d5 = vaddq_f64(d5, step);
        d6 = vaddq_f64(d6, step);
        d7 = vaddq_f64(d7, step);

        accumulate(result, r0);
        accumulate(result, r1);
        accumulate(result, r2);
        accumulate(result, r3);
        accumulate(result, r4);
        accumulate(result, r5);
        accumulate(result, r6);
        accumulate(result, r7);
    }
#else
    for (int i = 1; i <= iterations; ++i) {
        result -= 1.0 / (i * 4 - 1);
        result += 1.0 / (i * 4 + 1);
    }
#endif

    return result;
}

int main() {
    using Clock = std::chrono::system_clock;

    const auto start = Clock::now();
    const double result = calculate() * 4.0;
    const auto end = Clock::now();

    const double elapsed = std::chrono::duration<double>(end - start).count();

    std::printf("Result: %.12f\n", result);
    std::printf("Execution Time: %.6f seconds\n", elapsed);
    return 0;
}