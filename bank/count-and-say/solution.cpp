// count-and-say | LC 38 | Medium | https://leetcode.com/problems/count-and-say/
// Approaches: 1) iterative run-length encode, n-1 times  <- primary  2) the same step, recursively
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: iterate the RLE step. Time O(sum of lengths), Space O(len). PRIMARY.
// There is no formula; the term is defined only by the previous term, so you build all n. Each step
// is a run-length encode: walk the string, count how far the current character repeats, append
// count then character. Two things to keep straight: a run count can exceed 9 in principle so it is
// appended as a number, not a single digit (it never does for these seeds, but writing
// `s += ('0' + cnt)` is the habit that breaks elsewhere), and the very last run needs flushing,
// which the "scan j forward" shape handles for free.
// n <= 30 and the length grows by Conway's constant ~1.303 per step, so term 30 is 4462 characters.
class Solution {
public:
    string countAndSay(int n) {
        string s = "1";
        for (int step = 1; step < n; ++step) {
            string next;
            for (size_t i = 0; i < s.size();) {
                size_t j = i;
                while (j < s.size() && s[j] == s[i]) ++j;
                next += to_string(j - i);
                next += s[i];
                i = j;
            }
            s.swap(next);
        }
        return s;
    }
};

// ===== Approach 2: recursion straight off the definition. Time and space the same, plus n stack
// frames. Reads closer to the statement, countAndSay(n) = RLE(countAndSay(n-1)), and n <= 30 makes
// the depth harmless. Kept because the problem's follow-up asks for the iterative form, so both
// belong side by side.
class SolutionRec {
public:
    string countAndSay(int n) {
        if (n == 1) return "1";
        string s = countAndSay(n - 1), next;
        for (size_t i = 0; i < s.size();) {
            size_t j = i;
            while (j < s.size() && s[j] == s[i]) ++j;
            next += to_string(j - i);
            next += s[i];
            i = j;
        }
        return next;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    assert(Solution().countAndSay(1) == "1");                // sample 2, the base case
    assert(Solution().countAndSay(2) == "11");
    assert(Solution().countAndSay(3) == "21");
    assert(Solution().countAndSay(4) == "1211");             // sample 1
    assert(Solution().countAndSay(5) == "111221");
    assert(Solution().countAndSay(6) == "312211");           // first term with a run of 3
    assert(Solution().countAndSay(7) == "13112221");
    assert(Solution().countAndSay(8) == "1113213211");
    {   // the two implementations must agree on every term in range
        for (int n = 1; n <= 30; ++n)
            assert(Solution().countAndSay(n) == SolutionRec().countAndSay(n));
    }
    {   // structural invariants at n = 30, the stated limit
        string s = Solution().countAndSay(30);
        assert(s.size() == 4462);                            // length of term 30
        for (char c : s) assert(c == '1' || c == '2' || c == '3');  // only 1, 2, 3 ever appear
        assert(s.substr(0, 8) == "31131122");
    }
    {   // each term really is the RLE of the previous one, checked by decoding forward
        for (int n = 2; n <= 20; ++n) {
            string prev = Solution().countAndSay(n - 1), cur = Solution().countAndSay(n);
            string decoded;
            for (size_t i = 0; i + 1 < cur.size(); i += 2)
                decoded.append(cur[i] - '0', cur[i + 1]);    // pairs, since counts stay single digit
            assert(decoded == prev);
        }
    }
    puts("count-and-say: ok");
}
#endif
