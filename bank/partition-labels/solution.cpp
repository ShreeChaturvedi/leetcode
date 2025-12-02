// partition-labels | LC 763 | Medium | https://leetcode.com/problems/partition-labels/
// Approaches: 1) last-occurrence table + greedy sweep O(n)  <- primary
//             2) same information as 26 intervals, merged O(n + 26 log 26)
// C++ only: a 26-slot array and one pass; nothing about it changes in another language.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: last occurrence of each letter, one greedy sweep. Time O(n), Space O(1). PRIMARY.
// A partition is legal iff no letter inside it appears after it. So while scanning, keep `end` =
// the furthest last-occurrence of any letter seen so far in the current piece. The moment i reaches
// end, every letter in [start, i] is fully contained here and nothing later can pull the piece
// wider. Cut there. Cutting at the FIRST such i is what makes the piece count maximal; any later
// cut merges two valid pieces.
class Solution {
public:
    vector<int> partitionLabels(string s) {
        int last[26];
        for (int i = 0; i < (int)s.size(); ++i) last[s[i] - 'a'] = i;
        vector<int> out;
        int start = 0, end = 0;
        for (int i = 0; i < (int)s.size(); ++i) {
            end = max(end, last[s[i] - 'a']);
            if (i == end) {                 // piece closes exactly here
                out.push_back(i - start + 1);
                start = i + 1;
            }
        }
        return out;
    }
};

// ===== Approach 2: each letter is the interval [first, last]; merge overlaps. Time O(n), Space O(1).
// Kept because it names what the greedy is doing: the answer is the merged-interval cover of 26
// intervals, and interval merging is the reusable idea. Sorting 26 items is free, so this is still
// linear in n, just with a bigger constant and a second pass.
class SolutionIntervals {
public:
    vector<int> partitionLabels(string s) {
        int first[26], last[26];
        fill(begin(first), end(first), -1);
        for (int i = 0; i < (int)s.size(); ++i) {
            int c = s[i] - 'a';
            if (first[c] < 0) first[c] = i;
            last[c] = i;
        }
        vector<pair<int, int>> iv;
        for (int c = 0; c < 26; ++c)
            if (first[c] >= 0) iv.push_back({first[c], last[c]});
        sort(iv.begin(), iv.end());
        vector<int> out;
        int lo = iv.empty() ? 0 : iv[0].first, hi = iv.empty() ? -1 : iv[0].second;
        for (size_t k = 1; k < iv.size(); ++k) {
            if (iv[k].first <= hi) {                    // overlaps, same partition
                hi = max(hi, iv[k].second);
            } else {
                out.push_back(hi - lo + 1);
                lo = iv[k].first;
                hi = iv[k].second;
            }
        }
        if (!iv.empty()) out.push_back(hi - lo + 1);
        return out;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(const string& s, vector<int> want) {
    assert(Solution().partitionLabels(s) == want);
    assert(SolutionIntervals().partitionLabels(s) == want);
}

int main() {
    check("ababcbacadefegdehijhklij", {9, 7, 8});      // sample 1
    check("eccbbbbdec", {10});                          // sample 2, one piece swallows everything
    check("a", {1});                                    // single character
    check("abcdefg", {1, 1, 1, 1, 1, 1, 1});            // all distinct, every char its own piece
    check("aaaaa", {5});                                // all same
    check("abab", {4});                                 // interleaved, cannot split
    check("abaccb", {6});                               // the naive "cut at first repeat end" trap:
                                                        // 'a' closes at 2 but 'b' at 5 keeps it open
    check("eaaaabaaec", {9, 1});                        // last letter alone after a long piece

    {   // n at the stated limit, 500 chars: 26 blocks of the same letter, then one letter tying
        // the whole thing together. Answer must be a single piece of length 500.
        string s;
        for (int c = 0; c < 26; ++c) s += string(9, char('a' + c));
        s += string(500 - s.size() - 1, 'z');
        s += 'a';                                       // reaches back to index 0
        assert((int)s.size() == 500);
        vector<int> got = Solution().partitionLabels(s);
        assert(got == vector<int>{500});
        assert(SolutionIntervals().partitionLabels(s) == got);
    }
    {   // sizes must always sum back to n
        mt19937 rng(763);
        for (int trial = 0; trial < 500; ++trial) {
            int n = 1 + (int)(rng() % 500);
            string s(n, 'a');
            int alphabet = 1 + (int)(rng() % 26);
            for (char& ch : s) ch = char('a' + rng() % alphabet);
            vector<int> got = Solution().partitionLabels(s);
            assert(accumulate(got.begin(), got.end(), 0) == n);
            assert(SolutionIntervals().partitionLabels(s) == got);
            // every letter must live in exactly one piece
            int at = 0;
            for (int len : got) {
                set<char> here(s.begin() + at, s.begin() + at + len);
                for (int j = 0; j < n; ++j)
                    if (here.count(s[j])) assert(j >= at && j < at + len);
                at += len;
            }
        }
    }
    puts("partition-labels: ok");
}
#endif
