// sequential-digits | LC 1291 | Medium | https://leetcode.com/problems/sequential-digits/
// Approaches: 1) sliding window over "123456789" <- primary  2) BFS growing one digit at a time
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: every sequential-digit number is a substring of "123456789". Time O(1)
// (36 candidates, at most 9 digits each), Space O(1) ignoring output. PRIMARY.
// The key observation: the digits are forced once you pick the start and the length, so the whole
// universe of such numbers has size 8+7+...+1 = 36 regardless of the range. Iterating over the
// range [low, high] instead would be 10^9 steps.
// Windows of a fixed length come out increasing, but lengths interleave (12345 > 6789), so sort.
class Solution {
public:
    vector<int> sequentialDigits(int low, int high) {
        const string digits = "123456789";
        vector<int> ans;
        for (int len = 2; len <= 9; ++len) {
            for (int start = 0; start + len <= 9; ++start) {
                long long v = stoll(digits.substr(start, len));
                if (v >= low && v <= high) ans.push_back((int)v);
            }
        }
        sort(ans.begin(), ans.end());
        return ans;
    }
};

// ===== Approach 2: BFS. Seed with 1..9, extend x -> x*10 + (last digit + 1) while the last
// digit is < 9. Time O(1), Space O(1). Same 36 numbers, generated instead of sliced.
// Guard with `long long`: 123456789 * 10 + ... overflows int before the last digit check fires.
class SolutionBFS {
public:
    vector<int> sequentialDigits(int low, int high) {
        vector<int> ans;
        queue<long long> q;
        for (int d = 1; d <= 9; ++d) q.push(d);
        while (!q.empty()) {
            long long x = q.front(); q.pop();
            if (x >= low && x <= high) ans.push_back((int)x);
            long long last = x % 10;
            if (last == 9 || x > high) continue;          // cannot extend, or already too big
            q.push(x * 10 + last + 1);
        }
        sort(ans.begin(), ans.end());
        return ans;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(int low, int high, vector<int> want) {
    assert(Solution().sequentialDigits(low, high) == want);
    assert(SolutionBFS().sequentialDigits(low, high) == want);
}
int main() {
    check(100, 300, {123, 234});                                       // sample 1
    check(1000, 13000, {1234, 2345, 3456, 4567, 5678, 6789, 12345});   // sample 2: lengths interleave
    check(10, 10, {});                                                 // low == high, no hit
    check(12, 12, {12});                                               // low == high, exact hit
    check(58, 67, {67});                                               // window boundary
    check(1000000000, 1000000000, {});                                 // high at the stated limit
    {                                                                  // whole range: all 36 numbers
        auto all = Solution().sequentialDigits(10, 1000000000);
        assert(all.size() == 36);
        assert(all.front() == 12 && all.back() == 123456789);
        assert(is_sorted(all.begin(), all.end()));
        assert(all == SolutionBFS().sequentialDigits(10, 1000000000));
    }
    {                                                                  // cross-check every window
        mt19937 rng(1291);
        for (int t = 0; t < 300; ++t) {
            int a = 10 + rng() % 1000000, b = 10 + rng() % 1000000;
            if (a > b) swap(a, b);
            assert(Solution().sequentialDigits(a, b) == SolutionBFS().sequentialDigits(a, b));
        }
    }
    puts("sequential-digits: ok");
}
#endif
