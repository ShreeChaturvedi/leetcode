// find-the-maximum-number-of-elements-in-subset | LC 3020 | Medium | https://leetcode.com/problems/find-the-maximum-number-of-elements-in-subset/
// Approaches: 1) enumerate the peak exponent t for every base, O(n log log max)
//             2) count map, climb the square chain from every distinct base  <- primary
// The pattern [x, x^2, x^4, ..., x^k, ..., x^4, x^2, x] has ODD length 2t+1: every value below the
// peak is needed twice, the peak once. So from a base x, walk x -> x^2 -> x^4 -> ... while the
// count is >= 2, and stop at the first level that has only one copy (that becomes the peak) or is
// missing (back off one, dropping the now-unpaired level).
// Two things make this fast: repeated squaring means a chain from any x >= 2 passes 10^9 after at
// most ~5 steps, and x == 1 must be special-cased because 1^2 == 1 would loop forever.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: frequency map + chain climb. Time O(n log log(max)), Space O(n). PRIMARY.
// The answer is at least 1 (any single element is a valid length-1 pattern). For x == 1 the whole
// chain collapses to the value 1, so the best there is the largest odd number <= count(1).
class Solution {
public:
    int maximumLength(vector<int>& nums) {
        unordered_map<long long, int> cnt;
        cnt.reserve(nums.size() * 2);
        for (int v : nums) ++cnt[v];

        int best = 1;
        if (auto it = cnt.find(1); it != cnt.end())
            best = max(best, it->second % 2 ? it->second : it->second - 1);

        for (const auto& kv : cnt) {
            long long base = kv.first;
            if (base == 1) continue;
            long long cur = base;
            int len = 0;
            while (true) {                              // cur stays <= 10^9 whenever the body runs
                auto it = cnt.find(cur);
                if (it == cnt.end() || it->second < 2) break;
                len += 2;                               // this level contributes a mirrored pair
                cur *= cur;                             // <= 10^18, so the next find just misses
            }
            if (cnt.count(cur)) len += 1;               // a single copy at the top is the peak
            else len -= 1;                              // no peak available: drop one of the last pair
            best = max(best, len);
        }
        return best;
    }
};

// ===== Approach 1: enumerate the peak exponent. Time O(n log log(max)), Space O(n).
// Instead of climbing greedily, fix the base x and the number of mirrored levels t, then check the
// whole shape at once: x^(2^i) must appear twice for i < t and x^(2^t) at least once. Slower by a
// constant and it needs the same 1-is-special guard, but it makes the "why is greedy right" claim
// checkable: for a fixed base the chain is forced, so longer is strictly better.
class SolutionEnumerate {
public:
    int maximumLength(vector<int>& nums) {
        unordered_map<long long, int> cnt;
        for (int v : nums) ++cnt[v];
        int best = 1;
        for (const auto& kv : cnt) {
            long long base = kv.first;
            if (base == 1) {
                best = max(best, kv.second % 2 ? kv.second : kv.second - 1);
                continue;
            }
            for (int t = 0; t <= 5; ++t) {              // 2^(2^5) already exceeds 10^9 for base 2
                long long cur = base;
                bool ok = true;
                for (int i = 0; i < t && ok; ++i) {
                    auto it = cnt.find(cur);
                    if (it == cnt.end() || it->second < 2) ok = false;
                    else cur *= cur;
                }
                if (ok && cnt.count(cur)) best = max(best, 2 * t + 1);
            }
        }
        return best;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> nums, int want) {
    assert(Solution().maximumLength(nums) == want);
    assert(SolutionEnumerate().maximumLength(nums) == want);
}
int main() {
    check({5, 4, 1, 2, 2}, 3);                          // sample 1: [2,4,2]
    check({1, 3, 2, 4}, 1);                             // sample 2: nothing chains
    check({1, 1}, 1);                                   // two 1s, but the length must be odd
    check({1, 1, 1}, 3);                                // [1,1,1]
    check({1, 1, 1, 1}, 3);                             // the spare 1 is unusable
    check({2, 2}, 1);                                   // a pair with no square above it
    check({2, 2, 4}, 3);                                // [2,4,2]
    check({2, 2, 4, 4}, 3);                             // 16 missing, so 4 cannot be a mirrored level
    check({2, 2, 4, 4, 16}, 5);                         // [2,4,16,4,2]
    check({2, 2, 4, 4, 16, 16, 256}, 7);                // [2,4,16,256,16,4,2]
    check({3, 9, 3}, 3);                                // the statement's other example
    check({5, 5, 25, 5, 25}, 3);                        // a third 5 buys nothing without 625
    check({4, 4, 16, 16, 65536, 65536}, 3);             // 256 missing breaks the chain at 16
    check({1000000000, 1000000000}, 1);                 // value bound, its square is out of range
    check({31622, 31622, 999950884}, 3);                // 31622^2 == 999950884, just under 10^9
    check({2, 4, 16, 256, 65536}, 1);                   // one copy each, no level can be mirrored
    {                                                   // stress: 10^5 distinct odds, nothing chains
        vector<int> a(100000);
        for (int i = 0; i < 100000; ++i) a[i] = 2 * i + 3;
        assert(Solution().maximumLength(a) == 1);
        assert(SolutionEnumerate().maximumLength(a) == 1);
    }
    {                                                   // stress: 10^5 elements, answer deep in a chain
        vector<int> a(99997, 7);
        a.push_back(49);
        a.push_back(49);
        a.push_back(2401);
        assert(Solution().maximumLength(a) == 5);       // [7,49,2401,49,7]
        assert(SolutionEnumerate().maximumLength(a) == 5);
    }
    puts("find-the-maximum-number-of-elements-in-subset: ok");
}
#endif
