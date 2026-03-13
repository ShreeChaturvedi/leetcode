// find-k-closest-elements | LC 658 | Medium | https://leetcode.com/problems/find-k-closest-elements/
// Approaches: 1) binary search on the window start, O(log(n-k) + k)  <- primary
//             2) two pointers shrinking the whole array down to k, O(n)
//             3) the tie-break-wrong two pointer, kept as the counterexample
//
// The answer is always k CONSECUTIVE elements of arr. arr is sorted, so any set of k elements that is
// not a contiguous block contains a hole, and the element in the hole is at least as close to x as
// one of the endpoints while being different from it; swapping it in never loses. So the problem is
// "pick the best window start", not "pick k elements".
//
// The tie-break is the whole difficulty. "closer" is defined as |a-x| < |b-x|, or |a-x| == |b-x|
// and a < b, i.e. on a tie the SMALLER value wins. For a window that means: when the candidate
// entering on the right, arr[mid+k], is exactly as far from x as the candidate leaving on the left,
// arr[mid], keep the left one. Comparing x - arr[mid] > arr[mid+k] - x (strict >, unsigned by the
// subtraction, not abs) and only then moving right is exactly that rule. Flipping it to >= drops the
// smaller element and returns [2,3,4,5] instead of [1,2,3,4] on sample 1.
//
// Sample 1 does catch the wrong tie-break, so unlike some problems here the statement's own examples
// are enough to expose it; SolutionTieBreakWRONG below asserts that it fails exactly there.
//
// Signed vs abs in the comparison: x - arr[mid] > arr[mid+k] - x behaves the same as comparing the
// two absolute distances, because when x sits outside [arr[mid], arr[mid+k]] the nearer end is also
// the one with the smaller absolute distance. Keeping the subtraction signed is just shorter.
// Ranges are +-10^4, so no overflow anywhere.
//
// Bounds: the window start lives in [0, n-k], so hi starts at n-k and the loop's mid is always
// < n-k, keeping mid+k <= n-1 in range. Starting hi at n-k+1 reads off the end.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: binary search on the window start. Time O(log(n-k) + k), Space O(1). PRIMARY.
class Solution {
public:
    vector<int> findClosestElements(vector<int>& arr, int k, int x) {
        int lo = 0, hi = (int)arr.size() - k;
        while (lo < hi) {
            int mid = lo + (hi - lo) / 2;
            // arr[mid] leaves and arr[mid+k] enters if we shift right. Shift only when the entering
            // element is strictly closer; a tie keeps the smaller (left) element.
            if (x - arr[mid] > arr[mid + k] - x)
                lo = mid + 1;
            else
                hi = mid;
        }
        return vector<int>(arr.begin() + lo, arr.begin() + lo + k);
    }
};

// ===== Approach 2: two pointers, drop the worse end until k remain. Time O(n), Space O(1).
// Same rule stated per element instead of per window: on a tie drop the right end, because the left
// element is the smaller value.
class SolutionTwoPtr {
public:
    vector<int> findClosestElements(vector<int>& arr, int k, int x) {
        int lo = 0, hi = (int)arr.size() - 1;
        while (hi - lo + 1 > k) {
            if (x - arr[lo] > arr[hi] - x)
                ++lo;
            else
                --hi;
        }
        return vector<int>(arr.begin() + lo, arr.begin() + hi + 1);
    }
};

// ===== Approach 3: the WRONG tie-break. Kept only as the counterexample, never as an answer.
// Reads naturally ("drop whichever end is farther, and if they are equal drop the left") and is
// wrong: on a tie the smaller value is required to stay.
class SolutionTieBreakWRONG {
public:
    vector<int> findClosestElements(vector<int>& arr, int k, int x) {
        int lo = 0, hi = (int)arr.size() - 1;
        while (hi - lo + 1 > k) {
            if (abs(arr[lo] - x) < abs(arr[hi] - x))
                --hi;
            else
                ++lo;  // ties come here and throw away the smaller element
        }
        return vector<int>(arr.begin() + lo, arr.begin() + hi + 1);
    }
};

