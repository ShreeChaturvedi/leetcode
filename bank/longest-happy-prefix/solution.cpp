// longest-happy-prefix | LC 1392 | Hard | https://leetcode.com/problems/longest-happy-prefix/
// Approaches: 1) KMP failure function, answer is pi[n-1] O(n) <- primary
// Constraints: 1 <= n <= 1e5, lowercase only. "Excluding itself" means the border must be proper.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: KMP prefix function. Time O(n), Space O(n). PRIMARY.
// pi[i] = length of the longest PROPER border of the prefix s[0..i] (a border is a string that is both
// a proper prefix and a proper suffix of it). The whole point: s[0..n-1] is the whole string, so
// pi[n-1] is by definition the longest proper prefix of s that is also a suffix of s, which is the
// answer verbatim. No scan over pi, no comparison of candidates, just the last cell.
// The inner while is the standard fallback: if s[i] cannot extend the border of length k, the next
// candidate border length is pi[k-1], because every border of a border is itself a border. Total work
// is amortized O(n) since k rises by at most 1 per step and the while only lowers it.
class Solution {
public:
    string longestPrefix(string s) {
        int n = s.size();
        vector<int> pi(n, 0);
        for (int i = 1; i < n; ++i) {
            int k = pi[i - 1];
            while (k > 0 && s[i] != s[k]) k = pi[k - 1];
            if (s[i] == s[k]) ++k;
            pi[i] = k;
        }
        return s.substr(0, pi[n - 1]);
    }
};
