// k-diff-pairs-in-an-array | LC 532 | Medium | https://leetcode.com/problems/k-diff-pairs-in-an-array/
// Approaches: 1) hash map of counts, one pass over the distinct values, O(n)  <- primary
//             2) sort + two pointers with duplicate skipping, O(n log n), O(1) extra
//             3) the version that treats k == 0 like any other k, kept as the counterexample
//
// "Unique pairs" means unique by VALUE, not by index: [1,1,3] with k = 2 has one pair, not two. So the
// object to iterate is the set of distinct values, and every value contributes at most one pair.
//
// k == 0 is a different question from k > 0 and the split is the whole problem:
//   * k > 0: value v pairs with v + k, and those are two different values, so the answer is the number
//     of distinct v with v + k also present. Counting only v + k (never v - k) is what keeps each pair
//     from being counted from both ends.
//   * k == 0: v would have to pair with itself, which i != j allows only when v occurs at least twice.
//     So the answer is the number of values with multiplicity >= 2, and the "does v + k exist" test
//     degenerates into "does v exist", i.e. it would return the number of distinct values.
// Sample 3 in the statement is a k == 0 case ([1,3,1,5,4] -> 1, not 4), so the official examples do
// catch that bug; SolutionNoZeroCaseWRONG below pins it rather than inventing a new input. The other
// classic mistake, two pointers without skipping duplicates, is caught by sample 1 (it reports 3).
//
// The constraints give 0 <= k, so the negative-k case that older versions of this problem asked about
// (answer 0, since |diff| is never negative) cannot occur. Values reach 10^7 and k reaches 10^7, so
// v + k tops out at 2 * 10^7 and int is fine; the map has to be keyed by value, not by index.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: count map. Time O(n), Space O(n). PRIMARY.
class Solution {
public:
    int findPairs(vector<int>& nums, int k) {
        unordered_map<int, int> cnt;
        cnt.reserve(nums.size() * 2);
        for (int x : nums) ++cnt[x];
        int ans = 0;
        for (auto& [v, c] : cnt) {
            if (k == 0) ans += c > 1;          // v pairs with a second copy of itself
            else ans += cnt.count(v + k) > 0;  // look only upward, so each pair is seen once
        }
        return ans;
    }
};

// ===== Approach 2: sort, then two pointers. Time O(n log n), Space O(1) beyond the sort.
// i is the small end, j the large one. j only ever moves forward and i jumps over runs of equal
// values after a hit, which is what enforces uniqueness. The i == j guard keeps a value from pairing
// with itself when k == 0; the duplicate skip after a hit then makes each value count once.
class SolutionTwoPtr {
public:
    int findPairs(vector<int>& nums, int k) {
        sort(nums.begin(), nums.end());
        int n = nums.size(), i = 0, j = 1, ans = 0;
        while (i < n && j < n) {
            if (i == j || nums[j] - nums[i] < k) {
                ++j;
            } else if (nums[j] - nums[i] > k) {
                ++i;
            } else {
                ++ans;
                ++i;
                while (i < n && nums[i] == nums[i - 1]) ++i;
            }
        }
        return ans;
    }
};

// ===== Approach 3: the WRONG uniform treatment of k. Kept only as the counterexample.
// With k == 0 the test "is v + k present" is trivially true for every value present, so it returns the
// number of DISTINCT values instead of the number of values that repeat.
class SolutionNoZeroCaseWRONG {
public:
    int findPairs(vector<int>& nums, int k) {
        unordered_set<int> s(nums.begin(), nums.end());
        int ans = 0;
        for (int v : s) ans += s.count(v + k) > 0;
        return ans;
    }
};

#ifndef LEETCODE_SUBMIT
namespace {
void check(vector<int> nums, int k, int want) {
    vector<int> a = nums, b = nums;
    assert(Solution().findPairs(a, k) == want);
    assert(SolutionTwoPtr().findPairs(b, k) == want);
}

// O(n^2) reference straight from the definition: collect the value pairs, deduplicated.
int brute(const vector<int>& nums, int k) {
    set<pair<int, int>> pairs;
    for (size_t i = 0; i < nums.size(); ++i)
        for (size_t j = 0; j < nums.size(); ++j)
            if (i != j && abs((long long)nums[i] - nums[j]) == k)
                pairs.insert({min(nums[i], nums[j]), max(nums[i], nums[j])});
    return pairs.size();
}
}  // namespace

int main() {
    check({3, 1, 4, 1, 5}, 2, 2);  // sample 1: (1,3) and (3,5); the two 1s count once
    check({1, 2, 3, 4, 5}, 1, 4);  // sample 2
    check({1, 3, 1, 5, 4}, 0, 1);  // sample 3: only the 1 repeats

    // the k == 0 bug: right on samples 1 and 2, wrong on sample 3, which reports the 4 distinct values
    {
        vector<int> s1{3, 1, 4, 1, 5}, s2{1, 2, 3, 4, 5}, s3{1, 3, 1, 5, 4};
        assert(SolutionNoZeroCaseWRONG().findPairs(s1, 2) == 2);
        assert(SolutionNoZeroCaseWRONG().findPairs(s2, 1) == 4);
        assert(SolutionNoZeroCaseWRONG().findPairs(s3, 0) == 4);  // truth is 1
    }

    check({1}, 0, 0);              // a single element cannot pair with itself
    check({1}, 1, 0);
    check({1, 1}, 0, 1);
    check({1, 1, 1, 1}, 0, 1);     // one value, however many copies
    check({1, 1, 2, 2, 3, 3}, 0, 3);
    check({1, 2, 3, 4, 5}, 0, 0);  // nothing repeats
    check({1, 1, 1, 2, 2}, 1, 1);  // duplicates on both sides of the same pair
    check({-1, -2, -3}, 1, 2);     // negatives
    check({-1, 0, 1}, 2, 1);       // the pair straddles zero
    check({0, 0}, 0, 1);
    check({1, 3, 5, 7}, 6, 1);     // only the outermost pair matches

    // boundary values: the widest possible difference at the stated limits
    check({-10000000, 10000000}, 20000000, 1);
    check({-10000000, 10000000}, 19999999, 0);
    check({10000000, 10000000}, 0, 1);
    check({-10000000, -10000000, 0}, 10000000, 1);

    // randomised cross-check against the definition, with a small value range so duplicates are dense
    {
        mt19937 rng(532);
        for (int t = 0; t < 3000; ++t) {
            int n = 1 + (int)(rng() % 12);
            vector<int> a(n);
            for (int& x : a) x = (int)(rng() % 9) - 4;
            int k = (int)(rng() % 5);
            check(a, k, brute(a, k));
        }
    }

    // n at the stated limit
    {
        int n = 10000;
        vector<int> seq(n);
        iota(seq.begin(), seq.end(), 1);
        check(seq, 1, n - 1);            // every adjacent pair
        check(seq, 0, 0);                // all distinct
        check(seq, n, 0);                // k wider than the range
        vector<int> same(n, 7);
        check(same, 0, 1);               // 10^4 copies of one value, one pair
        check(same, 1, 0);
        // two clusters 10^7 apart, so v + k lands exactly on the other cluster
        vector<int> two(n);
        for (int i = 0; i < n; ++i) two[i] = (i % 2 ? 10000000 : 0) + i / 2;
        check(two, 10000000, n / 2);
    }

    puts("k-diff-pairs-in-an-array: ok");
}
#endif
