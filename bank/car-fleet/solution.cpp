// car-fleet | LC 853 | Medium | https://leetcode.com/problems/car-fleet/
// Approaches: 1) sort by position descending, count strict maxima of arrival time, O(n log n) <- primary
//             2) counting sort by position (positions are unique and < target <= 1e6), O(n + target)
//             3) O(n^2) simulation-free reference: a car leads a fleet iff no car ahead is slower
// Position is a red herring. A car merges into the group ahead of it iff, driving alone, it would
// reach `target` no later than that group does. So sort by starting position descending (closest
// to the finish first) and look only at arrival times t = (target - position) / speed.
// Sweeping from the front, a car starts a NEW fleet exactly when its arrival time is strictly
// greater than every arrival time already seen; otherwise it catches whatever is ahead and is
// absorbed. The answer is the number of strict prefix maxima of t in front-to-back order.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: sort descending by position, count strict running maxima of arrival time.
// Time O(n log n), Space O(n). PRIMARY.
// The comparison is exact integer arithmetic: t_a <= t_b is
// (target - pa) * sb <= (target - pb) * sa, and both sides are at most 10^6 * 10^6 = 10^12, which
// needs long long but never comes close to overflowing it.
// (For the record, doubles are also safe here and this is worth knowing rather than cargo-culting
// rationals: two distinct ratios a/b and c/d with a, d <= 10^6 differ by at least 1/(b*d), while
// the absolute error of the double division is about 1e-16 * (a/b), and 1e-16 * a * d <= 1e-4 < 1.
// Four orders of margin. The integer form just removes the need for that argument.)
// `<=` and not `<` is the "catches up at the mile target" rule: two cars arriving at exactly the
// same time are one fleet. Sample 1 separates this - the cars at 10 (speed 2) and 8 (speed 4) both
// arrive at t = 1, and a strict comparison would report 4 fleets instead of 3.
class Solution {
public:
    int carFleet(int target, vector<int>& position, vector<int>& speed) {
        int n = position.size();
        vector<int> idx(n);
        iota(idx.begin(), idx.end(), 0);
        sort(idx.begin(), idx.end(),
             [&](int a, int b) { return position[a] > position[b]; });   // positions are unique

        int fleets = 0;
        long long leadDist = 0, leadSpeed = 1;    // arrival time of the current lead fleet, as
                                                  // leadDist / leadSpeed; 0/1 = 0 before any car
        for (int i : idx) {
            long long dist = target - position[i], sp = speed[i];
            // dist/sp > leadDist/leadSpeed  <=>  dist*leadSpeed > leadDist*sp   (sp, leadSpeed > 0)
            if (dist * leadSpeed > leadDist * sp) {
                ++fleets;                          // slower than everything ahead: its own fleet
                leadDist = dist; leadSpeed = sp;   // and it becomes the new bottleneck
            }
        }
        return fleets;
    }
};

// ===== Approach 2: counting sort by position instead of comparison sort. Time O(n + target),
// Space O(target).
// The constraints hand this over: positions are unique integers with 0 <= position < target and
// target <= 10^6, so the sort is a bucket array indexed by position. Walking it downward from
// target-1 visits the cars in exactly the order approach 1 needs. Faster than O(n log n) when n is
// near 10^5, wasteful when n is small relative to target - the trade is the point, not a win.
// This version also materializes the monotonic stack that the "Monotonic Stack" tag is pointing
// at. Note what it does NOT do: it never pops. The stack holds the arrival times of the fleets
// found so far and they are strictly increasing by construction, so a car that catches something
// can only ever catch the single fleet on top, and being caught means the car vanishes into that
// fleet rather than replacing it. "Pop everything you catch, then push" is the reflex from other
// monotonic-stack problems and it is wrong here: it would replace a slow leading fleet with a
// faster follower and inflate the count.
class SolutionBucket {
public:
    int carFleet(int target, vector<int>& position, vector<int>& speed) {
        vector<int> speedAt(target, 0);            // 0 = no car at that mile
        for (size_t i = 0; i < position.size(); ++i) speedAt[position[i]] = speed[i];

        vector<pair<long long, long long>> st;     // fleet arrival times as dist/speed, increasing
        for (int p = target - 1; p >= 0; --p) {
            if (!speedAt[p]) continue;
            long long dist = target - p, sp = speedAt[p];
            if (st.empty() || dist * st.back().second > st.back().first * sp)
                st.push_back({dist, sp});          // strictly slower than the fleet ahead: new fleet
            // else: caught by st.back(), absorbed, and st.back() stays the bottleneck
        }
        return st.size();
    }
};

