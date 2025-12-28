// maximum-number-of-vowels-in-a-substring-of-given-length | LC 1456 | Medium | https://leetcode.com/problems/maximum-number-of-vowels-in-a-substring-of-given-length/
// Approaches: 1) recount every window O(n*k)  2) sliding window O(n)  <- primary
// n up to 1e5 and k up to n, so O(n*k) is 1e10 in the worst case. The window only changes at its
// two ends, so carry the count instead of recomputing it.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: sliding window of fixed size k. Time O(n), Space O(1). PRIMARY.
class Solution {
public:
    int maxVowels(string s, int k) {
        auto isVowel = [](char c) {
            return c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u';
        };
        int cur = 0;
        for (int i = 0; i < k; ++i) cur += isVowel(s[i]);
        int best = cur;
        for (int i = k; i < (int)s.size(); ++i) {
            cur += isVowel(s[i]) - isVowel(s[i - k]);
            best = max(best, cur);
            if (best == k) return k;  // cannot do better than a full window of vowels
        }
        return best;
    }
};

// ===== Approach 1: recount each window. Time O(n*k), Space O(1). Kept for the derivation.
class SolutionBrute {
public:
    int maxVowels(string s, int k) {
        auto isVowel = [](char c) {
            return c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u';
        };
        int best = 0;
        for (int i = 0; i + k <= (int)s.size(); ++i) {
            int cur = 0;
            for (int j = i; j < i + k; ++j) cur += isVowel(s[j]);
            best = max(best, cur);
        }
        return best;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    // the three samples
    assert(Solution().maxVowels("abciiidef", 3) == 3);
    assert(Solution().maxVowels("aeiou", 2) == 2);
    assert(Solution().maxVowels("leetcode", 3) == 2);

    // k == 1 and k == n, the two size extremes
    assert(Solution().maxVowels("b", 1) == 0);
    assert(Solution().maxVowels("a", 1) == 1);
    assert(Solution().maxVowels("aeiou", 5) == 5);

    // no vowels at all
    assert(Solution().maxVowels("bcdfghjklmnpqrstvwxyz", 4) == 0);

    // the best window is the last one, so an early-exit bug that forgets the tail shows up
    assert(Solution().maxVowels("bbbbaeiou", 5) == 5);

    // brute force agrees on random strings
    mt19937 rng(1456);
    for (int t = 0; t < 300; ++t) {
        int n = 1 + rng() % 30;
        string s;
        for (int i = 0; i < n; ++i) s += char('a' + rng() % 6);  // a-f: a and e are vowels
        int k = 1 + rng() % n;
        assert(Solution().maxVowels(s, k) == SolutionBrute().maxVowels(s, k));
    }

    // stress at the stated limit: 1e5 chars, k = n/2. O(n*k) would be 5e9 operations.
    // Checked against an independent prefix-sum reference rather than the brute force.
    {
        int n = 100000, k = 50000;
        string s(n, 'a');
        for (int i = 0; i < n; i += 3) s[i] = 'z';
        vector<int> pre(n + 1, 0);
        for (int i = 0; i < n; ++i) {
            char c = s[i];
            pre[i + 1] = pre[i] + (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u');
        }
        int ref = 0;
        for (int i = 0; i + k <= n; ++i) ref = max(ref, pre[i + k] - pre[i]);
        assert(Solution().maxVowels(s, k) == ref);
    }

    puts("maximum-number-of-vowels-in-a-substring-of-given-length: ok");
}
#endif
