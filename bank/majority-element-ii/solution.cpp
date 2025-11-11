// majority-element-ii | LC 229 | Medium | https://leetcode.com/problems/majority-element-ii/
// Approaches: 1) hash map count  2) Boyer-Moore for two candidates, O(1) space  <- primary
// At most two values can occur more than n/3 times, which is the whole reason the O(1)-space
// generalization of Boyer-Moore works: track exactly k-1 = 2 candidates.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: Boyer-Moore majority vote, k = 3. Time O(n), Space O(1). PRIMARY.
// Two traps: (a) the "match an existing candidate" checks must come BEFORE the "fill an empty
// slot" checks, or a repeated value fills both slots; (b) the candidates are only candidates,
// so a second pass must recount them. cand1 != cand2 is guaranteed by (a).
class Solution {
public:
    vector<int> majorityElement(vector<int>& nums) {
        int cand1 = 0, cand2 = 1, cnt1 = 0, cnt2 = 0;      // distinct sentinels
        for (int v : nums) {
            if (cnt1 > 0 && v == cand1)      ++cnt1;
            else if (cnt2 > 0 && v == cand2) ++cnt2;
            else if (cnt1 == 0)              { cand1 = v; cnt1 = 1; }
            else if (cnt2 == 0)              { cand2 = v; cnt2 = 1; }
            else                             { --cnt1; --cnt2; }   // cancel a triple
        }
        cnt1 = cnt2 = 0;
        for (int v : nums) { if (v == cand1) ++cnt1; else if (v == cand2) ++cnt2; }
        vector<int> out;
        int n = (int)nums.size();
        if (cnt1 * 3 > n) out.push_back(cand1);
        if (cnt2 * 3 > n) out.push_back(cand2);
        return out;
    }
};

// ===== Approach 1: count everything in a hash map. Time O(n), Space O(n).
// Kept because it is the obvious answer and the follow-up ("O(1) space") is what makes the
// problem interesting; this is the baseline the vote algorithm replaces.
class SolutionCount {
public:
    vector<int> majorityElement(vector<int>& nums) {
        unordered_map<int, int> freq;
        for (int v : nums) ++freq[v];
        vector<int> out;
        for (auto& [v, c] : freq) if (c * 3 > (int)nums.size()) out.push_back(v);
        return out;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> nums, vector<int> want) {
    sort(want.begin(), want.end());                    // the judge accepts any order
    for (auto* name : {"vote", "count"}) {
        vector<int> a = nums;
        vector<int> got = string(name) == "vote" ? Solution().majorityElement(a)
                                                 : SolutionCount().majorityElement(a);
        sort(got.begin(), got.end());
        assert(got == want);
    }
}
int main() {
    check({3, 2, 3}, {3});                             // sample 1
    check({1}, {1});                                   // sample 2
    check({1, 2}, {1, 2});                             // sample 3: both qualify at n = 2
    check({1, 1, 1, 3, 3, 2, 2, 2}, {1, 2});           // two winners, 3 is exactly n/3 and loses
    check({1, 2, 3, 4, 5, 6}, {});                     // nothing exceeds n/3
    check({2, 2}, {2});                                // all same
    check({0, 0, 0}, {0});                             // 0 as a value, vs. the sentinel candidates
    check({INT_MIN, INT_MIN, INT_MAX}, {INT_MIN});     // value bounds; cnt*3 is the only product
    check({8, 8, 7, 7, 7}, {7, 8});                    // 8 occurs 2 of 5 > 5/3
    {                                                  // large: 5e4 (the stated max n), two winners
        vector<int> a;
        for (int i = 0; i < 20000; ++i) { a.push_back(11); a.push_back(22); }
        for (int i = 0; i < 10000; ++i) a.push_back(i);
        vector<int> want{11, 22};
        auto got = Solution().majorityElement(a);
        sort(got.begin(), got.end());
        assert(got == want);
    }
    puts("majority-element-ii: ok");
}
#endif