// ===== Approach 3: O(n^2) reference straight from the definition. Space O(n).
// A car leads a fleet iff its solo arrival time is strictly greater than the solo arrival time of
// every car ahead of it. No sorting, no stack, no cleverness; used only to cross-check the tests.
class SolutionBrute {
public:
    int carFleet(int target, vector<int>& position, vector<int>& speed) {
        int n = position.size(), fleets = 0;
        for (int i = 0; i < n; ++i) {
            bool leads = true;
            for (int j = 0; j < n; ++j) {
                if (position[j] <= position[i]) continue;          // not ahead of i
                long long a = target - position[i], b = target - position[j];
                if (a * (long long)speed[j] <= b * (long long)speed[i]) { leads = false; break; }
            }
            fleets += leads;
        }
        return fleets;
    }
};

#ifndef LEETCODE_SUBMIT
static int all(int target, vector<int> p, vector<int> s) {
    int a = Solution().carFleet(target, p, s);
    assert(SolutionBucket().carFleet(target, p, s) == a);
    assert(SolutionBrute().carFleet(target, p, s) == a);
    return a;
}
int main() {
    // sample 1: {10,8} meet exactly at the target, {5,3} meet at mile 6, 0 runs alone
    assert(all(12, {10, 8, 0, 5, 3}, {2, 4, 1, 1, 3}) == 3);
    assert(all(10, {3}, {3}) == 1);                        // sample 2: n = 1
    assert(all(100, {0, 2, 4}, {4, 2, 1}) == 1);           // sample 3: cascade into one fleet

    // the "meet exactly at target" rule on its own: both arrive at t = 1, so one fleet
    assert(all(12, {10, 8}, {2, 4}) == 1);
    // three cars share the arrival time 250 but the car at 900 arrives at 100 and is never caught,
    // so the answer is 2, not 1: equal times only merge cars that are behind the leader
    assert(all(1000, {0, 500, 750, 900}, {4, 2, 1, 1}) == 2);

    // fastest car in front, speeds decreasing toward the rear: arrival times strictly increase
    // front-to-back, nobody ever catches anybody, so n fleets
    assert(all(1000, {0, 1, 2, 3, 4}, {1, 2, 3, 4, 5}) == 5);
    // slowest car in front: everyone behind catches the leader, so 1 fleet
    assert(all(1000, {0, 1, 2, 3, 4}, {5, 4, 3, 2, 1}) == 1);

    // input is not sorted by position and the answer depends on the order, so a solution that
    // skips the sort gets this wrong (sample 1 already separates that, this just pins it down)
    assert(all(20, {0, 19, 10}, {1, 1, 1}) == 3);

    // a car starting at position 0 and the target 1 mile away; boundary of 0 <= position < target
    assert(all(1, {0}, {1000000}) == 1);
    // tightest ratio the constraints allow: the front car needs 999999/1000000 hours, the rear car
    // 1000000/999999. The cross products are 999998000001 vs 1000000000000, apart by only 2e6 out
    // of 1e12, so this is the case that would expose a sloppy comparison. Answer 2, not 1.
    assert(all(1000000, {0, 1}, {999999, 1000000}) == 2);

    {   // randomized differential check against the O(n^2) reference, unique positions
        mt19937 rng(853);
        for (int t = 0; t < 400; ++t) {
            int target = 1 + rng() % 40;
            vector<int> pool(target);
            iota(pool.begin(), pool.end(), 0);
            shuffle(pool.begin(), pool.end(), rng);
            int n = 1 + rng() % target;
            vector<int> p(pool.begin(), pool.begin() + n), s(n);
            for (int &x : s) x = 1 + rng() % 6;
            all(target, p, s);                              // all three must agree
        }
    }
    {   // n at the stated limit of 10^5 with unique positions; O(n^2) would not finish
        const int n = 100000, target = 1000000;
        vector<int> p(target);
        iota(p.begin(), p.end(), 0);
        mt19937 rng(2);
        shuffle(p.begin(), p.end(), rng);
        p.resize(n);
        vector<int> s(n);
        for (int &x : s) x = 1 + rng() % 1000000;
        int a = Solution().carFleet(target, p, s);
        assert(a == SolutionBucket().carFleet(target, p, s));
        assert(a >= 1 && a <= n);
    }
    {   // every car identical speed, positions 0..n-1: the front car is slowest to finish only
        // because it is last in line, so each car is its own fleet
        const int n = 100000;
        vector<int> p(n), s(n, 1);
        iota(p.begin(), p.end(), 0);
        assert(Solution().carFleet(1000000, p, s) == n);
    }
    puts("car-fleet: ok");
}
#endif
