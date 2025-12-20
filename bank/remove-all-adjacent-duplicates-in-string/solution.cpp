// remove-all-adjacent-duplicates-in-string | LC 1047 | Easy | https://leetcode.com/problems/remove-all-adjacent-duplicates-in-string/
// Approaches: 1) rescan from the start after each removal O(n^2)  2) stack, one pass O(n)  <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: the output string is the stack. Time O(n), Space O(n) for the output only.
// PRIMARY.
// Push each character; if it equals the current top, the pair annihilates, so pop instead.
// The greedy is safe because removals commute: a pair that becomes adjacent can only do so
// after everything between it is gone, and the character that ends up under the top is exactly
// the one it would have met. Writing in place with a length counter is the whole trick, no
// separate stack container.
class Solution {
public:
    string removeDuplicates(string s) {
        int top = 0;                     // s[0..top) is the stack
        for (char c : s) {
            if (top > 0 && s[top - 1] == c) --top;
            else s[top++] = c;
        }
        s.resize(top);
        return s;
    }
};

// ===== Approach 1: find the first adjacent pair, erase it, start over. Time O(n^2), Space O(1).
// This is the literal reading of "repeatedly make removals" and it is what the stack replaces:
// at n = 1e5 with an input like "aaaa...a" it does ~n/2 erases each costing O(n).
class SolutionRescan {
public:
    string removeDuplicates(string s) {
        bool changed = true;
        while (changed) {
            changed = false;
            for (size_t i = 0; i + 1 < s.size(); ++i)
                if (s[i] == s[i + 1]) { s.erase(i, 2); changed = true; break; }
        }
        return s;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    {   // sample 1: the cascade, "abbaca" -> "aaca" -> "ca"
        assert(Solution().removeDuplicates("abbaca") == "ca");
        assert(SolutionRescan().removeDuplicates("abbaca") == "ca");
    }
    {   // sample 2
        assert(Solution().removeDuplicates("azxxzy") == "ay");
        assert(SolutionRescan().removeDuplicates("azxxzy") == "ay");
    }
    {   // length 1, the stated minimum, and a string with nothing to remove
        assert(Solution().removeDuplicates("a") == "a");
        assert(Solution().removeDuplicates("abcde") == "abcde");
    }
    {   // everything cancels down to the empty string, and nested cancellation
        assert(Solution().removeDuplicates("aa") == "");
        assert(Solution().removeDuplicates("abba") == "");
        assert(Solution().removeDuplicates("abccba") == "");
        assert(Solution().removeDuplicates("aaa") == "a");        // odd run leaves one
        assert(Solution().removeDuplicates("aaaa") == "");
    }
    {   // stress: agree with the naive rescan on random 2-letter and 3-letter alphabets,
        // which is where cancellation cascades the most
        mt19937 rng(1047);
        for (int t = 0; t < 800; ++t) {
            int n = 1 + (int)(rng() % 16);
            int alpha = 2 + (int)(rng() % 2);
            string s;
            for (int i = 0; i < n; ++i) s += (char)('a' + rng() % alpha);
            assert(Solution().removeDuplicates(s) == SolutionRescan().removeDuplicates(s));
        }
    }
    {   // n at the stated limit, the worst shape for the rescan version: 1e5 identical chars
        string s(100000, 'a');
        assert(Solution().removeDuplicates(s) == "");
        // 1e5 chars that never cancel
        string t;
        for (int i = 0; i < 100000; ++i) t += (char)('a' + i % 26);
        assert(Solution().removeDuplicates(t) == t);
        // deeply nested: abc...zyx...cba collapses completely, repeated
        string u;
        for (int r = 0; r < 1000; ++r) {
            string half;
            for (int i = 0; i < 26; ++i) half += (char)('a' + i);
            u += half + string(half.rbegin(), half.rend());
        }
        assert(u.size() == 52000);
        assert(Solution().removeDuplicates(u) == "");
    }
    puts("remove-all-adjacent-duplicates-in-string: ok");
}
#endif
