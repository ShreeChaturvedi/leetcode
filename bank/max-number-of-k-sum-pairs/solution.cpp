// max-number-of-k-sum-pairs | LC 1679 | Medium | https://leetcode.com/problems/max-number-of-k-sum-pairs/
// Approaches: 1) one-pass hash map O(n) time O(n) space  <- primary  2) sort + two pointers O(n log n) time O(1) space
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: one-pass hash map of unconsumed values. Time O(n), Space O(n). PRIMARY.
// Greedy is safe: pairing is a matching on the multiset, and every x can only ever pair with k-x, so
// the pairs partition into independent (x, k-x) groups. Within a group the count is fixed:
// min(cnt[x], cnt[k-x]), or cnt[x]/2 when 2x == k. The one-pass form gets the 2x == k case for free
// because a value is consumed the moment its partner shows up, so it can never be counted twice.
// nums[i] and k both reach 1e9, so k - num stays in int range; no overflow anywhere.
class Solution {
public:
    int maxOperations(vector<int>& nums, int k) {
        unordered_map<int, int> free;                 // value -> count still waiting for a partner
        free.reserve(nums.size() * 2);
        int ops = 0;
        for (int x : nums) {
            auto it = free.find(k - x);
            if (it != free.end() && it->second > 0) { // partner available: consume it
                if (--it->second == 0) free.erase(it);
                ++ops;
            } else {
                ++free[x];
            }
        }
        return ops;
    }
};

// ===== Approach 2: sort, then two pointers. Time O(n log n), Space O(1) extra.
// nums[l] + nums[r] <= 2e9 < INT_MAX so the sum does not overflow int, but long long costs nothing.
class SolutionTwoPtr {
public:
    int maxOperations(vector<int>& nums, int k) {
        sort(nums.begin(), nums.end());
        int l = 0, r = (int)nums.size() - 1, ops = 0;
        while (l < r) {
            long long s = (long long)nums[l] + nums[r];
            if (s == k) { ++ops; ++l; --r; }
            else if (s < k) ++l;
            else --r;
        }
        return ops;
    }
};

// ===== Approach 3: count table, per distinct value. Time O(n log n) (map) or O(n), Space O(n).
// The textbook form of the same argument, kept because it makes the 2x == k split explicit.
class SolutionCount {
public:
    int maxOperations(vector<int>& nums, int k) {
        unordered_map<int, int> cnt;
        for (int x : nums) ++cnt[x];
        int ops = 0;
        for (auto& [x, c] : cnt) {
            if (2LL * x == k) ops += c / 2;
            else if (x < k - x) {
                auto it = cnt.find(k - x);
                if (it != cnt.end()) ops += min(c, it->second);
            }
        }
        return ops;
    }
};

#ifndef LEETCODE_SUBMIT
static void checkAll(vector<int> nums, int k, int want) {
    vector<int> a = nums, b = nums, c = nums;
    assert(Solution().maxOperations(a, k) == want);
    assert(SolutionTwoPtr().maxOperations(b, k) == want);
    assert(SolutionCount().maxOperations(c, k) == want);
}

int main() {
    checkAll({1, 2, 3, 4}, 5, 2);                       // sample 1
    checkAll({3, 1, 3, 4, 3}, 6, 1);                    // sample 2: 2x == k, floor(3/2) = 1
    checkAll({1}, 2, 0);                                // n = 1, nothing to pair
    checkAll({1, 1}, 3, 0);                             // no pair sums to k
    checkAll({2, 2, 2, 2}, 4, 2);                       // all identical, 2x == k
    checkAll({1000000000, 1000000000}, 2000000000, 1);  // max values; the sum is 2e9, still < INT_MAX
    checkAll({1, 1, 1, 4, 4}, 5, 2);                    // lopsided counts: min(3, 2)
    checkAll({5, 5, 5}, 10, 1);                         // odd count of the self-pairing value

    // The samples already separate the two classic wrong answers, so no ...WRONG class is needed:
    //   - "sum min(cnt[x], cnt[k-x]) over every x" double counts each group: sample 1 gives 4, not 2.
    //   - the same sum without the 2x == k special case: sample 2 gives 3, not 1.

    // Stress at the stated limit: n = 1e5, every element pairs. Quadratic would not finish.
    {
        vector<int> big;
        big.reserve(100000);
        for (int i = 0; i < 50000; ++i) { big.push_back(i + 1); big.push_back(1000001 - (i + 1)); }
        checkAll(big, 1000001, 50000);
    }
    puts("max-number-of-k-sum-pairs: ok");
}
#endif
