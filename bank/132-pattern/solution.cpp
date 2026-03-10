// 132-pattern | LC 456 | Medium | https://leetcode.com/problems/132-pattern/
// Approaches: 1) right-to-left monotonic stack + best "2" O(n) <- primary  2) prefix-min scan O(n^2)
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: scan right to left, decreasing stack, remember the best popped value. Time O(n),
// Space O(n). PRIMARY.
// Naming: the pattern is nums[i] < nums[k] < nums[j] with i < j < k. Call nums[j] the "3" (biggest,
// in the middle), nums[k] the "2", nums[i] the "1" (smallest, leftmost).
//
// Fix the "2" instead of the "3". Walking from the right, the stack holds candidate "3"s in
// decreasing order from the bottom. `third` is the largest value that has ever been popped.
//
// The invariant that makes this work, and the part that is easy to get wrong: a value is popped only
// because a strictly larger value appeared to its LEFT. So if x was popped, there is some j < (index
// of x) with nums[j] > x. Therefore `third` is never just "some number I saw"; it is a valid "2" that
// already has its "3" sitting to its left. All that is left to find is a "1" further left still, so
// the check `nums[i] < third` at the top of the loop is a complete answer, no index bookkeeping.
//
// Maximising `third` is what makes one scalar enough: a larger "2" is strictly easier to beat from
// below, and every popped value is a legal "2", so keeping the maximum loses nothing.
//
// Order inside the loop matters. Test nums[i] < third BEFORE pushing/popping at i, because the "1"
// must be strictly left of the "3", and the pops triggered by nums[i] set up "3" = nums[i] itself.
// Checking after the pops would let a single element play both "1" and "3".
//
// Strictness: `st.back() < nums[i]` pops on strictly-less, and `nums[i] < third` is strict. Equal
// values must not satisfy the pattern (nums[i] < nums[k] < nums[j] is strict on both sides), so
// [1,1,1] and [3,3,1] are false. Using <= in either place breaks exactly those.
//
// `third` starts at LLONG_MIN so the first comparison cannot fire; nums[i] >= -1e9 so INT_MIN would
// also do, but the long long removes the question.
// n up to 2*10^5, so O(n^2) is 4*10^10 and is not an option on the real judge.
class Solution {
public:
    bool find132pattern(vector<int>& nums) {
        vector<int> st;                                     // candidate "3"s, decreasing bottom-up
        long long third = LLONG_MIN;                        // best "2" that already has a "3" left of it
        for (int i = (int)nums.size() - 1; i >= 0; --i) {
            if (nums[i] < third) return true;               // nums[i] is the "1"
            while (!st.empty() && st.back() < nums[i]) {    // nums[i] is a "3" for everything smaller
                third = max<long long>(third, st.back());
                st.pop_back();
            }
            st.push_back(nums[i]);
        }
        return false;
    }
};

// ===== Approach 2: fix the "3" and carry the prefix minimum. Time O(n^2), Space O(1). Kept because
// it is the derivation: for each j the best possible "1" is the smallest value to its left, so only
// one candidate "1" per j needs checking, which already cuts O(n^3) to O(n^2). The stack version is
// what you get by then flipping the scan so the "2" can be fixed instead and the inner loop dies.
// Too slow for n = 2*10^5 on the judge; correct, and used here as the reference implementation.
class SolutionPrefixMin {
public:
    bool find132pattern(vector<int>& nums) {
        int n = nums.size();
        int lo = INT_MAX;                                   // min of nums[0..j-1], the best "1"
        for (int j = 0; j < n; ++j) {
            for (int k = j + 1; k < n; ++k)
                if (lo < nums[k] && nums[k] < nums[j]) return true;
            lo = min(lo, nums[j]);
        }
        return false;
    }
};

