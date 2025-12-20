// maximum-number-of-balloons | LC 1189 | Easy | https://leetcode.com/problems/maximum-number-of-balloons/
// Approaches: 1) generic target multiset (this is LC 2287)  2) count the five letters, one pass  <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: frequency count. Time O(n), Space O(1). PRIMARY.
// "balloon" needs b a l l o o n, so l and o are needed twice per copy. The answer is the
// bottleneck letter: min(b, a, l/2, o/2, n) with integer division, since half an l is useless.
// Letters outside "balon" never constrain anything, so they are ignored.
class Solution {
public:
    int maxNumberOfBalloons(string text) {
        int cnt[26] = {0};
        for (char c : text) ++cnt[c - 'a'];
        return min({cnt['b' - 'a'], cnt['a' - 'a'], cnt['l' - 'a'] / 2,
                    cnt['o' - 'a'] / 2, cnt['n' - 'a']});
    }
};

// ===== Approach 1: the same thing for an arbitrary target. Time O(n + m), Space O(1).
// Kept because the statement says this problem is LC 2287 with target fixed to "balloon":
// count the target's own letters, then take min over them of have[c] / need[c].
class SolutionGeneric {
public:
    int rearrangeCharacters(const string& s, const string& target) {
        int have[26] = {0}, need[26] = {0};
        for (char c : s) ++have[c - 'a'];
        for (char c : target) ++need[c - 'a'];
        int best = INT_MAX;
        for (int i = 0; i < 26; ++i)
            if (need[i]) best = min(best, have[i] / need[i]);
        return best == INT_MAX ? 0 : best;
    }
    int maxNumberOfBalloons(string text) { return rearrangeCharacters(text, "balloon"); }
};

#ifndef LEETCODE_SUBMIT
int main() {
    {   // the three samples
        assert(Solution().maxNumberOfBalloons("nlaebolko") == 1);
        assert(Solution().maxNumberOfBalloons("loonbalxballpoon") == 2);
        assert(Solution().maxNumberOfBalloons("leetcode") == 0);
        assert(SolutionGeneric().maxNumberOfBalloons("loonbalxballpoon") == 2);
    }
    {   // length 1, the stated minimum, and a letter that is not in "balon" at all
        assert(Solution().maxNumberOfBalloons("b") == 0);
        assert(Solution().maxNumberOfBalloons("z") == 0);
    }
    {   // odd counts of the doubled letters: one spare l and one spare o buy nothing
        assert(Solution().maxNumberOfBalloons("balloon") == 1);
        assert(Solution().maxNumberOfBalloons("balllooon") == 1);
        assert(Solution().maxNumberOfBalloons("ballloooon") == 1);   // 3 l -> floor(3/2) = 1
        assert(Solution().maxNumberOfBalloons("balllloooon") == 1);  // 4 l and 4 o, but only 1 b
    }
    {   // every letter present in bulk except n, which is the bottleneck
        string s(1000, 'b');
        s += string(1000, 'a') + string(1000, 'l') + string(1000, 'o') + "n";
        assert(Solution().maxNumberOfBalloons(s) == 1);
        assert(SolutionGeneric().maxNumberOfBalloons(s) == 1);
    }
    {   // n at the stated limit: 10^4 chars, "balloon" repeated
        string s;
        for (int i = 0; i < 10000 / 7; ++i) s += "balloon";
        assert((int)s.size() <= 10000);
        assert(Solution().maxNumberOfBalloons(s) == 10000 / 7);
        assert(SolutionGeneric().maxNumberOfBalloons(s) == 10000 / 7);
    }
    {   // the two must agree on random lowercase input
        mt19937 rng(1189);
        for (int t = 0; t < 500; ++t) {
            string s;
            int n = 1 + (int)(rng() % 40);
            for (int i = 0; i < n; ++i) s += "balon"[rng() % 5];
            assert(Solution().maxNumberOfBalloons(s) == SolutionGeneric().maxNumberOfBalloons(s));
        }
    }
    puts("maximum-number-of-balloons: ok");
}
#endif
