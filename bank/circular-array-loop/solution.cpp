// circular-array-loop | LC 457 | Medium | https://leetcode.com/problems/circular-array-loop/
// Approaches: 1) Floyd from every start, direction checked each step, dead paths zeroed in place  <- primary
//             2) per-start walk recording step numbers in a map, O(n^2) reference
// C++ only: the trick is in-place mutation of the input, which reads the same everywhere.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: Floyd + in-place marking. Time O(n), Space O(1). PRIMARY.
// Answers the follow-up. Two conditions in the statement are what solutions actually get wrong, and
// they are independent:
//
//   k > 1        A self-loop does not count. nums[i] == n (or any multiple) sends i back to itself.
//                Example 2 is precisely this: index 5 holds 6 in an array of length 6, so 5 -> 5,
//                and the answer is false. That example already fails any solution that forgets it.
//   one sign     Every index on the cycle must move the same way. Example 3's explanation walks
//                through 0 -> 1 -> 0 in [1,-1,5,1,4] and rejects it for mixing directions, but the
//                array still answers true on a different cycle (3 -> 4 -> 3), so example 3 does NOT
//                separate a solution that ignores direction. Nor do examples 1 and 2. See
//                SolutionWrongDirection below for the input that does.
//
// The array itself is the visited set, which is how the space stays O(1). After a start index fails
// to produce a cycle, every index reachable from it in that direction is written to 0. That is
// sound: if any of those indices sat on a valid cycle, the walk from the start would have entered
// the cycle and Floyd would have found it, since a functional graph reachable set is a rho shape
// and Floyd handles the tail. A 0 then reads as "dead" on every later start, because the sign test
// nums[x] * nums[start] > 0 is false for 0, so a burned index also terminates a later walk.
//
// nums[i] * nums[start] fits in int: |nums[i]| <= 1000, so the product is at most 1e6.
class Solution {
public:
    bool circularArrayLoop(vector<int>& nums) {
        const int n = nums.size();
        auto next = [&](int i) {
            int j = (i + nums[i]) % n;                 // C++ % keeps the dividend's sign
            return j < 0 ? j + n : j;
        };
        for (int i = 0; i < n; ++i) {
            if (nums[i] == 0) continue;                // burned by an earlier start
            const int sign = nums[i];
            int slow = i, fast = i;
            while (true) {
                int s = next(slow);
                if (nums[s] * sign <= 0) break;        // direction flipped, or hit a burned index
                int f = next(fast);
                if (nums[f] * sign <= 0) break;
                f = next(f);
                if (nums[f] * sign <= 0) break;
                slow = s;
                fast = f;
                if (slow == fast) {
                    if (next(slow) != slow) return true;   // k > 1, and every step agreed in sign
                    break;                                 // self-loop, does not count
                }
            }
            for (int j = i; nums[j] * sign > 0; ) {    // burn the whole failed path
                int nxt = next(j);
                nums[j] = 0;
                j = nxt;
            }
        }
        return false;
    }
};

// ===== Approach 2: walk each start, remember the step number of each index. Time O(n^2), Space O(n).
// The obvious version and the reference the randomized test cross-checks against. From start i,
// step forward while the sign matches, stamping each index with the step at which it was reached.
// Revisiting a stamped index closes a cycle whose length is the difference of the two steps, so
// k > 1 is a subtraction rather than a special case. No mutation of nums, which is why it is worth
// keeping: it makes the in-place version above falsifiable.
class SolutionStamp {
public:
    bool circularArrayLoop(vector<int>& nums) {
        const int n = nums.size();
        auto next = [&](int i) {
            int j = (i + nums[i]) % n;
            return j < 0 ? j + n : j;
        };
        for (int i = 0; i < n; ++i) {
            vector<int> step(n, -1);
            const int sign = nums[i];
            int cur = i, t = 0;
            while (step[cur] == -1) {
                step[cur] = t++;
                int nxt = next(cur);
                if (nums[nxt] * sign <= 0) { cur = -1; break; }   // direction changed
                cur = nxt;
            }
            if (cur != -1 && t - step[cur] > 1) return true;
        }
        return false;
    }
};

