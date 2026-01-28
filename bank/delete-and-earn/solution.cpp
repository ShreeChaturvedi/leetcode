// delete-and-earn | LC 740 | Medium | https://leetcode.com/problems/delete-and-earn/
// Approaches: 1) bucket by value, house-robber over the value axis 1..maxV  <- primary
//             2) same DP over only the distinct values, gaps handled explicitly, O(n log n)
//             3) brute force over subsets of distinct values (ground truth for the tests)
// The whole problem is the reduction: taking one copy of v deletes every v-1 and v+1, so you may as
// well take EVERY copy of v. Collapse to points[v] = v * count(v) and the rule becomes "no two
// adjacent values", which is House Robber laid out on the value axis, not on the input order.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: counting array over 1..maxV, then the two-variable house robber.
// take = skip_prev + points[v], skip = max(take_prev, skip_prev). Values with count 0 cost
// nothing to "take", so the gaps need no special case.
// Time O(n + maxV), Space O(maxV). maxV <= 1e4 by the constraints. PRIMARY.
class Solution {
public:
    int deleteAndEarn(vector<int>& nums) {
        int maxV = *max_element(nums.begin(), nums.end());
        vector<int> pts(maxV + 1, 0);
        for (int v : nums) pts[v] += v;  // <= 2e4 * 1e4 = 2e8, fits in int
        int take = 0, skip = 0;
        for (int v = 1; v <= maxV; ++v) {
            int nt = skip + pts[v];
            int ns = max(take, skip);
            take = nt;
            skip = ns;
        }
        return max(take, skip);
    }
};

// ===== Approach 2: DP over distinct values only. Needed if the value range were unbounded (the
// bucket array would not fit); here it just trades O(maxV) space for a sort.
// Time O(n log n), Space O(distinct).
class SolutionSparse {
public:
    int deleteAndEarn(vector<int>& nums) {
        map<int, long long> pts;
        for (int v : nums) pts[v] += v;
        int prevVal = INT_MIN;
        long long take = 0, skip = 0;
        for (auto& [v, p] : pts) {
            long long nt, ns;
            if (prevVal != INT_MIN && v == prevVal + 1) {
                nt = skip + p;
                ns = max(take, skip);
            } else {  // gap: the previous value cannot conflict, so start from the best so far
                long long best = max(take, skip);
                nt = best + p;
                ns = best;
            }
            take = nt;
            skip = ns;
            prevVal = v;
        }
        return (int)max(take, skip);
    }
};

// ===== Approach 3: brute force. Enumerate every subset of the distinct values, reject subsets
// containing two consecutive integers, sum their points. Time O(2^d * d). Test oracle only.
class SolutionBrute {
public:
    int deleteAndEarn(vector<int>& nums) {
        map<int, long long> pts;
        for (int v : nums) pts[v] += v;
        vector<int> vals;
        vector<long long> p;
        for (auto& [v, s] : pts) { vals.push_back(v); p.push_back(s); }
        int d = (int)vals.size();
        long long best = 0;
        for (int mask = 0; mask < (1 << d); ++mask) {
            bool ok = true;
            long long sum = 0;
            for (int i = 0; i < d && ok; ++i) {
                if (!(mask >> i & 1)) continue;
                if (i + 1 < d && (mask >> (i + 1) & 1) && vals[i + 1] == vals[i] + 1) ok = false;
                sum += p[i];
            }
            if (ok) best = max(best, sum);
        }
        return (int)best;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    // sample 1
    {
        vector<int> a{3, 4, 2};
        assert(Solution().deleteAndEarn(a) == 6);
        assert(SolutionSparse().deleteAndEarn(a) == 6);
        assert(SolutionBrute().deleteAndEarn(a) == 6);
    }
    // sample 2: duplicates make the middle value worth more than both neighbours
    {
        vector<int> a{2, 2, 3, 3, 3, 4};
        assert(Solution().deleteAndEarn(a) == 9);
        assert(SolutionSparse().deleteAndEarn(a) == 9);
        assert(SolutionBrute().deleteAndEarn(a) == 9);
    }
    // single element
    {
        vector<int> a{1};
        assert(Solution().deleteAndEarn(a) == 1);
        assert(SolutionSparse().deleteAndEarn(a) == 1);
    }
    // all the same value: no conflict with itself, take them all
    {
        vector<int> a(10, 7);
        assert(Solution().deleteAndEarn(a) == 70);
        assert(SolutionSparse().deleteAndEarn(a) == 70);
    }
    // sparse values far apart: no adjacency at all, the answer is the whole sum
    {
        vector<int> a{1, 100, 10000};
        assert(Solution().deleteAndEarn(a) == 10101);
        assert(SolutionSparse().deleteAndEarn(a) == 10101);
    }
    // a greedy "always take the biggest bucket first" answer is wrong here: bucket points are
    // 1 -> 5, 2 -> 6, 3 -> 6. Greedy grabs 2 for 6 and blocks both neighbours; correct is 5 + 6 = 11.
    {
        vector<int> a{1, 1, 1, 1, 1, 2, 2, 2, 3, 3};
        assert(Solution().deleteAndEarn(a) == 11);
        assert(SolutionBrute().deleteAndEarn(a) == 11);
    }
    // randomized cross-check against the exhaustive oracle
    {
        mt19937 rng(11);
        for (int t = 0; t < 300; ++t) {
            int n = 1 + (int)(rng() % 12);
            vector<int> a(n);
            for (int& x : a) x = 1 + (int)(rng() % 10);
            int want = SolutionBrute().deleteAndEarn(a);
            assert(Solution().deleteAndEarn(a) == want);
            assert(SolutionSparse().deleteAndEarn(a) == want);
        }
    }
    // stress at the stated limits: n = 2e4, values up to 1e4. Total points stay inside int.
    {
        int n = 20000;
        vector<int> a(n);
        mt19937 rng(3);
        for (int& x : a) x = 1 + (int)(rng() % 10000);
        assert(Solution().deleteAndEarn(a) == SolutionSparse().deleteAndEarn(a));
    }
    // worst-case total: 2e4 copies of 1e4 = 2e8 points, still an int
    {
        vector<int> a(20000, 10000);
        assert(Solution().deleteAndEarn(a) == 200000000);
    }
    puts("delete-and-earn: ok");
}
#endif
