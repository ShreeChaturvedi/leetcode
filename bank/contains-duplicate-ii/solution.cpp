// contains-duplicate-ii | LC 219 | Easy | https://leetcode.com/problems/contains-duplicate-ii/
// Approaches: 1) brute, check every pair within k  2) hash map value -> last index  <- primary
//             3) sliding window of a hash set holding the last k values
// C++ only: the dict/set versions in Python are line-for-line the same.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: hash map value -> most recent index. Time O(n), Space O(n). PRIMARY.
// Only the LAST index of a value matters: if the nearest earlier copy is out of range, an even
// earlier one is too. So overwrite rather than keep a list.
class Solution {
public:
    bool containsNearbyDuplicate(vector<int>& nums, int k) {
        unordered_map<int, int> last;                       // value -> last index seen
        for (int i = 0; i < (int)nums.size(); ++i) {
            auto it = last.find(nums[i]);
            if (it != last.end() && i - it->second <= k) return true;
            last[nums[i]] = i;
        }
        return false;
    }
};

// ===== Approach 3: sliding window set. Time O(n), Space O(min(n, k)).
// Holds exactly the previous k values, so a duplicate found is automatically within range.
// Worth it when k is small and n is huge: the map version stores all n distinct values.
class SolutionWindow {
public:
    bool containsNearbyDuplicate(vector<int>& nums, int k) {
        unordered_set<int> win;
        for (int i = 0; i < (int)nums.size(); ++i) {
            if (i > k) win.erase(nums[i - k - 1]);           // evict what fell out of the window
            if (!win.insert(nums[i]).second) return true;    // insert failed => already in window
        }
        return false;
    }
};

// ===== Approach 1: brute force. Time O(n*k), Space O(1). TLEs at n = k = 10^5, kept for the derivation.
class SolutionBrute {
public:
    bool containsNearbyDuplicate(vector<int>& nums, int k) {
        int n = nums.size();
        for (int i = 0; i < n; ++i)
            for (int j = i + 1; j < n && j - i <= k; ++j)
                if (nums[i] == nums[j]) return true;
        return false;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> nums, int k, bool want) {
    assert(Solution().containsNearbyDuplicate(nums, k) == want);
    assert(SolutionWindow().containsNearbyDuplicate(nums, k) == want);
    assert(SolutionBrute().containsNearbyDuplicate(nums, k) == want);
}
int main() {
    check({1, 2, 3, 1}, 3, true);                            // sample 1: exactly at distance k
    check({1, 0, 1, 1}, 1, true);                            // sample 2: adjacent duplicates
    check({1, 2, 3, 1, 2, 3}, 2, false);                     // sample 3: duplicates exist but too far
    check({1, 2, 3, 1}, 2, false);                           // one short of reaching
    check({1, 1}, 0, false);                                 // k = 0: distinct indices can never be 0 apart
    check({1}, 5, false);                                    // single element, nothing to pair with
    check({99}, 0, false);
    check({1, 2, 3, 1, 1}, 1, true);                         // the far copy fails, a later near copy wins
    {                                                        // large: 10^5 distinct values, no duplicate
        vector<int> a(100000);
        iota(a.begin(), a.end(), 0);
        assert(!Solution().containsNearbyDuplicate(a, 100000));
        assert(!SolutionWindow().containsNearbyDuplicate(a, 100000));
    }
    {                                                        // large: duplicate only at the far end
        vector<int> a(100000);
        iota(a.begin(), a.end(), 0);
        a.back() = a[99998];
        assert(Solution().containsNearbyDuplicate(a, 1));
        assert(SolutionWindow().containsNearbyDuplicate(a, 1));
    }
    puts("contains-duplicate-ii: ok");
}
#endif
