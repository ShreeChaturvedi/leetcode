// largest-palindromic-number | LC 2384 | Medium | https://leetcode.com/problems/largest-palindromic-number/
// Approaches: 1) digit counts, greedy half from 9 down, then the middle  <- primary
//             2) the same greedy that refuses to use 0 pairs anywhere, kept as the counterexample
//
// Ordering rule for numbers written as strings without leading zeros: longer beats shorter, and among
// equal lengths it is plain lexicographic. So maximize LENGTH first, then push big digits leftmost.
// Both goals happen to point the same way, which is why the greedy works:
//   - Every digit except the single optional middle one has to appear an even number of times, so
//     digit d contributes floor(cnt[d] / 2) mirrored pairs. Taking every available pair maximizes
//     length, and taking them in order 9, 8, ..., 0 puts the largest digits closest to the ends.
//   - The middle is free: after the pairs are taken each count is 0 or 1, and the largest digit with
//     a leftover goes in the middle. It adds one character, so it is never worth skipping.
//
// The zero rule is the whole difficulty. A leading zero is illegal, so a 0 pair may only be taken
// once the half is already non-empty; once some larger digit anchors the front, interior zeros are
// fine ("10001"). Since 0 is the last digit considered, "half is still empty when we reach 0" is
// exactly the illegal case, and breaking there is enough.
//
// If the half is empty at the end (no digit occurs twice, or only zeros do), the answer is a single
// character: the largest digit present. That covers "00009" -> "9" and, importantly, "0000" -> "0",
// which is legal because a bare 0 has no leading zero to speak of.
//
// The tempting wrong simplification is "never pair zeros, they cause leading zeros". Both official
// samples agree with it (sample 1 has no zeros at all, sample 2's zeros are unusable anyway), so this
// one needs an invented separating input: "11000", where the answer is "10001" and the shortcut gives
// "101". SolutionNoZeroPairsWRONG below is asserted on it.
//
// |num| up to 10^5, so the counting pass is O(n) and the build is O(n); nothing here sorts.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: counts + greedy. Time O(n + 10), Space O(n) for the answer. PRIMARY.
class Solution {
public:
    string largestPalindromic(string num) {
        array<int, 10> cnt{};
        for (char c : num) ++cnt[c - '0'];

        string half;
        half.reserve(num.size() / 2 + 1);
        for (int d = 9; d >= 0; --d) {
            if (d == 0 && half.empty()) break;         // a leading zero would be the only content
            int pairs = cnt[d] / 2;
            half.append(pairs, char('0' + d));
            cnt[d] -= 2 * pairs;                       // leaves 0 or 1
        }

        string mid;
        for (int d = 9; d >= 0; --d)
            if (cnt[d] > 0) { mid = string(1, char('0' + d)); break; }

        if (half.empty()) return mid;                  // single digit; "0" when nothing else is left
        return half + mid + string(half.rbegin(), half.rend());
    }
};

// ===== WRONG: skips zero pairs unconditionally instead of only while the half is empty.
// Separated by "11000" (correct "10001", this gives "101"), not by either sample.
class SolutionNoZeroPairsWRONG {
public:
    string largestPalindromic(string num) {
        array<int, 10> cnt{};
        for (char c : num) ++cnt[c - '0'];
        string half;
        for (int d = 9; d >= 1; --d) {
            int pairs = cnt[d] / 2;
            half.append(pairs, char('0' + d));
            cnt[d] -= 2 * pairs;
        }
        string mid;
        for (int d = 9; d >= 0; --d)
            if (cnt[d] > 0) { mid = string(1, char('0' + d)); break; }
        if (half.empty()) return mid;
        return half + mid + string(half.rbegin(), half.rend());
    }
};

