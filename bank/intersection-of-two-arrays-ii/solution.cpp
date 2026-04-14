// intersection-of-two-arrays-ii | LC 350 | Easy | https://leetcode.com/problems/intersection-of-two-arrays-ii/
// Approaches: 1) count map over the smaller array  <- primary  2) sort + two pointers
//             3) streaming consumer for the disk follow-up
// Constraints: 1 <= n, m <= 1000, 0 <= nums[i] <= 1000. Order of the output is free.
//
// The difference from intersection-of-two-arrays (LC 349, also in the bank) is one word:
// MULTIPLICITY. Here a value appears in the result min(count in nums1, count in nums2) times, so
// the answer is a multiset intersection, not a set intersection. LC 349's trick of erasing the
// key on first hit is exactly the bug here. Sample 1 already separates the two problems
// ([1,2,2,1] and [2,2] give [2,2], not [2]), so no extra case is needed for that; sample 2
// separates the opposite bug, a count map that never decrements ([4,9,5] and [9,4,9,8,4] would
// emit [9,4,9,4] instead of [4,9]). What the samples do NOT cover is count1 > count2 > 0, since
// in both of them the smaller side is 1 or the counts are equal; the tests add it.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: count map, decrement on match. Time O(n + m), Space O(min(n, m)). PRIMARY.
// Counting the SMALLER array is follow-up 2's answer: memory is min(n, m), and it is the same
// code, so there is no reason to write the other version.
class Solution {
public:
    vector<int> intersect(vector<int>& nums1, vector<int>& nums2) {
        if (nums1.size() > nums2.size()) return intersect(nums2, nums1);   // hash the smaller side
        unordered_map<int, int> need;
        for (int v : nums1) ++need[v];
        vector<int> res;
        for (int v : nums2) {
            auto it = need.find(v);
            if (it == need.end()) continue;
            res.push_back(v);
            if (--it->second == 0) need.erase(it);   // the count, not the key, is what runs out
        }
        return res;
    }
};

// ===== Approach 2: sort both, two pointers. Time O(n log n + m log m), Space O(1) beyond the sort.
// Follow-up 1 ("what if the arrays are already sorted?"): drop the two sorts and this is O(n + m)
// with no hashing and no extra memory at all, which beats approach 1 on constant factors and on
// worst-case behaviour. Multiplicity falls out for free: equal values advance BOTH pointers by
// one, so a value present a times and b times matches min(a, b) times.
class SolutionTwoPtr {
public:
    vector<int> intersect(vector<int>& nums1, vector<int>& nums2) {
        vector<int> a = nums1, b = nums2, res;
        sort(a.begin(), a.end());
        sort(b.begin(), b.end());
        size_t i = 0, j = 0;
        while (i < a.size() && j < b.size()) {
            if (a[i] < b[j]) ++i;
            else if (a[i] > b[j]) ++j;
            else { res.push_back(a[i]); ++i; ++j; }   // no dedupe here, unlike LC 349
        }
        return res;
    }
};

// ===== Approach 3: streaming consumer. Space O(distinct values in the in-memory array).
// Follow-up 3: nums2 lives on disk and does not fit in memory. Load the counts of the array that
// does fit, then read the other in chunks and decrement; a value is emitted the moment its count
// is still positive, so nothing about the stream needs to be revisited and one pass suffices.
// Memory never depends on the stream's length. If NEITHER array fits, the answer is instead an
// external merge sort of both plus approach 2's two-pointer walk, which streams both sides.
class SolutionStream {
    unordered_map<int, int> need;
    vector<int> res;
public:
    explicit SolutionStream(const vector<int>& inMemory) {
        for (int v : inMemory) ++need[v];
    }
    void feed(const vector<int>& chunk) {             // one disk block of the streamed array
        for (int v : chunk) {
            auto it = need.find(v);
            if (it == need.end()) continue;
            res.push_back(v);
            if (--it->second == 0) need.erase(it);
        }
    }
    const vector<int>& result() const { return res; }
};

#ifndef LEETCODE_SUBMIT
static vector<int> sorted(vector<int> v) { sort(v.begin(), v.end()); return v; }

static void check(vector<int> n1, vector<int> n2, vector<int> want /* sorted */) {
    {
        vector<int> a = n1, b = n2;
        assert(sorted(Solution().intersect(a, b)) == want);
    }
    {
        vector<int> a = n1, b = n2;
        assert(sorted(SolutionTwoPtr().intersect(a, b)) == want);
    }
    {   // the same answer must come out when the roles are swapped: the result is symmetric
        vector<int> a = n2, b = n1;
        assert(sorted(Solution().intersect(a, b)) == want);
    }
    {   // approach 3, fed in small chunks so the chunk boundary lands mid-run of a repeated value
        SolutionStream s(n1);
        for (size_t i = 0; i < n2.size(); i += 3)
            s.feed(vector<int>(n2.begin() + i, n2.begin() + min(n2.size(), i + 3)));
        assert(sorted(s.result()) == want);
    }
}

int main() {
    check({1, 2, 2, 1}, {2, 2}, {2, 2});                 // sample 1: both 2s survive (vs LC 349's [2])
    check({4, 9, 5}, {9, 4, 9, 8, 4}, {4, 9});           // sample 2: min(1,2) = 1 copy of each
    check({2, 2, 2}, {2, 2}, {2, 2});                    // count1 > count2: the samples never test this
    check({2, 2}, {2, 2, 2}, {2, 2});                    // and the mirror image
    check({1, 2, 3}, {4, 5, 6}, {});                     // disjoint: empty result, not a crash
    check({1}, {1}, {1});                                // single element each
    check({1}, {2}, {});                                 // single element, no match
    check({0, 0, 0}, {0, 0}, {0, 0});                    // value 0, the low bound, all-same input
    check({1000, 1000}, {1000, 1000, 1000}, {1000, 1000});   // value at the high bound
    check({1, 1, 1, 1}, {1}, {1});                       // heavy multiplicity against a single copy

    // n and m at the stated limit of 1000, values spanning the full 0..1000 range and each side
    // holding a different number of copies of the same value, so min() is doing real work on
    // nearly every value. `want` is built from full counts of both arrays, independently of how
    // either approach walks them.
    {
        vector<int> a(1000), b(1000);
        for (int i = 0; i < 1000; ++i) {
            a[i] = (i * 7) % 601;              // values 0..600, 1-2 copies each
            b[i] = (i * 3) % 701 + 300;        // values 300..1000, so 300..600 overlaps a
        }
        map<int, int> ca, cb;
        for (int v : a) ++ca[v];
        for (int v : b) ++cb[v];
        vector<int> want;
        for (auto& [v, c] : ca)
            for (int i = 0, lim = min(c, cb.count(v) ? cb[v] : 0); i < lim; ++i) want.push_back(v);
        check(a, b, sorted(want));
    }
    puts("intersection-of-two-arrays-ii: ok");
}
#endif
