// weighted-word-mapping | LC 3838 | Easy | https://leetcode.com/problems/weighted-word-mapping/
// Approaches: 1) sum, mod 26, map through reverse alphabet  <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: direct simulation. Time O(total length of words), Space O(1) extra. PRIMARY.
// The only thing to get right is the mapping direction: it is reverse alphabetical, 0 -> 'z' and
// 25 -> 'a', so the character is 'z' - (weight % 26), not 'a' + (weight % 26).
// No overflow guard is needed: words[i].length() <= 10 and weights[i] <= 100, so a word's weight
// is at most 1000 and int is plenty.
class Solution {
public:
    string mapWordWeights(vector<string>& words, vector<int>& weights) {
        string out;
        out.reserve(words.size());
        for (const string& w : words) {
            int sum = 0;
            for (char c : w) sum += weights[c - 'a'];
            out.push_back(static_cast<char>('z' - sum % 26));
        }
        return out;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    {   // sample 1
        vector<string> w{"abcd", "def", "xyz"};
        vector<int> wt{5, 3, 12, 14, 1, 2, 3, 2, 10, 6, 6, 9, 7, 8, 7, 10, 8, 9, 6, 9, 9, 8, 3, 7, 7, 2};
        assert(Solution().mapWordWeights(w, wt) == "rij");
    }
    {   // sample 2: every weight 1, single-letter words
        vector<string> w{"a", "b", "c"};
        vector<int> wt(26, 1);
        assert(Solution().mapWordWeights(w, wt) == "yyy");
    }
    {   // sample 3: one word
        vector<string> w{"abcd"};
        vector<int> wt{7, 5, 3, 4, 3, 5, 4, 9, 4, 2, 2, 7, 10, 2, 5, 10, 6, 1, 2, 2, 4, 1, 3, 4, 4, 5};
        assert(Solution().mapWordWeights(w, wt) == "g");
    }
    {   // weight exactly divisible by 26 -> residue 0 -> 'z'. The case an 'a' + r mapping gets wrong.
        vector<string> w{"aa"};             // 13 + 13 = 26, 26 % 26 == 0
        vector<int> wt(26, 1);
        wt[0] = 13;
        assert(Solution().mapWordWeights(w, wt) == "z");
    }
    {   // maximum single-word weight: 10 letters at weight 100 = 1000, 1000 % 26 == 12 -> 'n'
        vector<string> w{"zzzzzzzzzz"};
        vector<int> wt(26, 100);
        assert(Solution().mapWordWeights(w, wt) == string(1, char('z' - 12)));
    }
    {   // full-size input: 100 words, result length must match
        vector<string> w(100, "abcdefghij");
        vector<int> wt(26, 100);
        assert(Solution().mapWordWeights(w, wt).size() == 100);
    }
    puts("weighted-word-mapping: ok");
}
#endif
