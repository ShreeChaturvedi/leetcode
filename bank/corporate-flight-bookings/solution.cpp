// corporate-flight-bookings | LC 1109 | Medium | https://leetcode.com/problems/corporate-flight-bookings/
// Approaches: 1) difference array + prefix sum O(n + m)  <- primary  2) brute per-booking fill O(n * m)
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: difference array. Time O(n + m), Space O(n). PRIMARY.
// A booking is "+seats on every flight in [first, last]". Instead of touching the whole range, record
// only where the running total changes: +seats at first, -seats just past last. After all m bookings
// the prefix sum of that difference array replays every range at once, so m range updates cost O(m)
// and the single sweep at the end costs O(n).
//
// Bounds: at most 2*10^4 bookings of at most 10^4 seats gives 2*10^8 on one flight, which fits in a
// signed 32-bit int (2.1*10^9), so no long long is needed. The diff array is sized n+1 so that a
// booking ending at flight n can write its -seats at index n without a bounds check.
class Solution {
public:
    vector<int> corpFlightBookings(vector<vector<int>>& bookings, int n) {
        vector<int> diff(n + 1, 0);
        for (const auto& b : bookings) {
            diff[b[0] - 1] += b[2];                            // flights are 1-indexed, array is 0-indexed
            diff[b[1]] -= b[2];                                // one past the last flight
        }
        vector<int> ans(n);
        int running = 0;
        for (int i = 0; i < n; ++i) { running += diff[i]; ans[i] = running; }
        return ans;
    }
};

// ===== Approach 2: fill each range directly. Time O(n * m), Space O(n). Kept for the derivation.
// With n and m both up to 2*10^4 this is 4*10^8 writes in the worst case (every booking spanning
// every flight), which is what forces the difference array.
class SolutionBrute {
public:
    vector<int> corpFlightBookings(vector<vector<int>>& bookings, int n) {
        vector<int> ans(n, 0);
        for (const auto& b : bookings)
            for (int f = b[0]; f <= b[1]; ++f) ans[f - 1] += b[2];
        return ans;
    }
};

#ifndef LEETCODE_SUBMIT
static void check(vector<vector<int>> bookings, int n, vector<int> want) {
    assert(Solution().corpFlightBookings(bookings, n) == want);
    assert(SolutionBrute().corpFlightBookings(bookings, n) == want);
}
int main() {
    check({{1, 2, 10}, {2, 3, 20}, {2, 5, 25}}, 5, {10, 55, 45, 25, 25});   // sample 1
    check({{1, 2, 10}, {2, 2, 15}}, 2, {10, 25});                          // sample 2
    check({{1, 1, 7}}, 1, {7});                                            // n = 1, single flight
    check({{2, 2, 5}}, 3, {0, 5, 0});                                      // flights with no booking stay 0
    check({{1, 3, 4}, {1, 3, 6}}, 3, {10, 10, 10});                        // two full-range bookings stack
    check({{3, 3, 1}}, 3, {0, 0, 1});                                      // booking ends at flight n: the
                                                                           // -seats write lands on diff[n]
    {   // stress at the stated limits: 2*10^4 bookings, each the full range, 10^4 seats.
        // Every flight ends at 2*10^8, the largest value the constraints allow. Brute force is
        // 4*10^8 inner steps, so only the primary runs here.
        int n = 20000, m = 20000;
        vector<vector<int>> bookings(m, vector<int>{1, n, 10000});
        vector<int> got = Solution().corpFlightBookings(bookings, n);
        assert(got.size() == (size_t)n);
        assert(got[0] == 200000000 && got[n - 1] == 200000000);
        assert(got[n / 2] == 200000000);                                   // no int overflow at the peak
    }
    {   // 2000 disjoint singleton bookings, cross-checked against the brute force
        int n = 2000;
        vector<vector<int>> bookings;
        for (int i = 1; i <= n; ++i) bookings.push_back({i, i, i});
        assert(Solution().corpFlightBookings(bookings, n) ==
               SolutionBrute().corpFlightBookings(bookings, n));
    }
    puts("corporate-flight-bookings: ok");
}
#endif
