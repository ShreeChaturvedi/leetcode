// find-words-that-can-be-formed-by-characters | LC 1160 | Easy | https://leetcode.com/problems/find-words-that-can-be-formed-by-characters/
// Approaches: 1) 26-slot frequency table for chars, compare per word, O(total chars)  <- primary
//             2) set containment instead of multiset containment, the wrong one that passes
//                both samples
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: count chars once, check each word against a copy. Time O(|chars| + sum|words[i]|),
// Space O(26). PRIMARY.
// Two things the statement pins down and the naive versions drop:
//   * Containment is on multisets, not sets. "aa" needs two a's; one a in chars is not enough.
//   * "each character can only be used once for each word" resets the budget between words. The
//     count of chars is never consumed, so word i cannot starve word i+1. Consuming it instead
//     fails sample 1: "cat" would eat the only t and then "hat" would be rejected, giving 3
//     instead of 6.
// Counting the word into its own table beats decrementing a scratch copy of the chars table only
// in that it needs no undo on early exit; both are O(26) per word.
class Solution {
public:
    int countCharacters(vector<string>& words, string chars) {
        array<int, 26> have{};
        for (char c : chars) ++have[c - 'a'];
        int total = 0;
        for (const string &w : words) {
            array<int, 26> need{};
            for (char c : w) ++need[c - 'a'];
            bool ok = true;
            for (int i = 0; i < 26 && ok; ++i) ok = need[i] <= have[i];
            if (ok) total += (int)w.size();
        }
        return total;
    }
};

// ===== WRONG: set containment. Asks only whether every letter of the word appears in chars,
// ignoring how many times. Kept because it passes both official samples:
//   ["cat","bt","hat","tree"], "atach"  -> b and r are missing outright, so it still returns 6.
//   ["hello","world","leetcode"], "welldonehoneyr" -> c is missing, so it still returns 10.
// Neither sample has a word that needs a letter more times than chars supplies, which is the only
// thing that separates the two. ["aa"] with chars "ab" does: 0 versus 2.
class SolutionWrong {
public:
    int countCharacters(vector<string>& words, string chars) {
        array<bool, 26> have{};
        for (char c : chars) have[c - 'a'] = true;
        int total = 0;
        for (const string &w : words) {
            bool ok = true;
            for (char c : w) if (!have[c - 'a']) { ok = false; break; }
            if (ok) total += (int)w.size();
        }
        return total;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    { vector<string> w{"cat","bt","hat","tree"}; assert(Solution().countCharacters(w, "atach") == 6); }
    { vector<string> w{"hello","world","leetcode"};
      assert(Solution().countCharacters(w, "welldonehoneyr") == 10); }

    // the separating case for set containment: the letter is present but not often enough
    { vector<string> w{"aa"};
      assert(Solution().countCharacters(w, "ab") == 0);
      assert(SolutionWrong().countCharacters(w, "ab") == 2); }
    // and the wrong version really does pass both samples, which is why the case above is needed
    { vector<string> s1{"cat","bt","hat","tree"}, s2{"hello","world","leetcode"};
      assert(SolutionWrong().countCharacters(s1, "atach") == 6);
      assert(SolutionWrong().countCharacters(s2, "welldonehoneyr") == 10); }

    // exact multiplicity is enough, one short is not
    { vector<string> w{"aaa"}; assert(Solution().countCharacters(w, "aaa") == 3);
                               assert(Solution().countCharacters(w, "aa") == 0); }
    // budget resets per word: three words each need the full supply
    { vector<string> w{"ab","ab","ab"}; assert(Solution().countCharacters(w, "ab") == 6); }
    // the same word twice counts twice
    { vector<string> w{"cat","cat"}; assert(Solution().countCharacters(w, "atach") == 6); }
    // nothing forms
    { vector<string> w{"zz","yy"}; assert(Solution().countCharacters(w, "abc") == 0); }
    // everything forms, with letters left over
    { vector<string> w{"a","b","ab"}; assert(Solution().countCharacters(w, "aabbcc") == 4); }
    // a word longer than chars can never form, and must not read past the table
    { vector<string> w{"abcdef"}; assert(Solution().countCharacters(w, "ab") == 0); }
    // both alphabet ends
    { vector<string> w{"az","za","zz"}; assert(Solution().countCharacters(w, "az") == 4); }

    // stated limits: 1000 words of length 100, chars of length 100. Only the all-'a' words form,
    // and the run must stay linear in the total character count.
    { vector<string> w;
      for (int i = 0; i < 1000; ++i) w.push_back(string(100, (i % 4 == 0) ? 'a' : 'b'));
      assert(Solution().countCharacters(w, string(100, 'a')) == 250 * 100); }

    // brute force cross-check: strike each word's letters out of a mutable copy of chars
    { mt19937 rng(1160);
      for (int t = 0; t < 300; ++t) {
          int n = 1 + rng() % 6;
          vector<string> w(n);
          for (string &s : w) { int L = 1 + rng() % 5; s.resize(L);
                                for (char &c : s) c = 'a' + rng() % 4; }
          string chars(1 + rng() % 6, 'a');
          for (char &c : chars) c = 'a' + rng() % 4;
          int want = 0;
          for (const string &s : w) {
              string pool = chars; bool ok = true;
              for (char c : s) { size_t p = pool.find(c);
                                 if (p == string::npos) { ok = false; break; }
                                 pool.erase(p, 1); }
              if (ok) want += (int)s.size();
          }
          assert(Solution().countCharacters(w, chars) == want);
      } }

    puts("find-words-that-can-be-formed-by-characters: ok");
}
#endif
