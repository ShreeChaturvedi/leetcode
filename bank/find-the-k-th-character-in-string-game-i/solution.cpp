// find-the-k-th-character-in-string-game-i | LC 3304 | Easy | https://leetcode.com/problems/find-the-k-th-character-in-string-game-i/
// Approaches: 1) popcount(k-1) O(1)  <- primary  2) halving recursion O(log k)  3) simulate O(k)
// Constraints: 1 <= k <= 500. After t operations word has length 2^t, so 9 operations (length 512)
// already cover every legal k.
//
// The structure: word_{t+1} = word_t ++ shift1(word_t). So position k in the second half is
// position k - 2^(t-1) in the first half, plus one letter. Peel one bit of k-1 per halving and
// the answer is 'a' plus the number of 1 bits in k-1. The most 1 bits any k-1 <= 499 can have is
// 8 (k = 256, k-1 = 0b11111111), so the answer never runs past 'i' and the alphabet never wraps.
// (Game II, LC 3307, allows k up to 10^14 and does wrap, so there the +1 is taken mod 26.)
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: popcount. Time O(1), Space O(1). PRIMARY.
// 1-indexed k becomes 0-indexed k-1; each set bit of the 0-indexed position is one "I was in the
// shifted half at this level", i.e. one increment of the letter.
class Solution {
public:
    char kthCharacter(int k) {
        return char('a' + __builtin_popcount((unsigned)(k - 1)));
    }
};

// ===== Approach 2: halving recursion. Time O(log k), Space O(log k) stack.
// The derivation the popcount collapses. Find the smallest power of two >= k; if k is in the
// second half, answer = kthCharacter(k - half) + 1.
class SolutionRecursive {
public:
    char kthCharacter(int k) {
        if (k == 1) return 'a';
        int half = 1;
        while (half * 2 < k) half *= 2;       // largest power of two < k, i.e. the split point
        return char(kthCharacter(k - half) + 1);
    }
};

// ===== Approach 3: simulate the operation. Time O(k), Space O(k).
// What the hint suggests, and the ground truth the other two are checked against. Doubles the
// string until it is long enough: at most 512 characters here.
class SolutionSimulate {
public:
    char kthCharacter(int k) {
        string word = "a";
        while ((int)word.size() < k) {
            string next = word;
            for (char& c : next) c = char(c == 'z' ? 'a' : c + 1);   // wrap is unreachable at k<=500
            word += next;
        }
        return word[k - 1];
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    assert(Solution().kthCharacter(5) == 'b');       // sample 1: word = "abbcbccd", 5th is 'b'
    assert(Solution().kthCharacter(10) == 'c');      // sample 2
    assert(Solution().kthCharacter(1) == 'a');       // k at the lower bound, before any operation
    assert(Solution().kthCharacter(2) == 'b');       // first character produced by an operation
    assert(Solution().kthCharacter(4) == 'c');       // k = 2^2: popcount(3) = 2, two increments
    assert(Solution().kthCharacter(8) == 'd');       // k = 2^3: 7 = 0b111, three increments
    assert(Solution().kthCharacter(500) == 'h');     // k at the upper bound, popcount(499) = 7
    assert(Solution().kthCharacter(256) == 'i');     // 255 = 0b11111111, the most increments possible here

    // "abbcbccd" is the string after three operations; check the whole prefix character by
    // character rather than trusting two spot samples.
    const string prefix = "abbcbccd";
    for (int k = 1; k <= (int)prefix.size(); ++k) assert(Solution().kthCharacter(k) == prefix[k - 1]);

    // Every legal k, all three approaches against each other. The simulation is the definition,
    // so this pins the popcount identity over the whole input domain rather than sampling it.
    for (int k = 1; k <= 500; ++k) {
        char want = SolutionSimulate().kthCharacter(k);
        assert(Solution().kthCharacter(k) == want);
        assert(SolutionRecursive().kthCharacter(k) == want);
        assert(want >= 'a' && want <= 'i');          // no alphabet wrap in this problem's range
    }
    puts("find-the-k-th-character-in-string-game-i: ok");
}
#endif
