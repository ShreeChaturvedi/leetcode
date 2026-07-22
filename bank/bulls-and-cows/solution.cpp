// bulls-and-cows | LC 299 | Medium | https://leetcode.com/problems/bulls-and-cows/
// Approaches: 1) two passes, bulls then min-overlap of the leftovers  2) one pass, two running
//             tallies of unmatched digits  <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: one pass, two tallies. Time O(n), Space O(1). PRIMARY.
// cs[d] counts secret digits seen so far that are still unmatched; cg[d] the same for guess.
// At each non-bull position the guess digit can pair with an earlier unmatched secret digit and
// the secret digit with an earlier unmatched guess digit, and each pairing consumes one of them.
// A digit is never counted twice because the pairing decrements the tally that produced it, which
// is the whole difficulty of the problem: cows are matched over the leftovers, not over the full
// strings. The pairing is order-independent, so counting cows greedily left to right is safe.
class Solution {
public:
    string getHint(string secret, string guess) {
        int bulls = 0, cows = 0;
        array<int, 10> cs{}, cg{};
        for (size_t i = 0; i < secret.size(); ++i) {
            int a = secret[i] - '0', b = guess[i] - '0';
            if (a == b) { ++bulls; continue; }
            if (cs[b] > 0) { ++cows; --cs[b]; } else ++cg[b];
            if (cg[a] > 0) { ++cows; --cg[a]; } else ++cs[a];
        }
        return to_string(bulls) + "A" + to_string(cows) + "B";
    }
};

// ===== Approach 1: count the bulls first, then overlap what is left. Time O(n), Space O(1).
// Kept because it is the statement read literally: strike out the bulls, then the cows are the
// size of the multiset intersection of the two remainders, digit by digit.
class SolutionTwoPass {
public:
    string getHint(string secret, string guess) {
        int bulls = 0;
        array<int, 10> cs{}, cg{};
        for (size_t i = 0; i < secret.size(); ++i) {
            if (secret[i] == guess[i]) { ++bulls; continue; }
            ++cs[secret[i] - '0'];
            ++cg[guess[i] - '0'];
        }
        int cows = 0;
        for (int d = 0; d < 10; ++d) cows += min(cs[d], cg[d]);
        return to_string(bulls) + "A" + to_string(cows) + "B";
    }
};

#ifndef LEETCODE_SUBMIT
// ===== WRONG on purpose: intersect the full frequency tables and forget that the bulls are
// already inside that intersection. Official sample 1 separates it on its own ("1807"/"7810" gives
// "1A4B" here against the correct "1A3B"), so no extra case has to be invented for it. Included
// because it is the shape almost everyone writes first.
class SolutionWrongDoubleCount {
public:
    string getHint(string secret, string guess) {
        int bulls = 0;
        array<int, 10> cs{}, cg{};
        for (size_t i = 0; i < secret.size(); ++i) {
            if (secret[i] == guess[i]) ++bulls;
            ++cs[secret[i] - '0'];
            ++cg[guess[i] - '0'];
        }
        int cows = 0;
        for (int d = 0; d < 10; ++d) cows += min(cs[d], cg[d]);   // the bug: bulls counted again
        return to_string(bulls) + "A" + to_string(cows) + "B";
    }
};

int main() {
    auto both = [](string s, string g) {
        string a = Solution().getHint(s, g);
        string b = SolutionTwoPass().getHint(s, g);
        assert(a == b);
        return a;
    };
    assert(both("1807", "7810") == "1A3B");    // sample 1
    assert(both("1123", "0111") == "1A1B");    // sample 2, the duplicate-digit case
    assert(both("1", "1") == "1A0B");          // shortest input, exact hit
    assert(both("1", "2") == "0A0B");          // shortest input, nothing in common
    assert(both("1234", "1234") == "4A0B");    // all bulls, no cows left over
    assert(both("1234", "4321") == "0A4B");    // a pure permutation, all cows
    assert(both("1111", "1111") == "4A0B");    // all identical, everything is a bull
    assert(both("1111", "1000") == "1A0B");    // three guess zeros with nothing to pair against
    assert(both("0000", "1111") == "0A0B");    // disjoint digit sets
    assert(both("11", "10") == "1A0B");        // the leftover secret 1 must not pair with the bull
    assert(both("011", "110") == "1A2B");
    {   // the double-counting version disagrees with the truth on sample 1 itself
        assert(SolutionWrongDoubleCount().getHint("1807", "7810") == "1A4B");
        assert(both("1807", "7810") == "1A3B");
    }
    {   // n at the stated limit, 1000 digits: 500 bulls and 500 digits rotated into cows
        string s(1000, '0'), g(1000, '0');
        for (int i = 0; i < 1000; ++i) {
            s[i] = char('0' + i % 10);
            g[i] = (i % 2 == 0) ? s[i] : char('0' + (i + 5) % 10);
        }
        string got = both(s, g);
        assert(got.substr(0, 4) == "500A");
    }
    {   // randomized cross-check of the one-pass tally against the two-pass count
        mt19937 rng(299);
        for (int t = 0; t < 3000; ++t) {
            int n = 1 + int(rng() % 8);
            string s, g;
            for (int i = 0; i < n; ++i) {
                s += char('0' + rng() % 4);            // small alphabet, so duplicates are dense
                g += char('0' + rng() % 4);
            }
            assert(Solution().getHint(s, g) == SolutionTwoPass().getHint(s, g));
        }
    }
    puts("bulls-and-cows: ok");
}
#endif
