// fruit-into-baskets | LC 904 | Medium | https://leetcode.com/problems/fruit-into-baskets/
// Approaches: 1) brute force from every start  2) sliding window, at most 2 distinct  <- primary
// The story is a disguise: "two baskets, pick from a contiguous run" is exactly "longest subarray
// with at most 2 distinct values". Constraints: 1 <= n <= 10^5, 0 <= fruits[i] < n.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: sliding window with counts. Time O(n), Space O(n). PRIMARY.
// Grow the right edge always; when the window holds 3 distinct types, advance left until one type
// drops to zero. Every index enters and leaves once, so the nested loop is still linear. The count
// array is safe because fruits[i] < fruits.length is a stated constraint (a hash map is the general
// answer when the values are unbounded).
class Solution {
public:
    int totalFruit(vector<int>& fruits) {
        int n = (int)fruits.size();
        vector<int> cnt(n, 0);
        int distinct = 0, left = 0, best = 0;
        for (int right = 0; right < n; ++right) {
            if (cnt[fruits[right]]++ == 0) ++distinct;
            while (distinct > 2) {
                if (--cnt[fruits[left]] == 0) --distinct;
                ++left;
            }
            best = max(best, right - left + 1);
        }
        return best;
    }
};

// ===== Approach 1: brute force. Time O(n^2), Space O(1). The derivation.
// From each start, walk right while the set of types stays at 2 or fewer. O(n^2) is 10^10 steps at
// the stated limit, which is what the window collapses.
class SolutionBrute {
public:
    int totalFruit(vector<int>& fruits) {
        int n = (int)fruits.size(), best = 0;
        for (int i = 0; i < n; ++i) {
            set<int> types;
            for (int j = i; j < n; ++j) {
                types.insert(fruits[j]);
                if ((int)types.size() > 2) break;
                best = max(best, j - i + 1);
            }
        }
        return best;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> fruits, int want) {
    assert(Solution().totalFruit(fruits) == want);
    assert(SolutionBrute().totalFruit(fruits) == want);
}
int main() {
    check({1, 2, 1}, 3);                              // sample 1: whole array
    check({0, 1, 2, 2}, 3);                           // sample 2: best window is not at the start
    check({1, 2, 3, 2, 2}, 4);                        // sample 3
    check({0}, 1);                                    // single tree
    check({0, 0, 0, 0}, 4);                           // all one type, never shrinks
    check({0, 1, 0, 1, 0, 1}, 6);                     // exactly two types, whole array
    check({3, 3, 3, 1, 2, 1, 1, 2, 3, 3, 4}, 5);      // best window is in the middle
    check({0, 1, 2, 3, 4, 5}, 2);                     // all distinct, answer is always 2
    check({1, 0, 1, 4, 1, 4, 1, 2, 3}, 5);            // the window has to give up a long prefix
    {                                                 // random cross-check against the brute force
        mt19937 rng(5);
        for (int t = 0; t < 500; ++t) {
            int n = 1 + rng() % 14;
            vector<int> f(n);
            for (int& x : f) x = rng() % n;
            auto a = f, b = f;
            assert(Solution().totalFruit(a) == SolutionBrute().totalFruit(b));
        }
    }
    {                                                 // 10^5 trees: O(n^2) would not finish
        int n = 100000;
        vector<int> f(n);
        mt19937 rng(9);
        for (int i = 0; i < n; ++i) f[i] = rng() % 3;  // 3 types keeps the windows short
        assert(Solution().totalFruit(f) > 0);
        vector<int> two(n);
        for (int i = 0; i < n; ++i) two[i] = i & 1;    // two types only: the whole array
        assert(Solution().totalFruit(two) == n);
    }
    puts("fruit-into-baskets: ok");
}
#endif