#ifndef LEETCODE_SUBMIT
// Reference: the definition itself, O(n^3). Only used on tiny random arrays.
static bool naive3(const vector<int>& a) {
    int n = a.size();
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j)
            for (int k = j + 1; k < n; ++k)
                if (a[i] < a[k] && a[k] < a[j]) return true;
    return false;
}
static void check(vector<int> a, bool want) {
    vector<int> b = a;
    assert(Solution().find132pattern(a) == want);
    assert(SolutionPrefixMin().find132pattern(b) == want);
    if (a.size() <= 60) assert(naive3(a) == want);
}
int main() {
    check({1, 2, 3, 4}, false);                 // sample 1: strictly increasing, no "2" below its "3"
    check({3, 1, 4, 2}, true);                  // sample 2: [1,4,2]
    check({-1, 3, 2, 0}, true);                 // sample 3
    check({1}, false);                          // n == 1, the stated minimum
    check({3, 1}, false);                       // n == 2: never enough
    check({1, 3, 2}, true);                     // the minimal true case
    check({3, 2, 1}, false);                    // strictly decreasing
    check({1, 1, 1, 1}, false);                 // all equal: strict inequalities forbid it
    check({3, 3, 1}, false);                    // nums[i] < nums[k] < nums[j] with <= would pass here
    check({1, 2, 2}, false);                    // nums[k] == nums[j], not strictly less
    check({1, 4, 4, 2}, true);                  // duplicated "3", still a real pattern
    check({-2, 1, 2, -2, 1, 2}, true);          // the "1" is far left of its pair
    check({3, 5, 0, 3, 4}, true);               // i=0 (3), j=1 (5), k=4 (4): 3 < 4 < 5
    check({1, 0, 1, -4, -3}, false);            // the only rise sits left of everything below it
    check({1, 3, 4, 2}, true);                  // the "2" is popped by a later, larger "3"
    check({2, 4, 3, 1}, true);                  // "1" appears AFTER the pattern; must not be used
    check({3, 4, 1, 2}, false);                 // the only small value sits between, order forbids it
    check({1000000000, -1000000000, 0}, false); // stated value extremes
    check({-1000000000, 1000000000, 0}, true);  // same extremes, arranged as a pattern
    check({INT_MIN, INT_MAX, 0}, true);         // beyond the stated range, guards the LLONG_MIN sentinel
    check({INT_MIN, INT_MIN, INT_MIN}, false);  // sentinel must not make INT_MIN look like a "1"

    for (int t = 0; t < 4000; ++t) {            // randomised cross-check against the O(n^3) definition
        mt19937 rng(4242 + t);
        int n = (int)(rng() % 9) + 1;
        int span = (t % 3 == 0) ? 3 : 12;       // narrow span forces ties, which is where < vs <= bites
        vector<int> a(n);
        for (int& x : a) x = (int)(rng() % span) - (int)(span / 2);
        vector<int> b = a, c = a;
        bool want = naive3(a);
        assert(Solution().find132pattern(b) == want);
        assert(SolutionPrefixMin().find132pattern(c) == want);
    }
    for (int t = 0; t < 200; ++t) {             // longer arrays, checked against the O(n^2) reference
        mt19937 rng(777 + t);
        int n = (int)(rng() % 300) + 1;
        vector<int> a(n);
        for (int& x : a) x = (int)(rng() % 50) - 25;
        vector<int> b = a;
        assert(Solution().find132pattern(a) == SolutionPrefixMin().find132pattern(b));
    }
    {                                           // stress at the stated limit, n = 2*10^5. The O(n^2)
        int n = 200000;                         // reference is deliberately NOT run on these.
        vector<int> inc(n);
        iota(inc.begin(), inc.end(), -100000);
        assert(!Solution().find132pattern(inc));            // strictly increasing: false
        vector<int> dec(inc.rbegin(), inc.rend());
        assert(!Solution().find132pattern(dec));            // strictly decreasing: false
        vector<int> flat(n, 7);
        assert(!Solution().find132pattern(flat));           // all equal: false, and O(n) not O(n^2)
        vector<int> late = inc;
        late[n - 1] = 0;                                    // ... , 99998, 99999 -> 0, with -100000
        assert(Solution().find132pattern(late));            // far left as the "1": true
        vector<int> sawtooth(n);                            // worst case for the stack: every element
        for (int i = 0; i < n; ++i) sawtooth[i] = (i % 2) ? 1000000000 : -1000000000;
        assert(!Solution().find132pattern(sawtooth));       // two values only, so no strict middle
    }
    puts("132-pattern: ok");
}
#endif
