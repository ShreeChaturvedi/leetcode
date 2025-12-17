// smallest-subsequence-of-distinct-characters | LC 1081 | Medium | https://leetcode.com/problems/smallest-subsequence-of-distinct-characters/
// Identical to LC 316 remove-duplicate-letters.
// Approaches: 1) monotonic stack + last-occurrence index, one pass O(n)  <- primary
//             2) recursive "pick the smallest safe prefix character" O(26 * n), the greedy stated directly
// C++ only: nothing here needs a second language.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: monotonic increasing stack. Time O(n), Space O(26). PRIMARY.
// Two requirements pull against each other: the result must contain each distinct character EXACTLY
// once, and among all such subsequences it must be lexicographically smallest. The set of characters
// is therefore fixed in advance (it is exactly the distinct characters of s); only their order is
// up for grabs, and a subsequence's order is constrained by s.
//
// Lexicographic comparison is decided by the earliest differing position, and here every candidate
// has the same length, so the greedy is: make position 0 as small as possible, then position 1, and
// so on. The stack executes that incrementally. Reading s left to right, holding the answer-so-far
// on a stack:
//
//   - Already on the stack? Skip. A second copy is not allowed, and the copy already placed is at a
//     position at least as good.
//   - Otherwise, while the top of the stack is LARGER than the current character AND that top
//     character appears again later in s, pop it. Popping strictly improves the prefix (a smaller
//     character moves earlier), and "appears again later" is what makes it safe: the popped
//     character can be re-added from a later position, so it is not lost from the result.
//
// The `lastIndex` array is the entire reason this is O(n). Without it you would rescan the suffix at
// every pop. Computing last occurrences up front is one pass over 26 counters.
//
// The stack ends up increasing only in the segments where popping was allowed; it is not globally
// sorted, which is correct: a character with no later occurrence pins everything before it.
class Solution {
public:
    string smallestSubsequence(string s) {
        int last[26];
        for (int i = 0; i < (int)s.size(); ++i) last[s[i] - 'a'] = i;

        bool onStack[26] = {};
        string st;
        for (int i = 0; i < (int)s.size(); ++i) {
            int c = s[i] - 'a';
            if (onStack[c]) continue;                       // exactly one copy of each character
            while (!st.empty() && st.back() > s[i] && last[st.back() - 'a'] > i) {
                onStack[st.back() - 'a'] = false;           // safe to drop: it recurs later
                st.pop_back();
            }
            st.push_back(s[i]);
            onStack[c] = true;
        }
        return st;
    }
};

// ===== Approach 2: recursive prefix greedy. Time O(26 * n), Space O(n) recursion.
// The greedy stated without the stack, which is how you convince yourself the stack is right.
// The first character of the answer must be the smallest character c such that the suffix starting
// at c's chosen occurrence still contains every remaining distinct character. Scan left to right
// tracking the running minimum; the cut point is the earliest index at which some character's count
// drops to zero, because past that index the character is unreachable. Emit the smallest character
// in [0, cut], drop every copy of it from the rest, recurse.
class SolutionRecursive {
public:
    string smallestSubsequence(string s) {
        if (s.empty()) return "";
        int cnt[26] = {};
        for (char ch : s) ++cnt[ch - 'a'];
        int pick = 0;
        for (int i = 0; i < (int)s.size(); ++i) {
            if (s[i] < s[pick]) pick = i;
            if (--cnt[s[i] - 'a'] == 0) break;              // cannot look past the last copy of s[i]
        }
        char c = s[pick];
        string rest;
        for (int i = pick + 1; i < (int)s.size(); ++i)
            if (s[i] != c) rest.push_back(s[i]);
        return c + smallestSubsequence(rest);
    }
};

#ifndef LEETCODE_SUBMIT
// Brute force over all subsequences that use each distinct character exactly once. Exponential, so
// only for tiny strings, but it shares nothing with either approach above.
static string bruteSmallest(const string& s) {
    set<char> distinct(s.begin(), s.end());
    string best;
    int n = s.size();
    for (int mask = 0; mask < (1 << n); ++mask) {
        string cand;
        for (int i = 0; i < n; ++i) if (mask >> i & 1) cand.push_back(s[i]);
        if (cand.size() != distinct.size()) continue;
        set<char> used(cand.begin(), cand.end());
        if (used != distinct) continue;
        if (best.empty() || cand < best) best = cand;
    }
    return best;
}

int main() {
    assert(Solution().smallestSubsequence("bcabc") == "abc");            // sample 1
    assert(Solution().smallestSubsequence("cbacdcbc") == "acdb");        // sample 2
    assert(Solution().smallestSubsequence("a") == "a");                  // n == 1, the minimum
    assert(Solution().smallestSubsequence("aaaaa") == "a");              // all the same character
    assert(Solution().smallestSubsequence("abcde") == "abcde");          // already distinct and sorted
    assert(Solution().smallestSubsequence("edcba") == "edcba");          // no pop is ever safe
    {   // the case a "pop whenever the top is larger" rule gets wrong: the leading b is the ONLY b,
        // so it cannot be dropped for the a that follows.
        assert(Solution().smallestSubsequence("bac") == "bac");
        assert(SolutionRecursive().smallestSubsequence("bac") == "bac");
    }
    {   // the same shape but the b does recur, so popping is safe
        assert(Solution().smallestSubsequence("bacb") == "acb");
    }
    {   // randomized cross-check of both approaches against the exponential brute force
        mt19937 rng(1081);
        for (int t = 0; t < 400; ++t) {
            int n = 1 + rng() % 12;
            string s;
            for (int i = 0; i < n; ++i) s.push_back('a' + rng() % 4);
            string want = bruteSmallest(s);
            assert(Solution().smallestSubsequence(s) == want);
            assert(SolutionRecursive().smallestSubsequence(s) == want);
        }
    }
    {   // stress at the stated limit: n = 1000 over the whole alphabet
        mt19937 rng(5);
        string s;
        for (int i = 0; i < 1000; ++i) s.push_back('a' + rng() % 26);
        string got = Solution().smallestSubsequence(s);
        assert(got == SolutionRecursive().smallestSubsequence(s));
        assert(got.size() == set<char>(s.begin(), s.end()).size());
        // it really is a subsequence of s
        size_t j = 0;
        for (char ch : s) if (j < got.size() && ch == got[j]) ++j;
        assert(j == got.size());
    }
    puts("smallest-subsequence-of-distinct-characters: ok");
}
#endif
