// find-original-array-from-doubled-array | LC 2007 | Medium | https://leetcode.com/problems/find-original-array-from-doubled-array/
// Approaches: 1) counting sort over the 0..10^5 value range, greedy ascending, O(n + V)  <- primary
//             2) sort + hash counts, same greedy without assuming a bounded range, O(n log n)
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: bucket the values, then match smallest-first. Time O(n + V), Space O(V). PRIMARY.
// The greedy is forced by one observation: the smallest remaining value cannot be anybody's double,
// because its half would be smaller and would still be there. So it must be an original, and it must
// consume one copy of twice itself. Repeat and the whole array unwinds in one ascending pass.
//
// Values are 0..10^5, so a count array replaces sorting entirely. Processing x ascending, everything
// below x has already been cleared, so whatever count remains at x is all originals and needs that
// many copies of 2x sitting in the bucket above.
//
// Zero is the case that breaks most solutions. 2*0 == 0, so a zero is its own double and the rule
// "consume cnt[x] copies of 2x" would consume cnt[0] copies of cnt[0] from itself, which either
// double-counts or underflows. Zeros pair up among themselves: an even count is required and it
// yields half that many zeros in the answer. An odd count of zeros is unsolvable, which is what makes
// [6,3,0,1] return [] even though 3 and 6 pair fine.
//
// Odd length is rejected up front: original is exactly half of changed, so the length must be even.
class Solution {
public:
    vector<int> findOriginalArray(vector<int>& changed) {
        const int MAXV = 100000;                               // stated: 0 <= changed[i] <= 10^5
        int n = changed.size();
        if (n % 2 != 0) return {};                             // [1] and every other odd length

        vector<int> cnt(MAXV + 1, 0);
        for (int v : changed) ++cnt[v];

        vector<int> original;
        original.reserve(n / 2);

        if (cnt[0] % 2 != 0) return {};                        // zeros only pair with other zeros
        original.insert(original.end(), cnt[0] / 2, 0);
        cnt[0] = 0;

        for (int x = 1; x <= MAXV; ++x) {
            if (cnt[x] == 0) continue;
            if (2LL * x > MAXV) return {};                     // its double could not be in range at all
            if (cnt[2 * x] < cnt[x]) return {};                // not enough doubles to pair with
            cnt[2 * x] -= cnt[x];
            original.insert(original.end(), cnt[x], x);
            cnt[x] = 0;
        }
        return original;
    }
};

