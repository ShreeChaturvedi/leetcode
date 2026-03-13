// separate-black-and-white-balls | LC 2938 | Medium | https://leetcode.com/problems/separate-black-and-white-balls/
// Adjacent swaps to move every '1' right of every '0'. Count the 1-before-0 inversions.
// Approaches: 1) O(n^2) inversion count, for the derivation
//             2) one pass, add the running count of 1s at every 0  <- primary
//             3) same total as sum of per-1 displacement to its final slot, an independent check
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: one pass, running count of 1s. Time O(n), Space O(1). PRIMARY.
// A swap of two adjacent balls changes the arrangement by exactly one inversion, where an inversion
// is a '1' sitting left of a '0'. The target state has zero inversions, so the answer is the
// inversion count, and it is achievable because any string with an inversion has an adjacent "10"
// somewhere to fix.
// So: sweep left to right, and every time a '0' appears, every '1' seen so far must cross it.
// THE trap is the return type. n = 10^5, and "1"*50000 + "0"*50000 gives 50000*50000 = 2.5e9, past
// INT_MAX. LeetCode's signature returns long long for exactly this reason; an int accumulator
// overflows on a legal input. Both the counter and the total must be 64-bit.
class Solution {
public:
    long long minimumSteps(string s) {
        long long ones = 0, steps = 0;
        for (char c : s) {
            if (c == '1') ++ones;
            else steps += ones;                 // this 0 must swap past every 1 to its left
        }
        return steps;
    }
};

// ===== Approach 3: sum of displacements. Time O(n), Space O(1). Independent formulation.
// Minimum adjacent swaps never reorder two 1s, so the i-th '1' from the left ends at slot
// n - m + i where m is the total number of 1s. Every swap advances exactly one '1' by one slot,
// so the answer is the total distance the 1s travel. Different derivation, same number, which is
// what makes it worth keeping as a cross-check.
class SolutionDisplacement {
public:
    long long minimumSteps(string s) {
        long long n = (long long)s.size(), m = 0;
        for (char c : s) if (c == '1') ++m;
        long long steps = 0, i = 0;
        for (long long p = 0; p < n; ++p)
            if (s[p] == '1') { steps += (n - m + i) - p; ++i; }
        return steps;
    }
};

// ===== Approach 1: count inversion pairs directly. Time O(n^2), Space O(1). Kept for the derivation.
class SolutionBrute {
public:
    long long minimumSteps(string s) {
        long long steps = 0;
        for (size_t i = 0; i < s.size(); ++i)
            for (size_t j = i + 1; j < s.size(); ++j)
                if (s[i] == '1' && s[j] == '0') ++steps;
        return steps;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    assert(Solution().minimumSteps("101") == 1);              // sample 1
    assert(Solution().minimumSteps("100") == 2);              // sample 2
    assert(Solution().minimumSteps("0111") == 0);             // sample 3, already grouped
    assert(SolutionDisplacement().minimumSteps("101") == 1);
    assert(SolutionDisplacement().minimumSteps("100") == 2);
    assert(SolutionDisplacement().minimumSteps("0111") == 0);

    assert(Solution().minimumSteps("0") == 0);                // n = 1
    assert(Solution().minimumSteps("1") == 0);
    assert(Solution().minimumSteps("0000") == 0);             // no 1s at all
    assert(Solution().minimumSteps("1111") == 0);             // no 0s at all
    assert(Solution().minimumSteps("10") == 1);
    assert(Solution().minimumSteps("1100") == 4);             // worst small case, 2*2 inversions

    {   // agreement across all three on every string of length <= 12
        for (int n = 1; n <= 12; ++n)
            for (int mask = 0; mask < (1 << n); ++mask) {
                string s(n, '0');
                for (int b = 0; b < n; ++b) if (mask >> b & 1) s[b] = '1';
                long long a = Solution().minimumSteps(s);
                assert(SolutionDisplacement().minimumSteps(s) == a);
                assert(SolutionBrute().minimumSteps(s) == a);
            }
    }
    {   // overflow guard: the maximum-inversion input at n = 10^5. An int accumulator wraps here.
        string s = string(50000, '1') + string(50000, '0');
        long long expect = 50000LL * 50000LL;                 // 2.5e9 > INT_MAX
        assert(expect > (long long)INT_MAX);
        assert(Solution().minimumSteps(s) == expect);
        assert(SolutionDisplacement().minimumSteps(s) == expect);
    }
    {   // stress: alternating "10" repeated, n = 10^5. Answer is 1 + 2 + ... + 50000.
        string s;
        for (int i = 0; i < 50000; ++i) s += "10";
        long long expect = 50000LL * 50001LL / 2;
        assert(Solution().minimumSteps(s) == expect);
        assert(SolutionDisplacement().minimumSteps(s) == expect);
    }
    puts("separate-black-and-white-balls: ok");
}
#endif
