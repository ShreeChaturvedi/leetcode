// continuous-subarrays | LC 2762 | Medium | https://leetcode.com/problems/continuous-subarrays/
// Approaches: 1) sliding window with a max-deque and a min-deque, O(n) total  <- primary
//             2) sliding window with a multiset, O(n log n), the same idea with less bookkeeping
//             3) O(n^2) reference that recomputes max and min per subarray
// "every pair inside the window differs by at most 2" is just max(window) - min(window) <= 2, and
// that predicate is monotone: shrinking a window can never break it. So the leftmost legal start
// for a given right end only ever moves forward, which is a plain two-pointer sweep. For each
// right end r with leftmost legal start l, the subarrays ENDING at r are [l..r], [l+1..r], ...,
// [r..r], so add r - l + 1 and never enumerate them.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: two monotonic deques. Time O(n) amortized, Space O(n). PRIMARY.
// maxDq is decreasing, minDq is increasing, both holding indices. Front of each is the extreme of
// the current window. When the window is illegal we advance l and pop any deque front that just
// fell out of the window.
// The return type is the point of the problem's own signature: n <= 10^5 gives at most
// n*(n+1)/2 = 5000050000 subarrays, which is over 4x INT_MAX. An `int` accumulator silently wraps
// and both official samples (answers 8 and 6) are far too small to notice.
class Solution {
public:
    long long continuousSubarrays(vector<int>& nums) {
        int n = nums.size();
        deque<int> maxDq, minDq;                 // indices; values decreasing / increasing
        long long ans = 0;
        int l = 0;
        for (int r = 0; r < n; ++r) {
            while (!maxDq.empty() && nums[maxDq.back()] <= nums[r]) maxDq.pop_back();
            maxDq.push_back(r);
            while (!minDq.empty() && nums[minDq.back()] >= nums[r]) minDq.pop_back();
            minDq.push_back(r);

            while (nums[maxDq.front()] - nums[minDq.front()] > 2) {
                ++l;                             // the window is illegal, so drop the left element
                if (maxDq.front() < l) maxDq.pop_front();
                if (minDq.front() < l) minDq.pop_front();
            }
            ans += r - l + 1;                    // every start in [l, r] gives a valid subarray
        }
        return ans;
    }
};

// ===== Approach 2: multiset window. Time O(n log n), Space O(n).
// *begin() and *rbegin() are the min and max, so the window logic is three lines and there is no
// deque invariant to get wrong. Slower by a log factor and it is the version to reach for under
// time pressure. Note erase(find(x)) and not erase(x): the latter removes every copy of the value,
// and duplicates are common here since the whole window spans a range of 3.
class SolutionMultiset {
public:
    long long continuousSubarrays(vector<int>& nums) {
        multiset<int> win;
        long long ans = 0;
        int l = 0;
        for (int r = 0; r < (int)nums.size(); ++r) {
            win.insert(nums[r]);
            while (*win.rbegin() - *win.begin() > 2) win.erase(win.find(nums[l++]));
            ans += r - l + 1;
        }
        return ans;
    }
};

// ===== Approach 3: O(n^2) reference. Space O(1).
// Extend each start rightward, tracking the running max and min, and stop as soon as the spread
// exceeds 2. Only used to cross-check the tests.
class SolutionBrute {
public:
    long long continuousSubarrays(vector<int>& nums) {
        long long ans = 0;
        int n = nums.size();
        for (int i = 0; i < n; ++i) {
            int hi = nums[i], lo = nums[i];
            for (int j = i; j < n; ++j) {
                hi = max(hi, nums[j]); lo = min(lo, nums[j]);
                if (hi - lo > 2) break;
                ++ans;
            }
        }
        return ans;
    }
};

// ===== WRONG on purpose: check only |nums[l] - nums[r]|, the two endpoints, instead of the
// window's max and min. It passes both official samples ([5,4,2,4] -> 8 and [1,2,3] -> 6) because
// in those the extremes always happen to sit at the ends of the window.
class SolutionEndpointsWRONG {
public:
    long long continuousSubarrays(vector<int>& nums) {
        long long ans = 0;
        int l = 0;
        for (int r = 0; r < (int)nums.size(); ++r) {
            while (abs(nums[l] - nums[r]) > 2) ++l;
            ans += r - l + 1;
        }
        return ans;
    }
};

#ifndef LEETCODE_SUBMIT
static long long all(vector<int> v) {
    long long a = Solution().continuousSubarrays(v);
    assert(SolutionMultiset().continuousSubarrays(v) == a);
    assert(SolutionBrute().continuousSubarrays(v) == a);
    return a;
}
int main() {
    assert(all({5, 4, 2, 4}) == 8);              // sample 1
    assert(all({1, 2, 3}) == 6);                 // sample 2: the whole array has spread exactly 2

    assert(all({7}) == 1);                       // n = 1
    assert(all({1, 1000000000}) == 2);           // nothing but the singletons survive
    assert(all({4, 4, 4, 4}) == 10);             // all equal: every subarray counts, 4*5/2

    // spread of exactly 2 is legal, 3 is not: [1,3] counts, [1,4] does not
    assert(all({1, 3}) == 3);
    assert(all({1, 4}) == 2);

    {   // SEPARATING CASE for the endpoints-only bug. In [3,1,5,3] the window [3,1,5] has equal
        // endpoints-to-3 distances of 2 and 0 but an interior spread of 4. Correct answer 6;
        // the endpoint check says 10.
        vector<int> v{3, 1, 5, 3};
        assert(all(v) == 6);
        assert(SolutionEndpointsWRONG().continuousSubarrays(v) == 10);
    }

    {   // randomized differential check against the O(n^2) reference, small value range so that
        // windows are long and the deque pops actually fire
        mt19937 rng(2762);
        for (int t = 0; t < 500; ++t) {
            int n = 1 + rng() % 40;
            vector<int> v(n);
            for (int &x : v) x = 1 + rng() % 6;
            all(v);
        }
        for (int t = 0; t < 200; ++t) {          // wide range: mostly short windows
            int n = 1 + rng() % 40;
            vector<int> v(n);
            for (int &x : v) x = 1 + rng() % 1000000000;
            all(v);
        }
    }
    {   // n at the stated limit, all equal: the answer is 100000 * 100001 / 2 = 5000050000, which
        // is 4.6x INT_MAX. This is the case an int accumulator fails and the samples cannot.
        const int n = 100000;
        vector<int> v(n, 1000000000);
        long long want = (long long)n * (n + 1) / 2;
        assert(want == 5000050000LL && want > INT_MAX);
        assert(Solution().continuousSubarrays(v) == want);
        assert(SolutionMultiset().continuousSubarrays(v) == want);
    }
    {   // n at the limit, strictly increasing: every window is capped at 3 elements, so the deques
        // churn on every step. Answer = 1 + 2 + 3*(n-2).
        const int n = 100000;
        vector<int> v(n);
        iota(v.begin(), v.end(), 1);
        assert(Solution().continuousSubarrays(v) == 1 + 2 + 3LL * (n - 2));
    }
    puts("continuous-subarrays: ok");
}
#endif
