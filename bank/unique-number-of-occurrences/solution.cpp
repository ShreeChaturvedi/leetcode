// unique-number-of-occurrences | LC 1207 | Easy | https://leetcode.com/problems/unique-number-of-occurrences/
// Approaches: 1) hash map of counts + set of counts  2) fixed 2001-slot tally, no hashing  <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: array tally over the stated value range. Time O(n + V), Space O(V). PRIMARY.
// arr[i] is in [-1000, 1000], so shift by 1000 and count into a flat array; then a second flat
// array marks which counts have been seen, since a count is in [1, n] and n <= 1000.
// Two things worth stating: only nonzero counts participate (a value that never appears has no
// occurrence count to collide with), and the answer is about the multiset of counts, not the
// values, so the shift is only a convenience.
class Solution {
public:
    bool uniqueOccurrences(vector<int>& arr) {
        array<int, 2001> cnt{};
        for (int x : arr) ++cnt[x + 1000];
        vector<char> seen(arr.size() + 1, 0);
        for (int c : cnt) {
            if (c == 0) continue;
            if (seen[c]) return false;
            seen[c] = 1;
        }
        return true;
    }
};

// ===== Approach 1: hash map plus hash set. Time O(n), Space O(n). Kept because it is the version
// that does not depend on the value range, so it is the one to reach for when arr[i] is unbounded.
class SolutionHash {
public:
    bool uniqueOccurrences(vector<int>& arr) {
        unordered_map<int, int> cnt;
        for (int x : arr) ++cnt[x];
        unordered_set<int> seen;
        for (auto& [_, c] : cnt)
            if (!seen.insert(c).second) return false;
        return true;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    auto both = [](vector<int> a) {
        vector<int> b = a;
        bool x = Solution().uniqueOccurrences(a);
        bool y = SolutionHash().uniqueOccurrences(b);
        assert(x == y);
        return x;
    };
    assert(both({1, 2, 2, 1, 1, 3}) == true);                    // sample 1
    assert(both({1, 2}) == false);                               // sample 2: two values, one each
    assert(both({-3, 0, 1, -3, 1, 1, 1, -3, 10, 0}) == true);    // sample 3: negatives
    assert(both({5}) == true);                                   // single element, n at the low bound
    assert(both({7, 7, 7, 7}) == true);                          // all same: one count, trivially unique
    assert(both({-1000, 1000}) == false);                        // both value bounds, counts collide
    assert(both({-1000, -1000, 1000}) == true);                  // both value bounds, counts differ
    {   // n at the stated limit, 1000 elements: counts 1..44 (sum 990) plus one value seen 10 times.
        // 10 is already used by the 10-count run, so this must be false.
        vector<int> a;
        for (int v = 1; v <= 44; ++v)
            for (int i = 0; i < v; ++i) a.push_back(v);
        for (int i = 0; i < 10; ++i) a.push_back(-1);
        assert(a.size() == 1000);
        assert(both(a) == false);
    }
    {   // same construction minus the collision: counts 1..44 only, all distinct
        vector<int> a;
        for (int v = 1; v <= 44; ++v)
            for (int i = 0; i < v; ++i) a.push_back(v);
        assert(both(a) == true);
    }
    puts("unique-number-of-occurrences: ok");
}
#endif
