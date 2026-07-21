// find-words-containing-character | LC 2942 | Easy | https://leetcode.com/problems/find-words-containing-character/
// Approaches: 1) scan each word for x, push the index, O(total chars)  <- primary
// One approach only. There is no derivation to keep: any correct version is this scan, and a
// brute force would be the same loop written longer.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: linear scan. Time O(sum of |words[i]|), Space O(1) beyond the output. PRIMARY.
// find returns string::npos when absent, and the comparison must be against npos, not against 0.
// `find(x) != 0` reads as "contains x" until a word starts with x, and sample 2 ("abc" with x='a')
// is exactly that word, so the samples separate that bug already.
// The result may be in any order; building it in increasing index order is the free choice.
class Solution {
public:
    vector<int> findWordsContaining(vector<string>& words, char x) {
        vector<int> res;
        for (int i = 0; i < (int)words.size(); ++i)
            if (words[i].find(x) != string::npos) res.push_back(i);
        return res;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    { vector<string> w{"leet","code"};
      assert((Solution().findWordsContaining(w, 'e') == vector<int>{0,1})); }
    { vector<string> w{"abc","bcd","aaaa","cbc"};
      assert((Solution().findWordsContaining(w, 'a') == vector<int>{0,2})); }
    { vector<string> w{"abc","bcd","aaaa","cbc"};
      assert(Solution().findWordsContaining(w, 'z').empty()); }

    // x only at position 0, the case that separates `find(x) != 0` from `find(x) != npos`
    { vector<string> w{"abc"}; assert((Solution().findWordsContaining(w, 'a') == vector<int>{0})); }
    // x only at the last position
    { vector<string> w{"cba"}; assert((Solution().findWordsContaining(w, 'a') == vector<int>{0})); }
    // single word, single character, both hit and miss
    { vector<string> w{"a"}; assert((Solution().findWordsContaining(w, 'a') == vector<int>{0}));
                             assert(Solution().findWordsContaining(w, 'b').empty()); }
    // repeats inside one word count once, not once per occurrence
    { vector<string> w{"aaaa"}; assert((Solution().findWordsContaining(w, 'a') == vector<int>{0})); }
    // every word matches
    { vector<string> w{"ab","ba","aa"};
      assert((Solution().findWordsContaining(w, 'a') == vector<int>{0,1,2})); }
    // only the last word matches, so an early return or a `break` bug shows up
    { vector<string> w{"bb","bb","bb","ab"};
      assert((Solution().findWordsContaining(w, 'a') == vector<int>{3})); }

    // both stated limits at once: 50 words of 50 characters, alternating match and miss
    { vector<string> w;
      for (int i = 0; i < 50; ++i) w.push_back(string(50, (i % 2) ? 'q' : 'r'));
      vector<int> got = Solution().findWordsContaining(w, 'q');
      assert(got.size() == 25);
      for (int i = 0; i < 25; ++i) assert(got[i] == 2 * i + 1); }

    puts("find-words-containing-character: ok");
}
#endif
