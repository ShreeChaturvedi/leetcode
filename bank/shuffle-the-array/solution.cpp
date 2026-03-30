// shuffle-the-array | LC 1470 | Easy | https://leetcode.com/problems/shuffle-the-array/
// Approaches: 1) build the output with two read cursors, O(n) time O(n) output  <- primary
//             2) in-place with bit packing, O(n) time O(1) extra space (uses 1 <= nums[i] <= 1000)
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: two cursors into one output array. Time O(n), Space O(n) for the answer. PRIMARY.
// Output position 2i takes nums[i] and position 2i+1 takes nums[n+i]. That is the whole problem;
// the only thing to get wrong is the indexing, and the easiest way to get it wrong is to reserve
// nothing and push_back in the wrong interleave. Writing both slots in one loop body makes the
// pairing impossible to misread.
class Solution {
public:
    vector<int> shuffle(vector<int>& nums, int n) {
        vector<int> out(2 * n);
        for (int i = 0; i < n; i++) {
            out[2 * i]     = nums[i];
            out[2 * i + 1] = nums[n + i];
        }
        return out;
    }
};

// ===== Approach 2: in place, O(1) extra space, via bit packing.
// This is the follow-up nobody asks out loud but every "can you do it without the extra array"
// wants. Naively swapping in place destroys values you still need: moving nums[n] into slot 1
// overwrites x2, which has not been read yet.
//
// The fix uses the constraint 1 <= nums[i] <= 1000, so every value fits in 10 bits (1000 < 1024).
// Pack the final value into the high 10 bits of each slot while the original stays readable in the
// low 10 bits, then shift everything down in a second pass. 20 bits total, comfortably inside a
// signed 32-bit int, which is precisely why the value bound is in the statement.
//
// Not the answer to submit. It is here because the trick (steal unused bits of the array you are
// already allowed to touch) is the reusable idea, and because it makes the value constraint mean
// something instead of being decoration.
class SolutionInPlace {
public:
    vector<int> shuffle(vector<int> nums, int n) {
        const int MASK = 1023;            // low 10 bits keep the original value, untouched
        // i -> 2i and n+i -> 2i+1 is a bijection on [0, 2n), so every slot's high half is written
        // exactly once, and every read of the low half still sees the input.
        for (int i = 0; i < n; i++) {
            nums[2 * i]     |= (nums[i]     & MASK) << 10;
            nums[2 * i + 1] |= (nums[n + i] & MASK) << 10;
        }
        for (int& v : nums) v >>= 10;     // drop the originals, promote the answer
        return nums;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    {   // sample 1
        vector<int> a{2,5,1,3,4,7};
        assert((Solution().shuffle(a, 3) == vector<int>{2,3,5,4,1,7}));
        assert((SolutionInPlace().shuffle(a, 3) == vector<int>{2,3,5,4,1,7}));
    }
    {   // sample 2: palindromic input, so an off-by-one in the interleave still produces something
        // plausible-looking. Good regression case.
        vector<int> a{1,2,3,4,4,3,2,1};
        assert((Solution().shuffle(a, 4) == vector<int>{1,4,2,3,3,2,4,1}));
        assert((SolutionInPlace().shuffle(a, 4) == vector<int>{1,4,2,3,3,2,4,1}));
    }
    {   // sample 3
        vector<int> a{1,1,2,2};
        assert((Solution().shuffle(a, 2) == vector<int>{1,2,1,2}));
        assert((SolutionInPlace().shuffle(a, 2) == vector<int>{1,2,1,2}));
    }
    {   // n = 1, the smallest legal input: [x1,y1] -> [x1,y1], unchanged
        vector<int> a{9,4};
        assert((Solution().shuffle(a, 1) == vector<int>{9,4}));
        assert((SolutionInPlace().shuffle(a, 1) == vector<int>{9,4}));
    }
    {   // all identical: any wrong permutation is invisible here, which is exactly why it is worth
        // asserting the length and content stay right
        vector<int> a(20, 7);
        assert((Solution().shuffle(a, 10) == vector<int>(20, 7)));
        assert((SolutionInPlace().shuffle(a, 10) == vector<int>(20, 7)));
    }
    {   // value bounds 1 and 1000. 1000 needs 10 bits, so this is the case that would break the
        // packing if MASK were 511 or the shift were 9.
        vector<int> a{1,1000,1000,1};
        assert((Solution().shuffle(a, 2) == vector<int>{1,1000,1000,1}));
        assert((SolutionInPlace().shuffle(a, 2) == vector<int>{1,1000,1000,1}));
    }
    {   // n at the stated maximum of 500, values spanning the whole legal range, checked against the
        // definition rather than a hand-written answer
        int n = 500;
        vector<int> a(2 * n);
        for (int i = 0; i < 2 * n; i++) a[i] = 1 + (i * 7) % 1000;
        vector<int> r = Solution().shuffle(a, n);
        assert((int)r.size() == 2 * n);
        for (int i = 0; i < n; i++) { assert(r[2 * i] == a[i]); assert(r[2 * i + 1] == a[n + i]); }
        assert(SolutionInPlace().shuffle(a, n) == r);
    }
    {   // random cross-check of the packed version against the straightforward one
        mt19937 rng(1470);
        for (int t = 0; t < 300; t++) {
            int n = 1 + rng() % 50;
            vector<int> a(2 * n);
            for (int& v : a) v = 1 + rng() % 1000;
            assert(SolutionInPlace().shuffle(a, n) == Solution().shuffle(a, n));
        }
    }
    puts("shuffle-the-array: ok");
}
#endif
