// longest-common-prefix | LC 14 | Easy | https://leetcode.com/problems/longest-common-prefix/
// Approaches: 1) vertical scan O(total chars)  <- primary  2) min/max lexicographic pair  3) horizontal shrink
// 1 <= strs.length <= 200, 0 <= strs[i].length <= 200, lowercase English letters. An EMPTY string in
// the input forces the answer to "" immediately, which is the case every off-by-one gets wrong.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: vertical scan, column by column. Time O(sum of lengths) worst case, Space O(1). PRIMARY.
// Stops at the first column where any string ends or disagrees, so it reads only prefix-length columns.
class Solution {
public:
    string longestCommonPrefix(vector<string>& strs) {
        for (size_t col = 0; col < strs[0].size(); ++col) {
            char c = strs[0][col];
            for (size_t i = 1; i < strs.size(); ++i)
                if (col >= strs[i].size() || strs[i][col] != c)
                    return strs[0].substr(0, col);
        }
        return strs[0];                        // strs[0] is a prefix of everything (or is itself "")
    }
};

// ===== Approach 2: only the lexicographic min and max matter. Time O(n * L) for the scan, Space O(1).
// Anything shared by the smallest and the largest string is shared by every string sorted between them,
// so one comparison of two strings settles it. Neat, and the fastest to state; not faster asymptotically.
class SolutionMinMax {
public:
    string longestCommonPrefix(vector<string>& strs) {
        auto [lo, hi] = minmax_element(strs.begin(), strs.end());
        size_t i = 0;
        while (i < lo->size() && i < hi->size() && (*lo)[i] == (*hi)[i]) ++i;
        return lo->substr(0, i);
    }
};

// ===== Approach 3: horizontal, shrink a running prefix against each string. Time O(sum of lengths), Space O(1).
// The obvious first idea. Worst case it copies the whole first string before shrinking it away.
class SolutionHorizontal {
public:
    string longestCommonPrefix(vector<string>& strs) {
        string pre = strs[0];
        for (size_t i = 1; i < strs.size() && !pre.empty(); ++i) {
            size_t j = 0;
            while (j < pre.size() && j < strs[i].size() && pre[j] == strs[i][j]) ++j;
            pre.resize(j);
        }
        return pre;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<string> strs, string want) {
    assert(Solution().longestCommonPrefix(strs) == want);
    assert(SolutionMinMax().longestCommonPrefix(strs) == want);
    assert(SolutionHorizontal().longestCommonPrefix(strs) == want);
}
int main() {
    check({"flower", "flow", "flight"}, "fl");     // sample 1
    check({"dog", "racecar", "car"}, "");          // sample 2: nothing shared at all
    check({"a"}, "a");                             // single string: itself
    check({""}, "");                               // single empty string
    check({"", "b"}, "");                          // an empty string zeroes the answer
    check({"ab", ""}, "");                         // ...from either position
    check({"abc", "abc", "abc"}, "abc");           // all identical: the full string
    check({"abcd", "abc"}, "abc");                 // one is a strict prefix of the other
    check({"abc", "abcd"}, "abc");                 // and with the shorter one first
    check({"c", "acc", "ccc"}, "");                // first char differs
    check({"aa", "aa"}, "aa");
    {   // 200 strings of length 200 sharing 199 chars, the stated size limit
        vector<string> v(200, string(200, 'x'));
        for (int i = 0; i < 200; ++i) v[i][199] = char('a' + i % 26);
        check(v, string(199, 'x'));
        v[137] = string(200, 'x');                 // one string now agrees to the end
        check(v, string(199, 'x'));
        v[0] = "";                                 // and one empty string still collapses it
        check(v, "");
    }
    puts("longest-common-prefix: ok");
}
#endif