// ===== Approach 2: sort, then a hash count with one-at-a-time matching. Time O(n log n), Space O(n).
// Kept because it does not lean on the 10^5 cap, so it is what you write when the values are
// unbounded or negative, and because the zero case handles itself here: taking x out of the map
// BEFORE asking for 2x means a zero consumes one of the remaining zeros rather than itself.
class SolutionSort {
public:
    vector<int> findOriginalArray(vector<int>& changed) {
        int n = changed.size();
        if (n % 2 != 0) return {};
        vector<int> sorted = changed;
        sort(sorted.begin(), sorted.end());
        unordered_map<long long, int> cnt;
        for (int v : sorted) ++cnt[v];
        vector<int> original;
        for (int x : sorted) {
            if (cnt[x] == 0) continue;                         // already spent as somebody's double
            --cnt[x];                                          // spend x itself first: this is what makes
            long long twice = 2LL * x;                         // a zero pair with a DIFFERENT zero
            auto it = cnt.find(twice);
            if (it == cnt.end() || it->second == 0) return {};
            --it->second;
            original.push_back(x);
        }
        return original;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> changed, vector<int> want) {
    sort(want.begin(), want.end());                            // the answer may come back in any order
    for (auto solve : {+[](vector<int>& c) { return Solution().findOriginalArray(c); },
                       +[](vector<int>& c) { return SolutionSort().findOriginalArray(c); }}) {
        vector<int> copy = changed, got = solve(copy);
        sort(got.begin(), got.end());
        assert(got == want);
    }
}
int main() {
    check({1, 3, 4, 2, 6, 8}, {1, 3, 4});          // sample 1
    check({6, 3, 0, 1}, {});                       // sample 2: 3/6 pair, but a lone 0 kills it
    check({1}, {});                                // sample 3: odd length
    check({0, 0}, {0});                            // the smallest zero case
    check({0}, {});                                // one zero, odd length
    check({0, 0, 0}, {});                          // three zeros, odd length
    check({0, 0, 0, 0}, {0, 0});                   // four zeros
    check({0, 0, 1, 2}, {0, 1});                   // zeros alongside a real pair
    check({0, 1}, {});                             // 0 has no partner and 1 has no 2
    check({2, 1, 2, 4, 2, 4}, {1, 2, 2});          // a value that is both an original and a double
    check({1, 2, 2, 4}, {1, 2});                   // chain 1 -> 2 -> 4, must not match 1 with 4
    check({4, 4, 8, 8}, {4, 4});                   // duplicates on both sides
    check({2, 4, 8, 16}, {2, 8});                  // 2->4 and 8->16, not 2->4->8->16
    check({1, 1, 2, 2}, {1, 1});                   // two identical originals
    check({3, 6, 6, 12}, {3, 6});                  // 6 is a double once and an original once
    check({100000, 50000}, {50000});               // the largest legal value, reached as a double
    check({100000, 100000}, {});                   // 200000 is out of range, so 10^5 cannot be original
    check({1, 1}, {});                             // needs a 2, has none
    check({5, 10, 10, 20}, {5, 10});
    {   // stress at the stated limit: 10^5 elements. Pairs (x, 2x) for x = 1..25000, shuffled.
        vector<int> changed;
        for (int x = 1; x <= 25000; ++x) { changed.push_back(x); changed.push_back(2 * x); }
        for (int x = 1; x <= 25000; ++x) { changed.push_back(x); changed.push_back(2 * x); }
        assert(changed.size() == 100000);
        mt19937 rng(20260727);
        shuffle(changed.begin(), changed.end(), rng);
        vector<int> got = Solution().findOriginalArray(changed);
        sort(got.begin(), got.end());
        vector<int> want;
        for (int x = 1; x <= 25000; ++x) { want.push_back(x); want.push_back(x); }
        sort(want.begin(), want.end());
        assert(got == want);
        changed.push_back(7);                                  // odd length now
        changed.push_back(9);                                  // 9's double 18 is already spoken for
        assert(Solution().findOriginalArray(changed).empty());
    }
    {   // randomized: build a real doubled array, shuffle, and confirm both approaches rebuild
        // something that doubles back to the same multiset. Then perturb one element and confirm
        // both reject or agree.
        mt19937 rng(424242);
        for (int t = 0; t < 3000; ++t) {
            int k = 1 + rng() % 6;
            vector<int> orig, changed;
            for (int i = 0; i < k; ++i) {
                int v = rng() % 5;                             // small range so zeros and chains collide
                orig.push_back(v);
                changed.push_back(v);
                changed.push_back(2 * v);
            }
            shuffle(changed.begin(), changed.end(), rng);
            vector<int> got = Solution().findOriginalArray(changed);
            assert(got.size() == orig.size());                 // a valid input must always be solved
            vector<int> rebuilt;
            for (int v : got) { rebuilt.push_back(v); rebuilt.push_back(2 * v); }
            sort(rebuilt.begin(), rebuilt.end());
            vector<int> ref = changed;
            sort(ref.begin(), ref.end());
            assert(rebuilt == ref);

            vector<int> broken = changed;                      // perturb: both must agree on the verdict
            broken[rng() % broken.size()] = 1 + rng() % 9;
            vector<int> a = Solution().findOriginalArray(broken);
            vector<int> b = SolutionSort().findOriginalArray(broken);
            sort(a.begin(), a.end());
            sort(b.begin(), b.end());
            assert(a == b);
        }
    }
    puts("find-original-array-from-doubled-array: ok");
}
#endif
