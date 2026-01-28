// minimum-string-length-after-removing-substrings | LC 2696 | Easy | https://leetcode.com/problems/minimum-string-length-after-removing-substrings/
// Approaches: 1) repeated find-and-erase until stable, O(n^2)  2) stack, one pass, O(n)  <- primary
//
// "Minimum possible length" sounds like a search over orderings, but it is not: "AB" and "CD"
// share no letter, so no removal can ever destroy a removal that was available elsewhere. The
// rewriting system is confluent, every maximal sequence of removals ends at the same string, and
// any greedy order is optimal. That is why a single stack pass suffices and no DP is needed.
//
// Stack pass: push each character, and pop instead when it closes the top ('B' onto 'A', 'D' onto
// 'C'). Popping is exactly the "the string concatenates after removing" clause, since whatever was
// under the pair becomes adjacent to whatever comes next.
//
// The version that fails is a single left-to-right sweep that deletes non-overlapping matches once:
// on "AABB" it deletes the middle "AB" and stops at "AB", answering 2 instead of 0. Removals must
// cascade, which the stack gets for free and the erase loop gets by repeating until nothing changes.
// s is uppercase only, so no other letters interfere, and the answer is 0 whenever every character
// pairs off.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: stack. Time O(n), Space O(n). PRIMARY.
class Solution {
public:
    int minLength(string s) {
        string st;                                      // a string used as the stack
        for (char c : s) {
            if (!st.empty() && ((st.back() == 'A' && c == 'B') || (st.back() == 'C' && c == 'D')))
                st.pop_back();
            else
                st.push_back(c);
        }
        return (int)st.size();
    }
};

// ===== Approach 1: erase until the string stops changing. Time O(n^2), Space O(n).
// Kept because it is the literal reading of the operation and shows why one sweep is not enough:
// the outer loop is what makes removals cascade.
class SolutionErase {
public:
    int minLength(string s) {
        bool changed = true;
        while (changed) {
            changed = false;
            for (const string& pat : {string("AB"), string("CD")}) {
                size_t p = s.find(pat);
                if (p != string::npos) { s.erase(p, 2); changed = true; }
            }
        }
        return (int)s.size();
    }
};

#ifndef LEETCODE_SUBMIT
static int both(const string& s) {
    int a = Solution().minLength(s);
    assert(a == SolutionErase().minLength(s));
    return a;
}

int main() {
    assert(both("ABFCACDB") == 2);                       // sample 1, cascades twice down to "FC"
    assert(both("ACBBD") == 5);                          // sample 2, nothing is removable
    assert(both("A") == 1);                              // single character
    assert(both("AB") == 0);                             // one removal empties it
    assert(both("CD") == 0);
    assert(both("BA") == 2);                             // wrong order, "BA" is not a pattern
    assert(both("DC") == 2);

    // Nesting: a one-shot sweep answers 2 here, the correct answer is 0.
    assert(both("AABB") == 0);
    assert(both("CCDD") == 0);
    assert(both("ACDB") == 0);                           // remove CD, then the A and B meet
    assert(both("AACDBB") == 0);                         // two levels of nesting
    assert(both("ACBD") == 4);                           // interleaved, nothing is ever adjacent

    // Cross patterns: removing "AB" must not create a spurious "CD" match and vice versa.
    assert(both("CABD") == 0);                           // removing "AB" creates a fresh "CD"
    assert(both("ACDBFG") == 2);                         // -> "ABFG" -> "FG"

    // 50 nested pairs, n = 100, the stated limit. Everything cancels.
    {
        string s = string(50, 'A') + string(50, 'B');
        assert(both(s) == 0);
    }
    // 100 characters that cancel nothing at all.
    {
        string s(100, 'X');
        assert(both(s) == 100);
    }
    // Worst case for the erase loop: alternating removable and inert characters.
    {
        string s;
        for (int i = 0; i < 25; ++i) s += "ABCD";
        assert((int)s.size() == 100);
        assert(both(s) == 0);
    }
    // Random cross-check of the stack against the repeated-erase reference.
    {
        mt19937 rng(20260727);
        const char alpha[] = "ABCDX";
        for (int trial = 0; trial < 500; ++trial) {
            int n = 1 + (int)(rng() % 20);
            string s;
            for (int i = 0; i < n; ++i) s += alpha[rng() % 5];
            both(s);
        }
    }
    puts("minimum-string-length-after-removing-substrings: ok");
}
#endif