#ifndef LEETCODE_SUBMIT
namespace {
// The definition read literally: order by (distance, value), take k, put them back in order.
vector<int> brute(vector<int> arr, int k, int x) {
    stable_sort(arr.begin(), arr.end(), [&](int a, int b) {
        long da = abs((long)a - x), db = abs((long)b - x);
        return da != db ? da < db : a < b;
    });
    arr.resize(k);
    sort(arr.begin(), arr.end());
    return arr;
}

void check(vector<int> arr, int k, int x, vector<int> want) {
    auto a = arr, b = arr;
    assert(Solution().findClosestElements(a, k, x) == want);
    assert(SolutionTwoPtr().findClosestElements(b, k, x) == want);
    assert(brute(arr, k, x) == want);
}
}  // namespace

int main() {
    check({1, 2, 3, 4, 5}, 4, 3, {1, 2, 3, 4});     // sample 1: 1 and 5 tie, the smaller stays
    check({1, 1, 2, 3, 4, 5}, 4, -1, {1, 1, 2, 3});  // sample 2: x left of everything, duplicates

    // the wrong tie-break agrees nowhere it matters: sample 1 already exposes it
    {
        vector<int> a{1, 2, 3, 4, 5};
        assert((SolutionTieBreakWRONG().findClosestElements(a, 4, 3) == vector<int>{2, 3, 4, 5}));
        vector<int> b{1, 1, 2, 3, 4, 5};
        assert((SolutionTieBreakWRONG().findClosestElements(b, 4, -1) == vector<int>{1, 1, 2, 3}));
    }

    check({1, 2, 3, 4, 5}, 2, 3, {2, 3});  // x is present and both neighbours tie: take the left one
    check({1, 3}, 1, 2, {1});              // k = 1, exactly between two values
    check({1, 2, 3, 4, 5}, 5, 3, {1, 2, 3, 4, 5});  // k == n, the whole array
    check({7}, 1, -10000, {7});                     // single element
    check({1, 2, 3}, 2, 10000, {2, 3});             // x past the right end
    check({1, 2, 3}, 2, -10000, {1, 2});            // x past the left end
    check({-10000, -5000, 0, 5000, 10000}, 3, 0, {-5000, 0, 5000});  // negatives, extremes
    check({1, 1, 1, 10, 10, 10}, 1, 9, {10});                        // duplicates, x near the right
    check({1, 1, 1, 10, 10, 10}, 4, 1, {1, 1, 1, 10});               // duplicates spanning the split
    check({2, 2, 2, 2, 2}, 3, 100, {2, 2, 2});                       // all equal

    // randomised cross-check against the literal definition, duplicates included
    {
        mt19937 rng(658);
        for (int t = 0; t < 3000; ++t) {
            int n = 1 + (int)(rng() % 12);
            vector<int> arr(n);
            for (int& v : arr) v = (int)(rng() % 15) - 7;
            sort(arr.begin(), arr.end());
            int k = 1 + (int)(rng() % n);
            int x = (int)(rng() % 21) - 10;
            auto a = arr, b = arr;
            auto want = brute(arr, k, x);
            assert(Solution().findClosestElements(a, k, x) == want);
            assert(SolutionTwoPtr().findClosestElements(b, k, x) == want);
        }
    }

    // n at the stated limit. k == 1 is where the two-pointer version does its full O(n) shrink and
    // the binary search does ~14 probes.
    {
        vector<int> big(10000);
        iota(big.begin(), big.end(), -5000);
        auto a = big, b = big;
        assert((Solution().findClosestElements(a, 1, 4321) == vector<int>{4321}));
        assert((SolutionTwoPtr().findClosestElements(b, 1, 4321) == vector<int>{4321}));
        auto c = big;
        auto whole = Solution().findClosestElements(c, 10000, 10000);
        assert(whole == big);
        auto d = big;
        auto left = Solution().findClosestElements(d, 3, -10000);
        assert((left == vector<int>{-5000, -4999, -4998}));
    }

    puts("find-k-closest-elements: ok");
}
#endif