#ifndef LEETCODE_SUBMIT
// Brute force for short inputs: every subset of positions, every arrangement, keep the best legal
// palindrome. Exponential, only used up to length 6.
static bool better(const string& a, const string& b) {          // is a a larger number than b
    if (a.size() != b.size()) return a.size() > b.size();
    return a > b;
}
static string brute(const string& num) {
    int n = num.size();
    string best;
    for (int mask = 1; mask < (1 << n); ++mask) {
        string s;
        for (int i = 0; i < n; ++i)
            if (mask >> i & 1) s += num[i];
        sort(s.begin(), s.end());
        do {
            if (s.size() > 1 && s[0] == '0') continue;          // leading zero
            if (!equal(s.begin(), s.begin() + s.size() / 2, s.rbegin())) continue;
            if (best.empty() || better(s, best)) best = s;
        } while (next_permutation(s.begin(), s.end()));
    }
    return best;
}
static void check(const string& num, const string& want) {
    assert(Solution().largestPalindromic(num) == want);
}
int main() {
    check("444947137", "7449447");   // sample 1
    check("00009", "9");             // sample 2

    // Refusing every zero pair. Both samples agree with the correct version...
    for (string s : {string("444947137"), string("00009")})
        assert(SolutionNoZeroPairsWRONG().largestPalindromic(s) == Solution().largestPalindromic(s));
    // ...and "11000" is the input that separates them.
    assert(Solution().largestPalindromic("11000") == "10001");
    assert(SolutionNoZeroPairsWRONG().largestPalindromic("11000") == "101");

    check("0", "0");                 // n = 1, the stated minimum
    check("9", "9");
    check("0000", "0");              // only zeros: "0", not "00" and not the empty string
    check("10", "1");                // the 0 is unusable, no pair to anchor the front
    check("100", "1");               // one 0 pair exists but there is nothing to put in front of it
    check("1001", "1001");           // even length, zeros safely interior
    check("11000", "10001");         // odd length, a 0 in the middle as well
    check("999999", "999999");       // all pairs, no middle digit
    check("99999", "99999");         // odd count of one digit, the spare becomes the middle
    check("21120", "21012");         // the leftover 0 is still the best available middle
    check("21121", "21112");         // middle must be the largest leftover, not the smallest
    check("2211", "2112");           // no middle at all, two pairs
    check("6009", "9");              // the 0 pair is unusable and 6, 9 are singletons

    {   // exhaustive against the brute force over every digit string of length <= 5 drawn from
        // {0, 1, 2, 9}: covers leading zeros, ties, singletons and the middle-digit choice
        const string alpha = "0129";
        string s;
        function<void(int)> rec = [&](int len) {
            if ((int)s.size() == len) {
                if (!s.empty()) assert(Solution().largestPalindromic(s) == brute(s));
                return;
            }
            for (char c : alpha) { s += c; rec(len); s.pop_back(); }
        };
        for (int len = 1; len <= 5; ++len) rec(len);
    }
    {   // randomized against the brute force over all ten digits, length up to 6
        mt19937 rng(2384);
        for (int t = 0; t < 300; ++t) {
            int n = 1 + rng() % 6;
            string s;
            for (int i = 0; i < n; ++i) s += char('0' + rng() % 10);
            assert(Solution().largestPalindromic(s) == brute(s));
        }
    }
    {   // 10^5 digits, the stated limit: two 7s and 99998 zeros. The 7 pair anchors both ends, which
        // makes all 49999 zero pairs usable, so the whole input is consumed.
        int n = 100000;
        string s(n, '0');
        s[0] = s[1] = '7';
        string got = Solution().largestPalindromic(s);
        assert(got == "7" + string(49999, '0') + string(49999, '0') + "7");
        assert((int)got.size() == n);
    }
    {   // same digits but only one 7: it cannot be mirrored, and a 0 cannot lead, so the answer
        // collapses to the single digit "7" even though 99999 zeros are sitting there
        string s(100000, '0');
        s[0] = '7';
        assert(Solution().largestPalindromic(s) == "7");
    }
    {   // 10^5 digits, uniformly random: check the answer really is a palindrome, has no leading
        // zero, and uses no more of each digit than the input holds
        mt19937 rng(23840);
        int n = 100000;
        string s;
        for (int i = 0; i < n; ++i) s += char('0' + rng() % 10);
        string got = Solution().largestPalindromic(s);
        assert(!got.empty());
        assert(got.size() == 1 || got[0] != '0');
        assert(equal(got.begin(), got.begin() + got.size() / 2, got.rbegin()));
        array<int, 10> have{}, used{};
        for (char c : s) ++have[c - '0'];
        for (char c : got) ++used[c - '0'];
        for (int d = 0; d < 10; ++d) assert(used[d] <= have[d]);
    }
    puts("largest-palindromic-number: ok");
}
#endif
