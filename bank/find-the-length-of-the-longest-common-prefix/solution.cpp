// find-the-length-of-the-longest-common-prefix | LC 3043 | Medium | https://leetcode.com/problems/find-the-length-of-the-longest-common-prefix/
// Approaches: 1) hash set of every numeric prefix of arr1, probe with arr2's prefixes  <- primary
//             2) explicit 10-ary trie over the digits, same complexity, more allocation
//             3) brute force over all pairs, O(n*m*9), only for the tests
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: prefix hash set. Time O((n+m)*D), Space O(n*D) with D <= 9. PRIMARY.
// arr1[i] <= 1e8, so every number has at most 9 digits and therefore at most 9 prefixes. A prefix
// of an integer is just repeated division by 10, so no strings are needed anywhere: 5655359 / 10
// = 565535, / 10 = 56553, and so on. Insert all 9n prefixes of arr1 into a hash set, then for each
// y in arr2 walk y down by /10 and stop at the first prefix that is in the set. That first hit is
// y's longest prefix shared with anything in arr1; the answer is the max over y of its digit count.
//
// Counting the digits with log10 invites floating point trouble; count them by dividing instead.
class Solution {
public:
    int longestCommonPrefix(vector<int>& arr1, vector<int>& arr2) {
        unordered_set<int> prefixes;
        prefixes.reserve(arr1.size() * 9 * 2);
        for (int x : arr1)
            for (int p = x; p > 0; p /= 10) prefixes.insert(p);

        int best = 0;
        for (int y : arr2) {
            for (int p = y; p > 0; p /= 10) {
                if (prefixes.count(p)) {              // longest prefix of y that arr1 also has
                    int len = 0;
                    for (int q = p; q > 0; q /= 10) ++len;
                    best = max(best, len);
                    break;                            // shorter prefixes of y cannot beat this one
                }
            }
        }
        return best;
    }
};

// ===== Approach 2: digit trie. Time O((n+m)*D), Space O(n*D). Same shape as approach 1 with the
// hash replaced by an explicit 10-way tree. Worth keeping because it is what the "Trie" tag wants
// and because walking arr2 top-down here reads more naturally than the /10 probe above: you follow
// the digits from the most significant end and stop the moment a child is missing.
class SolutionTrie {
    struct Node { int child[10]; Node() { fill(begin(child), end(child), -1); } };
    vector<Node> pool;

    static vector<int> digits(int x) {
        vector<int> d;
        for (; x > 0; x /= 10) d.push_back(x % 10);
        reverse(d.begin(), d.end());
        return d;
    }

public:
    int longestCommonPrefix(vector<int>& arr1, vector<int>& arr2) {
        pool.assign(1, Node());                       // node 0 is the root
        for (int x : arr1) {
            int cur = 0;
            for (int d : digits(x)) {
                if (pool[cur].child[d] == -1) {
                    pool.push_back(Node());
                    pool[cur].child[d] = (int)pool.size() - 1;
                }
                cur = pool[cur].child[d];
            }
        }
        int best = 0;
        for (int y : arr2) {
            int cur = 0, len = 0;
            for (int d : digits(y)) {
                if (pool[cur].child[d] == -1) break;
                cur = pool[cur].child[d];
                ++len;
            }
            best = max(best, len);
        }
        return best;
    }
};

// ===== Approach 3: every pair, compare digit by digit. Time O(n*m*9), Space O(1). 5e4 * 5e4 pairs
// is 2.5e9 comparisons, far past the limit. Kept only as the oracle the tests check against.
class SolutionBrute {
    static int common(int a, int b) {
        string x = to_string(a), y = to_string(b);
        int i = 0;
        while (i < (int)x.size() && i < (int)y.size() && x[i] == y[i]) ++i;
        return i;
    }
public:
    int longestCommonPrefix(vector<int>& arr1, vector<int>& arr2) {
        int best = 0;
        for (int a : arr1) for (int b : arr2) best = max(best, common(a, b));
        return best;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    {   // sample 1
        vector<int> a{1, 10, 100}, b{1000};
        assert(Solution().longestCommonPrefix(a, b) == 3);
        assert(SolutionTrie().longestCommonPrefix(a, b) == 3);
        assert(SolutionBrute().longestCommonPrefix(a, b) == 3);
    }
    {   // sample 2: no shared leading digit anywhere
        vector<int> a{1, 2, 3}, b{4, 4, 4};
        assert(Solution().longestCommonPrefix(a, b) == 0);
        assert(SolutionTrie().longestCommonPrefix(a, b) == 0);
    }
    {   // single element each, identical: the whole number is the prefix
        vector<int> a{100000000}, b{100000000};       // 1e8, the stated max, 9 digits
        assert(Solution().longestCommonPrefix(a, b) == 9);
        assert(SolutionTrie().longestCommonPrefix(a, b) == 9);
    }
    {   // a prefix relation that is NOT a suffix or substring relation
        vector<int> a{5655359}, b{56554};
        assert(Solution().longestCommonPrefix(a, b) == 4);   // 5655
        assert(SolutionTrie().longestCommonPrefix(a, b) == 4);
    }
    {   // the trap in "stop at the first hit": for y = 1234, prefix 12 is in the set but 123 is
        // not, so scanning y downward from the full number is what finds the longest, not upward.
        vector<int> a{12, 9999}, b{1234};
        assert(Solution().longestCommonPrefix(a, b) == 2);
        assert(SolutionTrie().longestCommonPrefix(a, b) == 2);
    }
    {   // prefixes only match across arrays, never within one; 11 and 111 share 2 but both are in a
        vector<int> a{11, 111}, b{9};
        assert(Solution().longestCommonPrefix(a, b) == 0);
        assert(SolutionTrie().longestCommonPrefix(a, b) == 0);
    }
    {   // all-same input on both sides
        vector<int> a(1000, 7654321), b(1000, 7654321);
        assert(Solution().longestCommonPrefix(a, b) == 7);
        assert(SolutionTrie().longestCommonPrefix(a, b) == 7);
    }
    {   // randomized cross-check against the brute force on small arrays
        mt19937 rng(20260726);
        for (int t = 0; t < 300; ++t) {
            uniform_int_distribution<int> sz(1, 8), val(1, 3000);
            vector<int> a(sz(rng)), b(sz(rng));
            for (int& x : a) x = val(rng);
            for (int& x : b) x = val(rng);
            int want = SolutionBrute().longestCommonPrefix(a, b);
            assert(Solution().longestCommonPrefix(a, b) == want);
            assert(SolutionTrie().longestCommonPrefix(a, b) == want);
        }
    }
    {   // stress at the stated limits: 5e4 + 5e4 values up to 1e8. The brute force would be 2.5e9
        // pair comparisons here; both fast versions are ~9*(n+m).
        const int n = 50000;
        mt19937 rng(7);
        uniform_int_distribution<int> val(1, 100000000);
        vector<int> a(n), b(n);
        for (int& x : a) x = val(rng);
        for (int& x : b) x = val(rng);
        a[0] = 123456789 / 10;                        // 12345678, plant a known 8-digit answer
        b[0] = 12345678;
        int got = Solution().longestCommonPrefix(a, b);
        assert(got >= 8);
        assert(got == SolutionTrie().longestCommonPrefix(a, b));
    }
    puts("find-the-length-of-the-longest-common-prefix: ok");
}
#endif
