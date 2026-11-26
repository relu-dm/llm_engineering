
#include <cstdio>
#include <chrono>

static double calculate(long long iterations, long long param1, long long param2) {
    double result = 1.0;
    for (long long i = 1; i <= iterations; ++i) {
        double j = (double)(i * param1 - param2);
        result -= (1.0 / j);
        j = (double)(i * param1 + param2);
        result += (1.0 / j);
    }
    return result;
}

int main() {
    auto start = std::chrono::steady_clock::now();
    double result = calculate(200000000LL, 4, 1) * 4;
    auto end = std::chrono::steady_clock::now();
    std::chrono::duration<double> d = end - start;
    std::printf("Result: %.12f\n", result);
    std::printf("Execution Time: %.6f seconds\n", d.count());
    return 0;
}
