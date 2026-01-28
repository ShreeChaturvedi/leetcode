// frequency-balance-subarray | LC 3960 | Medium | https://leetcode.com/problems/frequency-balance-subarray/
// Approaches: 1) rebuild the frequency table per subarray O(n^3)  2) fixed left end, extend right
//             while carrying a count-of-counts O(n^2 log n)  <- primary
//
// Read the predicate carefully; it collapses to something checkable in O(1) per step:
//   - one distinct value  -> always balanced, whatever its count is.
//   - two or more values  -> the multiset of frequencies must be exactly {f, 2f}. That is: there
//     are exactly TWO distinct frequency values and the larger is twice the smaller. "Both
//     frequencies occur" is what rules out the all-equal case, so [1,2] (frequencies {1}) is not
//     balanced even though every value trivially occurs f times.
// So the answer is never 0: a single element is always a valid subarray, and n >= 1.
//
// n <= 1000, so O(n^2) subarrays is only 1e6 and the count-of-counts is a std::map giving min and
// max frequency in O(1) after O(log) updates. Values reach 1e9, so compress them to 0..m-1 first
// and the frequency table becomes a plain vector instead of a hash map.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: fix the left end, extend right, carry freq + count-of-counts.
// Time O(n^2 log n), Space O(n). PRIMARY.
class Solution {
public:
    int getLength(vector<int>& nums) {
        int n = nums.size();
        vector<int> vals = nums;
        sort(vals.begin(), vals.end());
        vals.erase(unique(vals.begin(), vals.end()), vals.end());
        int m = vals.size();
        vector<int> id(n);
        for (int i = 0; i < n; ++i)
            id[i] = lower_bound(vals.begin(), vals.end(), nums[i]) - vals.begin();

        vector<int> freq(m, 0);
        map<int, int> cnt;  // frequency -> how many distinct values currently have it
        int best = 1;

        for (int i = 0; i < n; ++i) {
            if (n - i <= best) break;  // no subarray starting here can beat the current best
            cnt.clear();
            int distinctVals = 0;

            for (int j = i; j < n; ++j) {
                int v = id[j];
                int f = freq[v];
                if (f == 0) ++distinctVals;
                else if (--cnt[f] == 0) cnt.erase(f);
                freq[v] = f + 1;
                ++cnt[f + 1];

                bool ok;
                if (distinctVals == 1) ok = true;
                else if (cnt.size() == 2) ok = cnt.rbegin()->first == 2 * cnt.begin()->first;
                else ok = false;
                if (ok) best = max(best, j - i + 1);
            }
            // zero out exactly the entries this sweep touched, so the next one starts clean
            for (int j = i; j < n; ++j) freq[id[j]] = 0;
        }
        return best;
    }
};

// ===== Approach 1: rebuild the frequency table for every subarray. Time O(n^3), Space O(n).
// Kept as the literal transcription of the predicate, and as the cross-check in main().
class SolutionBrute {
public:
    int getLength(vector<int>& nums) {
        int n = nums.size(), best = 1;
        for (int i = 0; i < n; ++i) {
            for (int j = i; j < n; ++j) {
                unordered_map<int, int> freq;
                for (int k = i; k <= j; ++k) ++freq[nums[k]];
                if (balanced(freq)) best = max(best, j - i + 1);
            }
        }
        return best;
    }

private:
    static bool balanced(const unordered_map<int, int>& freq) {
        if (freq.size() == 1) return true;
        set<int> fs;
        for (auto& [v, c] : freq) fs.insert(c);
        if (fs.size() != 2) return false;
        return *fs.rbegin() == 2 * *fs.begin();
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    auto both = [](vector<int> nums) {
        auto a = nums, b = nums;
        int x = Solution().getLength(a);
        int y = SolutionBrute().getLength(b);
        assert(x == y);
        return x;
    };

    // the three samples
    assert(both({1, 2, 2, 1, 2, 3, 3, 3}) == 5);
    assert(both({5, 5, 5, 5}) == 4);
    assert(both({1, 2, 3, 4}) == 1);

    // single element
    assert(both({7}) == 1);

    // two distinct values with equal counts: frequencies are {1}, not {f, 2f}, so not balanced
    assert(both({1, 2}) == 1);
    // but a window of it can still be balanced: [1,2,1] has frequencies {2, 1}, so 4 elements
    // never work while 3 do
    assert(both({1, 2, 1, 2}) == 3);

    // the smallest genuine {f, 2f}: one value twice, another once
    assert(both({1, 1, 2}) == 3);
    assert(both({2, 1, 1}) == 3);

    // {1, 3} is not {f, 2f}: the whole array fails, the best is the 3-length prefix
    assert(both({1, 1, 1, 2}) == 3);

    // three values at frequencies {2, 2, 4}: f = 2 works, all six elements count
    assert(both({1, 1, 2, 2, 3, 3, 3, 3}) == 8);

    // large f: {3, 6}
    assert(both({1, 1, 1, 1, 1, 1, 2, 2, 2}) == 9);

    // all identical at the stated length limit
    {
        vector<int> same(1000, 42);
        assert(Solution().getLength(same) == 1000);
    }

    // values at the top of the stated range, so compression has to handle 1e9
    assert(both({1000000000, 1000000000, 999999999}) == 3);

    // randomized cross-check against the O(n^3) transcription of the predicate
    mt19937 rng(3960);
    for (int t = 0; t < 400; ++t) {
        int n = 1 + rng() % 14;
        int alphabet = 1 + rng() % 4;
        vector<int> a(n);
        for (int i = 0; i < n; ++i) a[i] = 1 + rng() % alphabet;
        both(a);
    }

    // stress at the stated limit: n = 1000. The O(n^3) brute force would be 1e9 here.
    {
        vector<int> a(1000);
        for (int i = 0; i < 1000; ++i) a[i] = 1 + (int)(rng() % 50);
        int got = Solution().getLength(a);
        assert(got >= 1 && got <= 1000);
    }

    puts("frequency-balance-subarray: ok");
}
#endif
