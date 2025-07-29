// PITFALL PROOF: the closed form C(m + n - 2, m - 1) is exact, but computing it as a ratio of
// separate factorials overflows long before the division. For an 18 x 18 grid the answer
// 2333606220 fits, yet the numerator 34! does not fit in unsigned long long, so the naive
// version divides garbage. Building the binomial incrementally stays bounded and stays exact.
#include <cassert>

// unsigned overflow is defined (it wraps), so 34! here is a well-defined but wrong value.
unsigned long long factorial(int x) {
    unsigned long long f = 1;
    for (int i = 2; i <= x; ++i) {
        f *= static_cast<unsigned long long>(i);
    }
    return f;
}

// BUG: three independent factorials, the numerator overflows first.
unsigned long long paths_naive(int m, int n) {
    return factorial(m + n - 2) / (factorial(m - 1) * factorial(n - 1));
}

// careful factoring: multiply one numerator term, divide one denominator term, in lockstep.
// After step k the running value equals C(rows + k, k), always an integer, always bounded.
unsigned long long paths_incremental(int m, int n) {
    unsigned long long result = 1;
    int rows = m - 1;
    for (int k = 1; k <= n - 1; ++k) {
        result = result * static_cast<unsigned long long>(rows + k);
        result = result / static_cast<unsigned long long>(k);
    }
    return result;
}

int main() {
    assert(paths_incremental(18, 18) == 2333606220ULL);   // exact, fits
    assert(paths_incremental(3, 7) == 28ULL);
    assert(paths_incremental(3, 4) == 10ULL);
    assert(paths_naive(18, 18) != 2333606220ULL);         // numerator overflow -> garbage

    return 0;
}
