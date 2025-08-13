// concatenation-of-array | LC 1929 | Easy | https://leetcode.com/problems/concatenation-of-array/
// Approaches: 1) reserve 2n and append nums twice O(n)  <- primary
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: reserve then two appends. Time O(n), Space O(1) extra beyond the answer. PRIMARY.
// The single reserve is the whole point: without it push_back reallocates ~log(2n) times.
class Solution {
public:
    vector<int> getConcatenation(vector<int>& nums) {
        vector<int> ans;
        ans.reserve(nums.size() * 2);
        ans.insert(ans.end(), nums.begin(), nums.end());
        ans.insert(ans.end(), nums.begin(), nums.end());
        return ans;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    {                                                     // sample 1
        vector<int> a{1, 2, 1};
        assert((Solution().getConcatenation(a) == vector<int>{1, 2, 1, 1, 2, 1}));
    }
    {                                                     // sample 2
        vector<int> a{1, 3, 2, 1};
        assert((Solution().getConcatenation(a) == vector<int>{1, 3, 2, 1, 1, 3, 2, 1}));
    }
    {                                                     // n = 1, the stated lower bound
        vector<int> a{7};
        assert((Solution().getConcatenation(a) == vector<int>{7, 7}));
    }
    {                                                     // input must not be mutated
        vector<int> a{5, 6};
        auto out = Solution().getConcatenation(a);
        assert((a == vector<int>{5, 6}));
        assert((out == vector<int>{5, 6, 5, 6}));
    }
    {                                                     // n at the stated 1000 limit, values at 1000
        vector<int> a(1000);
        iota(a.begin(), a.end(), 1);
        auto out = Solution().getConcatenation(a);
        assert(out.size() == 2000);
        for (int i = 0; i < 1000; ++i) assert(out[i] == a[i] && out[i + 1000] == a[i]);
    }
    puts("concatenation-of-array: ok");
}
#endif
