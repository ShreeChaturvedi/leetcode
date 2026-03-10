// jewels-and-stones | LC 771 | Easy | https://leetcode.com/problems/jewels-and-stones/
// Approaches: 1) nested scan O(|j|*|s|)  2) 128-slot lookup table, O(|j|+|s|)  <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: membership table over the byte value. Time O(|jewels| + |stones|), Space O(1).
// Letters are case sensitive, so 'a' and 'A' are separate types; indexing by the raw char handles
// that for free instead of folding case. A bitset over the 52 letters would work too, but a plain
// bool[128] is the same thing without the mapping arithmetic. jewels has unique characters, so no
// stone is counted twice.
class Solution {
public:
    int numJewelsInStones(string jewels, string stones) {
        bool isJewel[128] = {false};
        for (unsigned char c : jewels) isJewel[c] = true;
        int count = 0;
        for (unsigned char c : stones) count += isJewel[c];
        return count;
    }
};

// ===== Approach 1: for each stone scan all of jewels. Time O(|jewels| * |stones|), Space O(1).
// At 50 by 50 this is 2500 comparisons and passes fine; it is here because the table version is
// just this loop with the inner search precomputed.
class SolutionBrute {
public:
    int numJewelsInStones(string jewels, string stones) {
        int count = 0;
        for (char s : stones)
            for (char j : jewels)
                if (s == j) { ++count; break; }
        return count;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(const string& jewels, const string& stones, int want) {
    assert(Solution().numJewelsInStones(jewels, stones) == want);
    assert(SolutionBrute().numJewelsInStones(jewels, stones) == want);
}
int main() {
    check("aA", "aAAbbbb", 3);                        // sample 1
    check("z", "ZZ", 0);                              // sample 2: case sensitivity is the whole point
    check("a", "a", 1);                               // shortest possible input
    check("a", "bbbb", 0);                            // no stone is a jewel
    check("abcdefghijklmnopqrstuvwxyz", "abcXYZ", 3); // partial overlap, uppercase excluded
    {                                                 // every stone is a jewel, both limits at 50
        string jewels = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXY";  // 51 unique
        jewels.resize(50);
        string stones(50, 'q');
        check(jewels, stones, 50);
    }
    {                                                 // all 52 letters once each, jewels = lowercase
        string all;
        for (char c = 'a'; c <= 'z'; ++c) all += c;
        string lower = all;
        for (char c = 'A'; c <= 'Z'; ++c) all += c;
        check(lower, all, 26);
    }
    puts("jewels-and-stones: ok");
}
#endif
