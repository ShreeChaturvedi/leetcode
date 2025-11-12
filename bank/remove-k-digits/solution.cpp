// remove-k-digits | LC 402 | Medium | https://leetcode.com/problems/remove-k-digits/
// Approaches: 1) greedy, pick the smallest digit in each window  2) monotonic stack  <- primary
// Length is fixed at n - k, so smaller means: make the leftmost digit as small as possible, then
// the next, and so on. Constraints: 1 <= k <= num.length <= 10^5, no leading zeros in the input.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: increasing monotonic stack. Time O(n), Space O(n). PRIMARY.
// Scan left to right. While the last kept digit is larger than the incoming one and there are
// removals left, pop it: deleting a digit that is bigger than its right neighbour always shrinks
// the number. Three things people get wrong, all of them in the tail:
//   - k can still be positive at the end (input already non-decreasing, e.g. "112"), so drop that
//     many digits from the BACK, where they are the least significant.
//   - leading zeros must be stripped ("10200", k=1 -> "0200" -> "200").
//   - stripping everything means the answer is "0", not "".
class Solution {
public:
    string removeKdigits(string num, int k) {
        string st;
        st.reserve(num.size());
        for (char c : num) {
            while (k && !st.empty() && st.back() > c) { st.pop_back(); --k; }
            st.push_back(c);
        }
        st.resize(st.size() - k);                     // leftovers come off the least significant end
        int i = 0;
        while (i < (int)st.size() && st[i] == '0') ++i;
        string out = st.substr(i);
        return out.empty() ? "0" : out;
    }
};

// ===== Approach 1: greedy by windows. Time O(n * k), Space O(n). The derivation.
// Build the answer digit by digit: the first digit of the result must be the smallest digit in
// num[0 .. k], because anything further right leaves too few digits behind. Take it (ties go to the
// leftmost, which keeps the most material), then repeat on the suffix with the budget reduced by
// how far you jumped. Correct but quadratic when k is large, which the stack fixes.
class SolutionGreedy {
public:
    string removeKdigits(string num, int k) {
        int n = (int)num.size(), keep = n - k;
        string out;
        int start = 0;
        for (int taken = 0; taken < keep; ++taken) {
            int best = start;                         // window is [start, n - (keep - taken)]
            int last = n - (keep - taken);
            for (int i = start; i <= last; ++i)
                if (num[i] < num[best]) best = i;
            out += num[best];
            start = best + 1;
        }
        int i = 0;
        while (i < (int)out.size() && out[i] == '0') ++i;
        out = out.substr(i);
        return out.empty() ? "0" : out;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(string num, int k, string want) {
    assert(Solution().removeKdigits(num, k) == want);
    assert(SolutionGreedy().removeKdigits(num, k) == want);
}
int main() {
    check("1432219", 3, "1219");                      // sample 1
    check("10200", 1, "200");                         // sample 2: leading zero appears after removal
    check("10", 2, "0");                              // sample 3: nothing left, answer is "0"
    puts("remove-k-digits: ok");
}
#endif
