// duplicate-zeros | LC 1089 | Easy | https://leetcode.com/problems/duplicate-zeros/
// Approaches: 1) count zeros, fill backwards past the end  <- primary  2) forward two-pointer with
// an explicit boundary case, kept because it is the version everyone writes and gets wrong
// Constraints: 1 <= arr.length <= 1e4, 0 <= arr[i] <= 9. In place, returns nothing.
//
// Writing forwards destroys the elements you still have to read. Writing backwards works because
// the source index never overtakes the destination: with z zeros the "virtual" array has n + z
// slots, so put a write head at n + z - 1, a read head at n - 1, and copy right to left, dropping
// any write that lands past n - 1. The read head is always <= the write head, so nothing is
// clobbered before it is read.
//
// The whole difficulty is the zero that straddles the boundary: its first copy lands at n - 1 and
// its second falls off the end. The samples do NOT exercise it, [8,4,5,0,0,0,0,7] does. In the
// backwards fill it needs no special case at all, which is the argument for that approach.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: count zeros, fill backwards. Time O(n), Space O(1). PRIMARY.
class Solution {
public:
    void duplicateZeros(vector<int>& arr) {
        int n = arr.size(), zeros = 0;
        for (int x : arr)
            if (x == 0) ++zeros;
        for (int i = n - 1, j = n + zeros - 1; i >= 0; --i, --j) {
            if (j < n) arr[j] = arr[i];
            if (arr[i] == 0) {                               // second copy of the same zero
                --j;
                if (j < n) arr[j] = 0;
            }
        }
    }
};

// ===== Approach 2: forward scan to find the cut, then shift. Time O(n), Space O(1).
// Walk forward counting how many zeros still fit; the loop bound last - dups shrinks as the tail
// gets pushed off. The `left == last - dups` branch is the straddling zero: only its first copy
// fits, so write a single 0 at the end and shorten the array by one before the back-fill.
class SolutionTwoPtr {
public:
    void duplicateZeros(vector<int>& arr) {
        int n = arr.size(), dups = 0, last = n - 1;
        for (int left = 0; left <= last - dups; ++left) {
            if (arr[left] == 0) {
                if (left == last - dups) {                   // the straddling zero
                    arr[last] = 0;
                    --last;
                    break;
                }
                ++dups;
            }
        }
        for (int i = last - dups; i >= 0; --i) {
            if (arr[i] == 0) {
                arr[i + dups] = 0;
                --dups;
                arr[i + dups] = 0;
            } else {
                arr[i + dups] = arr[i];
            }
        }
    }
};

// ===== WRONG: approach 2 with the straddling-zero branch removed. Kept as a trap.
// Passes both official samples. On [8,4,5,0,0,0,0,7] it counts a fourth duplicate that does not
// fit and shifts the whole prefix right by one, giving [8,8,4,5,0,0,0,0] instead of
// [8,4,5,0,0,0,0,0]. That input is the separator.
class SolutionWrongNoEdge {
public:
    void duplicateZeros(vector<int>& arr) {
        int n = arr.size(), dups = 0, last = n - 1;
        for (int left = 0; left <= last - dups; ++left)
            if (arr[left] == 0) ++dups;
        for (int i = last - dups; i >= 0; --i) {
            if (arr[i] == 0) {
                arr[i + dups] = 0;
                --dups;
                arr[i + dups] = 0;
            } else {
                arr[i + dups] = arr[i];
            }
        }
    }
};

#ifndef LEETCODE_SUBMIT
// Reference: build n + z slots the obvious way and truncate. O(n) extra space, used only in tests.
static vector<int> reference(vector<int> a) {
    size_t n = a.size();
    vector<int> out;
    for (int x : a) {
        out.push_back(x);
        if (x == 0) out.push_back(0);
    }
    out.resize(n);
    return out;
}

int main() {
    auto check = [](vector<int> in, vector<int> want) {
        vector<int> a = in, b = in;
        Solution().duplicateZeros(a);
        SolutionTwoPtr().duplicateZeros(b);
        assert(a == want);
        assert(b == want);
    };

    check({1, 0, 2, 3, 0, 4, 5, 0}, {1, 0, 0, 2, 3, 0, 0, 4});   // sample 1
    check({1, 2, 3}, {1, 2, 3});                                  // sample 2, no zeros at all
    check({0}, {0});                                              // n == 1, the whole array is a zero
    check({5}, {5});                                              // n == 1, no zero
    check({1, 0}, {1, 0});                                        // zero in the last slot, duplicate falls off
    check({0, 0, 0, 0}, {0, 0, 0, 0});                            // all zeros, nothing survives past index 0
    check({8, 4, 5, 0, 0, 0, 0, 7}, {8, 4, 5, 0, 0, 0, 0, 0});    // the straddling-zero boundary
    check({0, 1, 7, 6, 0, 2, 0, 7}, {0, 0, 1, 7, 6, 0, 0, 2});    // leading zero
    check({1, 2, 3, 0}, {1, 2, 3, 0});                            // trailing zero, nothing to shift

    // The trap agrees on the samples and disagrees on the boundary input.
    {   vector<int> a{1, 0, 2, 3, 0, 4, 5, 0};
        SolutionWrongNoEdge().duplicateZeros(a);
        assert((a == vector<int>{1, 0, 0, 2, 3, 0, 0, 4})); }
    {   vector<int> a{1, 2, 3};
        SolutionWrongNoEdge().duplicateZeros(a);
        assert((a == vector<int>{1, 2, 3})); }
    {   vector<int> a{8, 4, 5, 0, 0, 0, 0, 7};
        SolutionWrongNoEdge().duplicateZeros(a);
        assert((a == vector<int>{8, 8, 4, 5, 0, 0, 0, 0}));       // wrong, and the samples never showed it
        assert((a != vector<int>{8, 4, 5, 0, 0, 0, 0, 0})); }

    // Random cross-check against the reference, zero-heavy so the boundary hits often.
    mt19937 rng(3);
    for (int t = 0; t < 4000; ++t) {
        int n = 1 + (int)(rng() % 12);
        vector<int> in(n);
        for (int& x : in) x = (int)(rng() % 3) ? (int)(1 + rng() % 9) : 0;
        vector<int> want = reference(in), a = in, b = in;
        Solution().duplicateZeros(a);
        SolutionTwoPtr().duplicateZeros(b);
        assert(a == want);
        assert(b == want);
    }

    // n at the stated limit.
    {   vector<int> in(10000);
        for (size_t i = 0; i < in.size(); ++i) in[i] = (i % 3 == 0) ? 0 : (int)(i % 9 + 1);
        vector<int> want = reference(in), a = in;
        Solution().duplicateZeros(a);
        assert(a == want); }

    puts("duplicate-zeros: ok");
}
#endif
