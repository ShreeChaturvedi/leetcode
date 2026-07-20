// total-appeal-of-a-string | LC 2262 | Hard | https://leetcode.com/problems/total-appeal-of-a-string/
// Approaches: 1) per-position contribution O(n)  <- primary  2) rolling per-index sum O(n)  3) brute O(n^2)
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: contribution of each position. Time O(n), Space O(1). PRIMARY.
// Flip the sum around. Instead of "for each substring, count its distinct letters", ask "for each
// (letter, occurrence) pair, how many substrings does it get counted in?". A letter contributes 1 to
// a substring's appeal exactly once, so charge it to its FIRST occurrence inside that substring.
// Position i is the first occurrence of s[i] in substring s[l..r] iff
//   last[s[i]] < l <= i   and   i <= r <= n-1,
// where last[s[i]] is the previous index of the same letter (-1 if none). That is
//   (i - last) choices of l  times  (n - i) choices of r.
// Summing over i counts every (substring, distinct letter) pair exactly once, so it is the answer.
//
// OVERFLOW: (i - last) and (n - i) are both up to 1e5, so their product reaches 1e10. Multiplying as
// int wraps. The cast has to happen BEFORE the multiply, not on the accumulator.
class Solution {
public:
    long long appealSum(string s) {
        int n = s.size();
        long long total = 0;
        vector<int> last(26, -1);
        for (int i = 0; i < n; ++i) {
            int c = s[i] - 'a';
            total += (long long)(i - last[c]) * (n - i);   // cast before the multiply
            last[c] = i;
        }
        return total;
    }
};

// ===== Approach 2: rolling sum over substrings ending at i. Time O(n), Space O(1).
// cur = total appeal of all substrings ending at index i. Going from i-1 to i, every substring
// s[l..i-1] gains s[i] unless it already contained it, i.e. unless l <= last[s[i]]. The number of
// starts l with last[s[i]] < l <= i is (i - last[s[i]]), so cur += i - last[s[i]]. Answer = sum of cur.
// Same arithmetic, read along the other axis. This is the shape LeetCode's own hints describe, and it
// is the one to reach for when the problem is streaming and n is not known up front.
class SolutionRolling {
public:
    long long appealSum(string s) {
        int n = s.size();
        long long cur = 0, total = 0;
        vector<int> last(26, -1);
        for (int i = 0; i < n; ++i) {
            int c = s[i] - 'a';
            cur += i - last[c];
            last[c] = i;
            total += cur;
        }
        return total;
    }
};

// ===== Approach 3: brute force over all substrings. Time O(n^2), Space O(1). Reference only.
// n <= 1e5 makes this 5e9 substrings on the judge, so it exists purely to validate the O(n) formulas
// on small inputs. Uses a 26-bit mask + popcount so the inner loop is O(1) per extension.
class SolutionBrute {
public:
    long long appealSum(string s) {
        int n = s.size();
        long long total = 0;
        for (int l = 0; l < n; ++l) {
            int mask = 0;
            for (int r = l; r < n; ++r) {
                mask |= 1 << (s[r] - 'a');
                total += __builtin_popcount(mask);
            }
        }
        return total;
    }
};

// ===== WRONG: the same formula in int arithmetic. Passes every sample, wraps on real input.
// Both samples are 4-5 characters long, where (i-last)*(n-i) never exceeds 25, so nothing catches
// this until n grows past ~46341. Kept to be asserted against, not used.
class SolutionWrongInt {
public:
    long long appealSum(string s) {
        int n = s.size();
        long long total = 0;
        vector<int> last(26, -1);
        for (int i = 0; i < n; ++i) {
            int c = s[i] - 'a';
            int contrib = (i - last[c]) * (n - i);   // int * int, overflows
            total += contrib;
            last[c] = i;
        }
        return total;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    // Sample 1.
    assert(Solution().appealSum("abbca") == 28);
    // Sample 2.
    assert(Solution().appealSum("code") == 20);

    // Single character: one substring, appeal 1.
    assert(Solution().appealSum("a") == 1);
    // All the same letter: every substring has appeal 1, so the answer is n(n+1)/2.
    assert(Solution().appealSum("aaaaa") == 15);
    // All distinct: substring s[l..r] has appeal r-l+1, so the answer is sum over lengths
    // L of L*(n-L+1) = 1*4 + 2*3 + 3*2 + 4*1 = 20, matching "code".
    assert(Solution().appealSum("abcd") == 20);

    // The three implementations must agree on every string of length <= 8 over a 3-letter alphabet.
    for (int len = 1; len <= 8; ++len) {
        long long total = 1;
        for (int i = 0; i < len; ++i) total *= 3;
        for (long long p = 0; p < total; ++p) {
            long long q = p;
            string t;
            for (int i = 0; i < len; ++i) { t += char('a' + q % 3); q /= 3; }
            long long a = Solution().appealSum(t);
            assert(a == SolutionRolling().appealSum(t));
            assert(a == SolutionBrute().appealSum(t));
        }
    }

    // Random longer strings over a 4-letter alphabet, checked against brute force.
    {
        mt19937 rng(2262);
        for (int t = 0; t < 200; ++t) {
            int len = 1 + rng() % 60;
            string t2;
            for (int i = 0; i < len; ++i) t2 += char('a' + rng() % 4);
            assert(Solution().appealSum(t2) == SolutionBrute().appealSum(t2));
            assert(Solution().appealSum(t2) == SolutionRolling().appealSum(t2));
        }
    }

    // WRONG-class separator: one lone 'a' in the middle of 1e5 b's. At that index the contribution is
    // 50001 * 50000 = 2500050000, past INT_MAX (2147483647), so the int version wraps negative while
    // the correct one does not. Both samples are far too short to expose this.
    {
        int half = 50000;
        string s(half, 'b');
        s += 'a';
        s += string(half - 1, 'b');
        assert((int)s.size() == 100000);
        long long good = Solution().appealSum(s);
        assert(good == SolutionRolling().appealSum(s));
        assert(SolutionWrongInt().appealSum(s) != good);
        // The int version really does pass both official samples, which is what makes it dangerous.
        assert(SolutionWrongInt().appealSum("abbca") == 28);
        assert(SolutionWrongInt().appealSum("code") == 20);
    }

    // Stress at the stated limit: n = 1e5 cycling through all 26 letters. O(n^2) would not finish.
    {
        string s;
        s.reserve(100000);
        for (int i = 0; i < 100000; ++i) s += char('a' + i % 26);
        long long got = Solution().appealSum(s);
        assert(got == SolutionRolling().appealSum(s));
        // Every position past the 25th has last = i-26, so its contribution is 26*(n-i); positions
        // 0..25 have last = -1 and contribute (i+1)*(n-i). Compute that closed form independently.
        long long n = 100000, want = 0;
        for (long long i = 0; i < 26; ++i) want += (i + 1) * (n - i);
        for (long long i = 26; i < n; ++i) want += 26 * (n - i);
        assert(got == want);
        assert(got > 2147483647LL);   // confirms the answer itself does not fit in an int
    }

    puts("total-appeal-of-a-string: ok");
}
#endif
