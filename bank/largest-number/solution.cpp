// largest-number | LC 179 | Medium | https://leetcode.com/problems/largest-number/
// Approaches: 1) sort by the a+b vs b+a comparator <- primary  2) try every permutation (reference)
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: sort strings by "which concatenation is bigger". Time O(n log n * L),
// Space O(n * L) where L is the digit length. PRIMARY.
// Sorting by value, or by first digit, or lexicographically all fail: 3 vs 30 has the same first
// digit and "3" > "30" lexicographically only by accident. The right key is pairwise: a comes
// before b iff a+b > b+a. That relation is a strict weak ordering (concatenation of digit strings
// is associative and the comparison is transitive), so std::sort is safe with it.
// The one trap: [0,0] sorts to "00". If the top element is "0", every element is 0.
class Solution {
public:
    string largestNumber(vector<int>& nums) {
        vector<string> s;
        s.reserve(nums.size());
        for (int x : nums) s.push_back(to_string(x));
        sort(s.begin(), s.end(), [](const string& a, const string& b) { return a + b > b + a; });
        if (s[0] == "0") return "0";                  // all zeros, otherwise "0000"
        string ans;
        for (auto& t : s) ans += t;
        return ans;
    }
};

// ===== Approach 2: brute force over all n! orderings, keep the largest concatenation.
// Time O(n! * n * L). Only usable for n <= 8; kept as the independent reference the comparator is
// checked against, since "the greedy pairwise rule is correct" is the entire content of the problem.
class SolutionBrute {
public:
    string largestNumber(vector<int>& nums) {
        vector<string> s;
        for (int x : nums) s.push_back(to_string(x));
        sort(s.begin(), s.end());
        string best;
        do {
            string cur;
            for (auto& t : s) cur += t;
            if (cur.size() > best.size() || (cur.size() == best.size() && cur > best)) best = cur;
        } while (next_permutation(s.begin(), s.end()));
        if (best[0] == '0') return "0";
        return best;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<int> nums, string want) {
    assert(Solution().largestNumber(nums) == want);
}
int main() {
    check({10, 2}, "210");                            // sample 1
    check({3, 30, 34, 5, 9}, "9534330");              // sample 2: 3 before 30, 34 before 3
    check({0, 0}, "0");                               // all zeros: naive concat gives "00"
    check({0}, "0");                                  // single zero
    check({1}, "1");                                  // single element
    check({0, 1, 0}, "100");                          // a zero that is NOT the whole answer
    check({432, 43243}, "43243432");                  // prefix pair: 432|43243 vs 43243|432
    check({121, 12}, "12121");                        // 12112 vs 12121
    check({1000000000, 1000000000}, "10000000001000000000");   // value at the stated limit
    {                                                 // random cross-check against all permutations
        mt19937 rng(179);
        for (int t = 0; t < 400; ++t) {
            int n = 1 + rng() % 6;
            vector<int> a(n);
            for (int& x : a) x = rng() % 200;         // small values force shared prefixes and ties
            assert(Solution().largestNumber(a) == SolutionBrute().largestNumber(a));
        }
    }
    {                                                 // n at the stated limit, 0..99
        vector<int> a(100);
        for (int i = 0; i < 100; ++i) a[i] = i;
        string got = Solution().largestNumber(a);
        assert(got.size() == 190);                    // ten 1-digit plus ninety 2-digit numbers
        assert(got.substr(0, 7) == "9999897");        // 99 and 9 in either order, then 98, 97
        assert(got.back() == '0');                    // plain 0 sorts last
    }
    puts("largest-number: ok");
}
#endif
