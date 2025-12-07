// minimum-moves-to-make-array-complementary | LC 1674 | Medium | https://leetcode.com/problems/minimum-moves-to-make-array-complementary/
// Approaches: 1) try every target sum, cost each pair O(n * limit)  2) difference array sweep O(n + limit)  <- primary
// C++ only: the sweep is arithmetic on a flat array, identical everywhere.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: difference array over the target sums. Time O(n + limit), Space O(limit). PRIMARY.
//
// The reframing that makes this easy: the pairs (nums[i], nums[n-1-i]) are independent once you fix
// the common sum T. So the answer is min over T of sum over pairs of cost(pair, T), and T ranges
// over [2, 2*limit]. Approach 1 evaluates that directly and is O(n * limit) = 1e10 here.
//
// For one pair with lo = min(a,b), hi = max(a,b), only three costs exist, and each is an INTERVAL
// in T (this is the actual insight, not the diff array, which is just the tool):
//   0 moves: T == a + b exactly. One point.
//   1 move : change the smaller or the larger element, keeping the other. Keeping lo reaches sums
//            [lo+1, lo+limit]; keeping hi reaches [hi+1, hi+limit]. The union is [lo+1, hi+limit],
//            contiguous because lo <= hi means the two windows overlap.
//   2 moves: anything else. Always possible, since T is in [2, 2*limit].
// So: start every T at cost 2 per pair, subtract 1 across [lo+1, hi+limit], subtract 1 more at the
// single point a+b. That is two range updates, and a difference array does each in O(1).
//
// Off-by-one traps: the 1-move band starts at lo+1, not lo (T == lo+lo is only free if lo == hi),
// and ends at hi+limit inclusive, so the closing bump goes at hi+limit+1.
class Solution {
public:
    int minMoves(vector<int>& nums, int limit) {
        int n = (int)nums.size();
        vector<int> diff(2 * limit + 2, 0);            // valid targets are 2 .. 2*limit
        for (int i = 0; i < n / 2; ++i) {
            int a = nums[i], b = nums[n - 1 - i];
            int lo = min(a, b), hi = max(a, b);
            --diff[lo + 1];                            // 1-move band opens
            ++diff[hi + limit + 1];                    // 1-move band closes (inclusive end)
            --diff[a + b];                             // the free point, one better still
            ++diff[a + b + 1];
        }
        int best = INT_MAX, running = n;               // n = 2 moves * (n/2) pairs, the baseline
        for (int t = 2; t <= 2 * limit; ++t) {
            running += diff[t];
            best = min(best, running);
        }
        return best;
    }
};

// ===== Approach 1: brute force over every target. Time O(n * limit), Space O(1).
// Too slow for the stated limits (n, limit <= 1e5) but it is the definition of the answer, and it
// is what the sweep is checked against below on random inputs.
class SolutionBrute {
public:
    int minMoves(vector<int>& nums, int limit) {
        int n = (int)nums.size(), best = INT_MAX;
        for (int t = 2; t <= 2 * limit; ++t) {
            int cost = 0;
            for (int i = 0; i < n / 2; ++i) {
                int a = nums[i], b = nums[n - 1 - i];
                int lo = min(a, b), hi = max(a, b);
                if (a + b == t) continue;                          // free
                else if (t >= lo + 1 && t <= hi + limit) cost += 1; // one element changes
                else cost += 2;                                    // both change
            }
            best = min(best, cost);
        }
        return best;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> nums, int limit, int want) {
    assert(Solution().minMoves(nums, limit) == want);
    assert(SolutionBrute().minMoves(nums, limit) == want);
}
int main() {
    check({1, 2, 4, 3}, 4, 1);                         // sample 1: target 5, only [1] must change
    check({1, 2, 2, 1}, 2, 2);                         // sample 2
    check({1, 2, 1, 2}, 2, 0);                         // sample 3: already complementary
    check({1, 1}, 1, 0);                               // n = 2 and limit = 1, everything pinned
    check({1, 1, 1, 1}, 1, 0);                         // only one legal value, sum is forced to 2
    check({1, 5}, 5, 0);                               // single pair is always already complementary
    check({1, 1, 5, 5}, 5, 0);                         // pairs are (1,5) and (1,5): both already 6
    check({1, 1, 1, 5}, 5, 1);                         // pair sums 6 and 2, one move reconciles them
    check({1, 100000, 1, 100000}, 100000, 0);          // value bounds, already complementary
    {
        // Cross-check the sweep against the brute force on random inputs. The samples alone do not
        // pin the interval endpoints down; a few thousand random pairs do.
        mt19937 rng(20260726);
        for (int trial = 0; trial < 3000; ++trial) {
            int limit = 1 + (int)(rng() % 12);
            int pairs = 1 + (int)(rng() % 6);
            vector<int> nums(2 * pairs);
            for (int& x : nums) x = 1 + (int)(rng() % (unsigned)limit);
            assert(Solution().minMoves(nums, limit) == SolutionBrute().minMoves(nums, limit));
        }
    }
    {
        // n and limit both at the stated limit of 1e5. Pairs are (1, k) for k = 2 .. 50001, so any
        // target in [3, 50003] zeroes exactly one pair and costs 1 on the other 49999.
        const int n = 100000, limit = 100000;
        vector<int> nums(n);
        for (int i = 0; i < n / 2; ++i) {
            nums[i] = 1;
            nums[n - 1 - i] = i + 2;
        }
        assert(Solution().minMoves(nums, limit) == n / 2 - 1);
    }
    {                                                  // 1e5 identical elements: already complementary
        vector<int> nums(100000, 7);
        assert(Solution().minMoves(nums, 100000) == 0);
    }
    puts("minimum-moves-to-make-array-complementary: ok");
}
#endif