// ===== WRONG on purpose: enforces k > 1 but never checks that the cycle moves in one direction.
// It passes all three official examples. Example 1 and example 3 are true anyway. Example 2 is the
// interesting one: every index there funnels into index 5 and the only cycle in the whole functional
// graph is the self-loop 5 -> 5, so dropping the direction test still leaves nothing of length > 1
// to find and it correctly returns false.
// The separating input is [1,-1]: 0 -> 1 -> 0 is a cycle of length 2, but nums[0] > 0 and
// nums[1] < 0, so the real answer is false and this returns true. That is the same 1, -1 pair
// example 3 opens with, isolated so no other cycle can rescue the answer.
class SolutionWrongDirection {
public:
    bool circularArrayLoop(vector<int>& nums) {
        const int n = nums.size();
        auto next = [&](int i) {
            int j = (i + nums[i]) % n;
            return j < 0 ? j + n : j;
        };
        for (int i = 0; i < n; ++i) {
            vector<int> step(n, -1);
            int cur = i, t = 0;
            while (step[cur] == -1) {
                step[cur] = t++;
                cur = next(cur);
            }
            if (t - step[cur] > 1) return true;
        }
        return false;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> nums, bool want) {
    vector<int> a = nums, b = nums;
    assert(Solution().circularArrayLoop(a) == want);          // mutates its input, hence the copies
    assert(SolutionStamp().circularArrayLoop(b) == want);
}

int main() {
    check({2, -1, 1, 2, 2}, true);            // sample 1: 0 -> 2 -> 3 -> 0, all forward
    check({-1, -2, -3, -4, -5, 6}, false);    // sample 2: index 5 holds 6 in an array of 6, k == 1
    check({1, -1, 5, 1, 4}, true);            // sample 3: 3 -> 4 -> 3 is valid; 0 -> 1 -> 0 is not
    check({1, -1}, false);                    // k > 1 but the two steps disagree in direction
    check({5}, false);                        // n == 1, the stated minimum: only a self-loop exists
    check({-1}, false);
    check({1, 1}, true);                      // smallest true case: 0 -> 1 -> 0, both forward
    check({-1, -1}, true);                    // same in reverse
    check({2, 2}, false);                     // both are self-loops, k == 1 twice over
    check({3, 1, 2}, true);                   // nums[0] = 3 = n is a self-loop, but 1 -> 2 -> 1 is not
    check({-1, -1, -1}, true);                // a wholly backward cycle, 0 -> 2 -> 1 -> 0
    check({1, 2, 3, 4, 5}, true);             // uneven forward strides still close: 0 -> 1 -> 3 -> 2 -> 0
    check({-2, 1, -1, -2, -2}, false);        // every walk here runs into a sign change
    check({2, 1, -1, -2}, false);
    {   // the direction-blind version passes every official example, then breaks on [1,-1]
        SolutionWrongDirection w;
        vector<int> s1{2, -1, 1, 2, 2}, s2{-1, -2, -3, -4, -5, 6}, s3{1, -1, 5, 1, 4}, sep{1, -1};
        assert(w.circularArrayLoop(s1) == true);
        assert(w.circularArrayLoop(s2) == false);
        assert(w.circularArrayLoop(s3) == true);
        assert(w.circularArrayLoop(sep) == true);             // should be false
    }
    {   // exhaustive cross-check of the in-place version against the stamping reference
        mt19937 rng(457);
        for (int trial = 0; trial < 20000; ++trial) {
            int n = 1 + (int)(rng() % 7);
            vector<int> nums(n);
            for (int& v : nums) {
                v = (int)(rng() % 9) - 4;                     // -4..4, nums[i] != 0 is required
                if (v == 0) v = 1;
            }
            vector<int> a = nums, b = nums;
            assert(Solution().circularArrayLoop(a) == SolutionStamp().circularArrayLoop(b));
        }
    }
    {   // n = 5000, the stated maximum, one forward cycle covering every index. O(n) or it hangs.
        vector<int> nums(5000, 1);
        assert(Solution().circularArrayLoop(nums) == true);
    }
    {   // n = 5000 with no cycle at all: a forward chain that dead-ends into a backward element.
        // This is the case the in-place burning exists for. Without it, every one of the 5000
        // starts would rewalk its own suffix, which is 1.2e7 steps instead of 5000.
        vector<int> nums(5000, 1);
        nums[4999] = -1;
        assert(Solution().circularArrayLoop(nums) == false);
    }
    {   // every index its own self-loop: k > 1 has to reject 1000 candidate cycles in a row. n is
        // 1000 rather than 5000 because a self-loop needs nums[i] to be a multiple of n and the
        // stated bound is |nums[i]| <= 1000, so n = 5000 cannot have one at all.
        vector<int> nums(1000, 1000);                        // (i + 1000) % 1000 == i
        assert(Solution().circularArrayLoop(nums) == false);
    }
    puts("circular-array-loop: ok");
}
#endif
