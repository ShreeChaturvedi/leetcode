// count-the-number-of-consistent-strings | LC 1684 | Easy | https://leetcode.com/problems/count-the-number-of-consistent-strings/
// Approaches: 1) 26-bit mask, one AND per word  <- primary  2) bool lookup table, char by char
// Constraints: 1 <= words.length <= 1e4, 1 <= words[i].length <= 10, allowed has <= 26 distinct
// lowercase letters. Total work is at most 1e5 characters, so anything linear is fine.
//
// "Consistent" is one-directional: every char of the word must be in allowed. The word does NOT
// have to use all of allowed. Sample 2 (allowed "abc", the word "a" counts) is the check for that.
//
// Fold allowed into a 26-bit set, fold each word the same way, and the word is consistent iff
// wordMask & ~allowedMask == 0, i.e. wordMask is a subset of allowedMask.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: subset test on 26-bit masks. Time O(sum |words[i]|), Space O(1). PRIMARY.
class Solution {
public:
    int countConsistentStrings(string allowed, vector<string>& words) {
        int ok = 0;
        for (char c : allowed) ok |= 1 << (c - 'a');
        int ans = 0;
        for (const string& w : words) {
            int m = 0;
            for (char c : w) m |= 1 << (c - 'a');
            if ((m & ~ok) == 0) ++ans;                       // every bit of w is also in allowed
        }
        return ans;
    }
};

// ===== Approach 2: bool lookup table. Time O(sum |words[i]|), Space O(1).
// Same idea without the bit trick, and it short-circuits on the first bad char instead of
// scanning the whole word. Faster in practice on long words with an early mismatch.
class SolutionTable {
public:
    int countConsistentStrings(string allowed, vector<string>& words) {
        bool ok[26] = {};
        for (char c : allowed) ok[c - 'a'] = true;
        int ans = 0;
        for (const string& w : words) {
            bool good = true;
            for (char c : w)
                if (!ok[c - 'a']) { good = false; break; }
            ans += good;
        }
        return ans;
    }
};

// ===== WRONG: dedups the words before counting. Kept as a trap, not a solution.
// Passes all three official samples, because every sample's word list happens to have distinct
// strings. The problem asks for the number of consistent strings in the array, and the array can
// repeat: allowed = "ab", words = {"a","a"} is 2, this returns 1.
class SolutionWrongDedup {
public:
    int countConsistentStrings(string allowed, vector<string>& words) {
        bool ok[26] = {};
        for (char c : allowed) ok[c - 'a'] = true;
        set<string> seen;
        for (const string& w : words) {
            bool good = true;
            for (char c : w)
                if (!ok[c - 'a']) { good = false; break; }
            if (good) seen.insert(w);
        }
        return (int)seen.size();
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    Solution s;
    SolutionTable t;
    SolutionWrongDedup wrong;

    {   vector<string> w{"ad", "bd", "aaab", "baa", "badab"};                         // sample 1
        assert(s.countConsistentStrings("ab", w) == 2);
        assert(t.countConsistentStrings("ab", w) == 2);
        assert(wrong.countConsistentStrings("ab", w) == 2); }                         // the trap passes it
    {   vector<string> w{"a", "b", "c", "ab", "ac", "bc", "abc"};                     // sample 2
        assert(s.countConsistentStrings("abc", w) == 7);
        assert(t.countConsistentStrings("abc", w) == 7);
        assert(wrong.countConsistentStrings("abc", w) == 7); }
    {   vector<string> w{"cc", "acd", "b", "ba", "bac", "bad", "ac", "d"};            // sample 3
        assert(s.countConsistentStrings("cad", w) == 4);
        assert(t.countConsistentStrings("cad", w) == 4);
        assert(wrong.countConsistentStrings("cad", w) == 4); }

    // The separating input for the dedup trap: repeated words each count.
    {   vector<string> w{"a", "a", "a"};
        assert(s.countConsistentStrings("ab", w) == 3);
        assert(t.countConsistentStrings("ab", w) == 3);
        assert(wrong.countConsistentStrings("ab", w) == 1); }

    // Single word, single allowed char: both ends of the size constraint.
    {   vector<string> w{"a"};   assert(s.countConsistentStrings("a", w) == 1); }
    {   vector<string> w{"b"};   assert(s.countConsistentStrings("a", w) == 0); }
    // A word may use a strict subset of allowed, and allowed may be the whole alphabet.
    {   vector<string> w{"z", "az", "qq"};
        assert(s.countConsistentStrings("abcdefghijklmnopqrstuvwxyz", w) == 3); }
    // Nothing consistent at all.
    {   vector<string> w{"xy", "yz", "zx"};  assert(s.countConsistentStrings("ab", w) == 0); }

    // Stress at the stated limits: 1e4 words of length 10, and the two approaches must agree.
    {   mt19937 rng(11);
        vector<string> w(10000);
        for (string& x : w) {
            x.resize(10);
            for (char& c : x) c = char('a' + rng() % 5);
        }
        int a = s.countConsistentStrings("abc", w), b = t.countConsistentStrings("abc", w);
        assert(a == b); }

    puts("count-the-number-of-consistent-strings: ok");
}
#endif
