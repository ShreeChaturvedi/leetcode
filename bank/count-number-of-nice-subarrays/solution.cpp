// count-number-of-nice-subarrays | LC 1248 | Medium |
// https://leetcode.com/problems/count-number-of-nice-subarrays/
// Approaches: 1) prefix count of odds, tallied in an array, O(n)  <- primary
//             2) atMost(k) - atMost(k-1) with a sliding window, O(n)
//             3) the one-window-per-right two pointer, kept as the counterexample
//
// Replace every element by its parity and the question is "how many subarrays sum to exactly k", i.e.
// subarray-sum-equals-k with values in {0,1}. Let p[i] be the number of odds in nums[0..i-1]. A
// subarray (l, r] is nice iff p[r+1] - p[l] == k, so walking r and asking how many earlier prefixes had
// value p - k counts every nice subarray exactly once. Because the values are parities, p only ever
// increases by 0 or 1 and lives in [0, n], so the "hash map" is a plain array of size n + 1 and the
// whole thing is one pass with no hashing.
//
// The trap is the greedy two pointer that counts ONE subarray per right end. Every nice subarray
// ending at r that starts before the current left is missed, so runs of evens on the left of the k-th
// odd are never multiplied out. Sample 3 in the statement is built exactly to expose this: the answer
// is 16 = 4 left starts * 4 right ends around two odds, and the single-window version reports 4.
// SolutionOneWindowWRONG below asserts that, plus the fact that it agrees on samples 1 and 2.
//
// n <= 5*10^4 so the count can reach ~6*10^8 (one odd in the middle of an all-even array, k = 1);
// that still fits in int, but the accumulator is long long so the reasoning does not have to be redone
// if the bound moves. k <= n is guaranteed, and k >= 1, so "zero odds" is never asked for.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: prefix parity counts. Time O(n), Space O(n). PRIMARY.
// cnt[t] is how many prefixes so far contain t odds; cnt[0] = 1 seeds the empty prefix, which is what
// makes subarrays starting at index 0 countable.
class Solution {
public:
    int numberOfSubarrays(vector<int>& nums, int k) {
        int n = nums.size();
        vector<int> cnt(n + 1, 0);
        cnt[0] = 1;
        long long ans = 0;
        int odds = 0;
        for (int x : nums) {
            odds += x & 1;
            if (odds >= k) ans += cnt[odds - k];
            ++cnt[odds];
        }
        return (int)ans;
    }
};

// ===== Approach 2: exactly k = atMost(k) - atMost(k-1). Time O(n), Space O(1).
// atMost is the window that IS monotone: growing the right end only adds odds, so the smallest legal
// left never moves backwards, and the number of subarrays ending at r is r - left + 1. Subtracting the
// k-1 version turns "at most" into "exactly" without ever having to enumerate a window twice.
class SolutionWindow {
public:
    int numberOfSubarrays(vector<int>& nums, int k) {
        return (int)(atMost(nums, k) - atMost(nums, k - 1));
    }

private:
    long long atMost(const vector<int>& nums, int k) {
        if (k < 0) return 0;
        long long ans = 0;
        int odds = 0, left = 0;
        for (int r = 0; r < (int)nums.size(); ++r) {
            odds += nums[r] & 1;
            while (odds > k) odds -= nums[left++] & 1;
            ans += r - left + 1;
        }
        return ans;
    }
};

// ===== Approach 3: the WRONG single window. Kept only as the counterexample.
// It shrinks until the window holds at most k odds and then counts one subarray, so it sees only the
// shortest nice subarray ending at each index and loses every longer one with extra leading evens.
class SolutionOneWindowWRONG {
public:
    int numberOfSubarrays(vector<int>& nums, int k) {
        int odds = 0, left = 0, ans = 0;
        for (int r = 0; r < (int)nums.size(); ++r) {
            odds += nums[r] & 1;
            while (odds > k) odds -= nums[left++] & 1;
            if (odds == k) ++ans;
        }
        return ans;
    }
};

#ifndef LEETCODE_SUBMIT
namespace {
void check(vector<int> nums, int k, int want) {
    assert(Solution().numberOfSubarrays(nums, k) == want);
    assert(SolutionWindow().numberOfSubarrays(nums, k) == want);
}

// O(n^2) reference.
int brute(const vector<int>& nums, int k) {
    int n = nums.size(), ans = 0;
    for (int l = 0; l < n; ++l) {
        int odds = 0;
        for (int r = l; r < n; ++r) {
            odds += nums[r] & 1;
            if (odds == k) ++ans;
        }
    }
    return ans;
}
}  // namespace

int main() {
    check({1, 1, 2, 1, 1}, 3, 2);                          // sample 1
    check({2, 4, 6}, 1, 0);                                // sample 2: no odds at all
    check({2, 2, 2, 1, 2, 2, 1, 2, 2, 2}, 2, 16);          // sample 3: 4 left starts * 4 right ends

    // the single-window version agrees on samples 1 and 2 and is caught by sample 3, so no extra
    // separating input has to be invented here.
    {
        vector<int> s1{1, 1, 2, 1, 1}, s2{2, 4, 6}, s3{2, 2, 2, 1, 2, 2, 1, 2, 2, 2};
        assert(SolutionOneWindowWRONG().numberOfSubarrays(s1, 3) == 2);
        assert(SolutionOneWindowWRONG().numberOfSubarrays(s2, 1) == 0);
        assert(SolutionOneWindowWRONG().numberOfSubarrays(s3, 2) == 4);  // truth is 16
    }

    check({1}, 1, 1);        // single element, nice
    check({2}, 1, 0);        // single element, no odds
    check({1, 1, 1}, 1, 3);  // all odd, k = 1
    check({1, 1, 1}, 3, 1);  // all odd, k = n
    check({2, 2, 2}, 1, 0);
    check({2, 1, 2}, 1, 4);  // (1), (2 1), (1 2), (2 1 2)
    check({1, 2, 2, 2, 1}, 2, 1);
    check({2, 2, 1, 2, 2}, 1, 9);  // 3 left starts * 3 right ends

    // randomised cross-check against the quadratic reference
    {
        mt19937 rng(1248);
        for (int t = 0; t < 3000; ++t) {
            int n = 1 + (int)(rng() % 14);
            vector<int> a(n);
            for (int& x : a) x = 1 + (int)(rng() % 6);
            int k = 1 + (int)(rng() % n);
            check(a, k, brute(a, k));
        }
    }

    // n at the stated limit. All odd with k = 1 gives exactly n subarrays; one odd in the middle of an
    // all-even array maximises the count and is the case that would overflow a 32-bit intermediate if
    // the counting were done pairwise.
    {
        int n = 50000;
        vector<int> allOdd(n, 1);
        check(allOdd, 1, n);
        check(allOdd, n, 1);

        vector<int> evens(n, 2);
        evens[n / 2] = 1;
        long long left = n / 2 + 1, right = n - n / 2;
        check(evens, 1, (int)(left * right));
    }

    puts("count-number-of-nice-subarrays: ok");
}
#endif
