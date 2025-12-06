// find-all-anagrams-in-a-string | LC 438 | Medium | https://leetcode.com/problems/find-all-anagrams-in-a-string/
// Approaches: 1) fixed window, compare 26-counts each step O(26n)  2) fixed window + matched counter O(n) <- primary
// Constraints: 1 <= |s|, |p| <= 3e4, lowercase English only. The window is a FIXED width |p|, so
// this is not the shrinking two-pointer window of "minimum window substring"; one in, one out.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: sliding window with a running count of satisfied letters. Time O(n), Space O(1). PRIMARY.
// `matched` = how many of the 26 letters currently have window count == p count. Each step changes
// two letters at most, and each of those changes `matched` by at most 1, so the check is O(1).
// The order matters: adjust the count, then re-test that letter against the target.
class Solution {
public:
    vector<int> findAnagrams(string s, string p) {
        vector<int> out;
        int n = (int)s.size(), m = (int)p.size();
        if (n < m) return out;
        array<int, 26> need{}, have{};
        for (char c : p) ++need[c - 'a'];
        int matched = 0;
        for (int i = 0; i < 26; ++i) if (need[i] == 0) ++matched;   // letters absent from p start matched
        for (int i = 0; i < n; ++i) {
            int in = s[i] - 'a';
            if (have[in]++ == need[in]) --matched;                  // was equal, now over
            else if (have[in] == need[in]) ++matched;               // just hit the target
            if (i >= m) {
                int out_ = s[i - m] - 'a';
                if (have[out_]-- == need[out_]) --matched;          // was equal, now under
                else if (have[out_] == need[out_]) ++matched;
            }
            if (i >= m - 1 && matched == 26) out.push_back(i - m + 1);
        }
        return out;
    }
};

// ===== Approach 1: same window, but compare the two 26-arrays outright. Time O(26n), Space O(1).
// 26 is a constant so this passes comfortably; it is the version to write in an interview first,
// and the `matched` counter above is the refinement that removes the constant factor.
class SolutionCompare {
public:
    vector<int> findAnagrams(string s, string p) {
        vector<int> out;
        int n = (int)s.size(), m = (int)p.size();
        if (n < m) return out;
        array<int, 26> need{}, have{};
        for (char c : p) ++need[c - 'a'];
        for (int i = 0; i < n; ++i) {
            ++have[s[i] - 'a'];
            if (i >= m) --have[s[i - m] - 'a'];
            if (i >= m - 1 && have == need) out.push_back(i - m + 1);
        }
        return out;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(string s, string p, vector<int> want) {
    assert(Solution().findAnagrams(s, p) == want);                  // indices come out ascending
    assert(SolutionCompare().findAnagrams(s, p) == want);
}
int main() {
    check("cbaebabacd", "abc", {0, 6});                             // sample 1
    check("abab", "ab", {0, 1, 2});                                 // sample 2: overlapping windows
    check("a", "a", {0});                                           // |s| == |p| == 1
    check("a", "ab", {});                                           // |p| > |s|, must not read past the end
    check("aaaaa", "aa", {0, 1, 2, 3});                             // all same letter
    check("abc", "xyz", {});                                        // disjoint alphabets
    check("baa", "aa", {1});                                        // answer at the very end
    check("aabc", "abc", {1});                                      // window must drop the extra 'a'
    check("abacbabc", "abc", {1, 2, 3, 5});                         // several overlapping hits
    {                                                               // |s| = 3e4 of 'a', |p| = 100
        string s(30000, 'a'), p(100, 'a');
        auto got = Solution().findAnagrams(s, p);
        assert(got.size() == 30000 - 100 + 1 && got.front() == 0 && got.back() == 29900);
        assert(got == SolutionCompare().findAnagrams(s, p));
    }
    {                                                               // 3e4 with exactly one hit at the tail
        string p = "abcde";
        string s(29995, 'z');
        s += "edcba";
        assert((Solution().findAnagrams(s, p) == vector<int>{29995}));
    }
    {                                                               // |p| == |s| == 3e4, one window
        string s(30000, 'q'), p(30000, 'q');
        assert((Solution().findAnagrams(s, p) == vector<int>{0}));
    }
    puts("find-all-anagrams-in-a-string: ok");
}
#endif
