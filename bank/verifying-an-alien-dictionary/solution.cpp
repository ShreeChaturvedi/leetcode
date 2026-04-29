// verifying-an-alien-dictionary | LC 953 | Easy | https://leetcode.com/problems/verifying-an-alien-dictionary/
// Approaches: 1) rank table + pairwise compare with the prefix rule O(total chars)  <- primary
//             2) remap every word into the normal alphabet, then is_sorted O(total chars)
// C++ only.
//
// Two ideas, and the second one is the whole problem.
//
// 1. The alphabet is a permutation, so invert it once: rank[c] = position of c in `order`. Then the
//    alien comparison is the ordinary comparison on ranks. Building rank as
//    `rank[order[i] - 'a'] = i` and not `rank[i] = order[i] - 'a'` is the inversion; getting it
//    backwards still gives a valid permutation, so it fails silently rather than crashing.
//
// 2. THE PREFIX RULE. Comparing character by character over min(len(a), len(b)) and returning true
//    when every compared character is equal is wrong: it says ["apple", "app"] is sorted. It is not.
//    Lexicographic order puts a prefix BEFORE the word that extends it, so when the compared prefix
//    matches, the shorter word must come first, and a longer word preceding its own prefix is
//    unsorted. Sample 3 of this problem is exactly that input and exactly that answer (false), so the
//    official samples already separate the bug; SolutionNoPrefixRule below is asserted against
//    sample 3 rather than against something invented. Note it is not affected by `order` at all --
//    sample 3 uses the plain English alphabet, so the trap is purely about length.
//
//    Equal-length equal words are fine: ["app", "app"] is sorted, so the rule is "shorter or equal",
//    strict length comparison only fires when a is strictly longer.
//
// Sizes are tiny (<= 100 words, <= 20 chars each, order is exactly 26 characters, all lowercase), so
// nothing here is about performance. There is no need to compare every pair of words either:
// the alien order is a total order, so pairwise-adjacent checks imply the whole list is sorted.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: invert `order` into a rank table, then check each adjacent pair.
// Time O(sum of word lengths), Space O(1) (26 ints). PRIMARY.
class Solution {
public:
    bool isAlienSorted(vector<string>& words, string order) {
        int rank[26];
        for (int i = 0; i < 26; ++i) rank[order[i] - 'a'] = i;    // invert: letter -> its position
        for (size_t w = 1; w < words.size(); ++w) {
            const string& a = words[w - 1];
            const string& b = words[w];
            size_t m = min(a.size(), b.size()), i = 0;
            while (i < m && a[i] == b[i]) ++i;
            if (i == m) {
                if (a.size() > b.size()) return false;   // prefix rule: "apple" cannot precede "app"
            } else if (rank[a[i] - 'a'] > rank[b[i] - 'a']) {
                return false;                            // first differing letter decides it
            }
        }
        return true;
    }
};

// ===== Approach 2: translate the words into the ordinary alphabet and let string< do the work.
// Time O(sum of word lengths), Space O(sum of word lengths) for the copies.
//
// Worth knowing because it deletes the bug rather than fixing it: std::string's operator< already
// implements lexicographic order including the prefix rule, so once the letters are relabelled by
// their rank there is nothing left to get wrong. The same trick is how you sort by an arbitrary
// alphabet in general (relabel, then use the stock comparator).
//
// is_sorted, not is_sorted with a strict check: duplicate words are allowed and non-decreasing is
// what "sorted lexicographically" means here.
class SolutionRemap {
public:
    bool isAlienSorted(vector<string>& words, string order) {
        char to[26];
        for (int i = 0; i < 26; ++i) to[order[i] - 'a'] = (char)('a' + i);
        vector<string> t = words;
        for (string& s : t)
            for (char& c : s) c = to[c - 'a'];
        return is_sorted(t.begin(), t.end());
    }
};

#ifndef LEETCODE_SUBMIT
// ===== WRONG on purpose: compares only the overlapping prefix and calls an all-equal prefix sorted.
// Passes samples 1 and 2; sample 3 is the separating input.
class SolutionNoPrefixRule {
public:
    bool isAlienSorted(vector<string>& words, string order) {
        int rank[26];
        for (int i = 0; i < 26; ++i) rank[order[i] - 'a'] = i;
        for (size_t w = 1; w < words.size(); ++w) {
            const string& a = words[w - 1];
            const string& b = words[w];
            size_t m = min(a.size(), b.size());
            for (size_t i = 0; i < m; ++i) {
                if (rank[a[i] - 'a'] > rank[b[i] - 'a']) return false;
                if (rank[a[i] - 'a'] < rank[b[i] - 'a']) break;
            }
            // falls through when the whole overlap matched: no length check
        }
        return true;
    }
};

static const string ABC = "abcdefghijklmnopqrstuvwxyz";

static void check(vector<string> words, const string& order, bool want) {
    assert(Solution().isAlienSorted(words, order) == want);
    assert(SolutionRemap().isAlienSorted(words, order) == want);
}

int main() {
    check({"hello", "leetcode"}, "hlabcdefgijkmnopqrstuvwxyz", true);              // sample 1
    check({"word", "world", "row"}, "worldabcefghijkmnpqstuvxyz", false);          // sample 2
    check({"apple", "app"}, ABC, false);                                           // sample 3: prefix rule

    check({"app", "apple"}, ABC, true);          // the same pair the right way round
    check({"app", "app"}, ABC, true);            // identical words: non-decreasing, so sorted
    check({"kuvp", "q"}, ABC, true);             // differs at index 0, no prefix involved
    check({"zzz"}, ABC, true);                   // one word: nothing to compare, vacuously sorted
    check({"a", "b", "c"}, ABC, true);           // trivially sorted under the identity order
    check({"a", "b", "c"}, "zyxwvutsrqponmlkjihgfedcba", false);   // ... and reversed under a reversed order
    check({"c", "b", "a"}, "zyxwvutsrqponmlkjihgfedcba", true);    // sorted only because of `order`

    // the failing pair is in the middle: the scan must not stop at the first OK pair
    check({"apple", "app", "banana"}, ABC, false);
    // every adjacent pair is fine, so the list is sorted; no need to compare apple with banana
    check({"ant", "ants", "bee"}, ABC, true);
    // prefix rule under a NON-identity order, so it cannot be passing by accident of the alphabet
    check({"zebra", "zeb"}, "zyxwvutsrqponmlkjihgfedcba", false);
    check({"zeb", "zebra"}, "zyxwvutsrqponmlkjihgfedcba", true);

    {   // the separating case is sample 3 itself, asserted so the prefix rule cannot get dropped
        vector<string> s3{"apple", "app"};
        assert(SolutionNoPrefixRule().isAlienSorted(s3, ABC) == true);              // WRONG, want false
        vector<string> s1{"hello", "leetcode"};
        vector<string> s2{"word", "world", "row"};
        assert(SolutionNoPrefixRule().isAlienSorted(s1, "hlabcdefgijkmnopqrstuvwxyz") == true);   // passes
        assert(SolutionNoPrefixRule().isAlienSorted(s2, "worldabcefghijkmnpqstuvxyz") == false);  // passes
    }

    {   // stated maxima: 100 words of 20 characters each, sorted, differing only in the last char
        vector<string> words;
        for (int i = 0; i < 100; ++i) {
            string s(19, 'a');
            s += (char)('a' + i % 26);
            words.push_back(s);
        }
        sort(words.begin(), words.end());
        check(words, ABC, true);
        swap(words[50], words[99]);                 // one inversion, deep in the list
        check(words, ABC, false);
    }
    puts("verifying-an-alien-dictionary: ok");
}
#endif
