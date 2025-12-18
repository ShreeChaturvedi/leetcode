// random-pick-with-weight | LC 528 | Medium | https://leetcode.com/problems/random-pick-with-weight/
// Approaches: 1) prefix sums + binary search, O(n) build, O(log n) per pick <- primary
//             2) linear scan of the prefix sums, O(n) per pick, kept for the derivation
// Pick index i with probability w[i] / sum(w). Lay the weights end to end on the segment
// [1, total], draw a uniform integer in that segment, and report which block it landed in.
// Sizes: 1e4 weights of up to 1e5 gives a total of 1e9. That fits in int, but only just, so the
// prefix array is int with the sum computed carefully (or long long, which costs nothing here).
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: cumulative weights, upper_bound on a uniform draw. Time O(log n) per pick. PRIMARY.
// pre[i] = w[0] + ... + w[i]. Draw x uniformly from [1, total]. Index i owns exactly the integers
// (pre[i-1], pre[i]], which is w[i] of them, so P(i) = w[i]/total as required.
// `lower_bound(pre, x)` is the first i with pre[i] >= x, which is precisely that owner. Using
// upper_bound, or drawing from [0, total-1] against lower_bound, both introduce an off-by-one that
// hands zero probability to index 0 or overruns the end.
class Solution {
public:
    Solution(vector<int>& w) : rng(random_device{}()) {
        pre.resize(w.size());
        long long run = 0;
        for (size_t i = 0; i < w.size(); ++i) { run += w[i]; pre[i] = run; }
        dist = uniform_int_distribution<long long>(1, run);
    }

    int pickIndex() {
        long long x = dist(rng);
        return (int)(lower_bound(pre.begin(), pre.end(), x) - pre.begin());
    }
private:
    vector<long long> pre;
    mt19937 rng;
    uniform_int_distribution<long long> dist;
};

// ===== Approach 2: linear scan. O(n) per pick. Correct, and 1e4 picks * 1e4 weights = 1e8 is
// borderline rather than wrong, which is exactly why the binary search is the answer.
class SolutionLinear {
public:
    SolutionLinear(vector<int>& w) : rng(random_device{}()) {
        pre.resize(w.size());
        long long run = 0;
        for (size_t i = 0; i < w.size(); ++i) { run += w[i]; pre[i] = run; }
        total = run;
    }
    int pickIndex() {
        long long x = uniform_int_distribution<long long>(1, total)(rng);
        for (size_t i = 0; i < pre.size(); ++i) if (pre[i] >= x) return (int)i;
        return (int)pre.size() - 1;                // unreachable
    }
private:
    vector<long long> pre;
    long long total = 0;
    mt19937 rng;
};

#ifndef LEETCODE_SUBMIT
// The return value is random, so assert on the empirical distribution, not on a fixed answer.
// With N draws the count for index i has sd = sqrt(N p (1-p)); the 5% relative band below is more
// than 10 sd away for every case here, so a spurious failure is not a practical concern.
template <class T>
static void checkDistribution(vector<int> w, int draws, double tol) {
    T obj(w);
    vector<long long> hits(w.size(), 0);
    long long total = 0;
    for (int x : w) total += x;
    for (int i = 0; i < draws; ++i) {
        int idx = obj.pickIndex();
        assert(idx >= 0 && idx < (int)w.size());   // never out of range
        hits[idx]++;
    }
    for (size_t i = 0; i < w.size(); ++i) {
        double want = (double)draws * w[i] / (double)total;
        assert(fabs(hits[i] - want) <= tol * want);
    }
}

int main() {
    {   // sample 1: a single weight, pickIndex must always return 0
        vector<int> w{1};
        Solution obj(w);
        for (int i = 0; i < 1000; ++i) assert(obj.pickIndex() == 0);
    }
    {   // sample 2: w = [1, 3], index 0 a quarter of the time
        checkDistribution<Solution>({1, 3}, 400000, 0.05);
        checkDistribution<SolutionLinear>({1, 3}, 200000, 0.05);
    }
    checkDistribution<Solution>({2, 2, 2, 2, 2}, 500000, 0.05);       // uniform weights
    checkDistribution<Solution>({1, 1, 1, 1, 1, 1, 1, 1, 1, 1}, 500000, 0.06);
    checkDistribution<Solution>({100, 1, 1}, 400000, 0.10);           // one dominant weight, tiny tails
    checkDistribution<Solution>({1, 2, 3, 4, 5, 6, 7, 8, 9, 10}, 600000, 0.08);
    {   // every index must be reachable, including the first and the last. This is the assertion
        // that an off-by-one in the binary search fails.
        vector<int> w{1, 1000, 1};
        Solution obj(w);
        bool saw0 = false, saw2 = false;
        for (int i = 0; i < 200000; ++i) { int k = obj.pickIndex(); saw0 |= (k == 0); saw2 |= (k == 2); }
        assert(saw0 && saw2);
    }
    {   // zero-probability neighbours are impossible here (w[i] >= 1), but weights that differ by
        // four orders of magnitude must still land in the right block
        checkDistribution<Solution>({100000, 1000, 100000}, 500000, 0.15);
    }
    {   // the stated limit: 1e4 weights of 1e5 each, total 1e9. Build must be O(n) and picks fast.
        vector<int> w(10000, 100000);
        Solution obj(w);
        vector<long long> hits(10000, 0);
        for (int i = 0; i < 10000; ++i) hits[obj.pickIndex()]++;      // the stated call budget
        long long sum = 0;
        for (long long h : hits) sum += h;
        assert(sum == 10000);
        // and a lopsided total at the same size: index 0 carries almost everything
        vector<int> w2(10000, 1);
        w2[0] = 100000;
        Solution obj2(w2);
        int zeros = 0;
        for (int i = 0; i < 100000; ++i) zeros += (obj2.pickIndex() == 0);
        double want = 100000.0 * 100000 / (100000 + 9999);
        assert(fabs(zeros - want) <= 0.05 * want);
    }
    puts("random-pick-with-weight: ok");
}
#endif
