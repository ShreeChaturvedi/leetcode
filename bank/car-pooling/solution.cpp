// car-pooling | LC 1094 | Medium | https://leetcode.com/problems/car-pooling/
// Approaches: 1) difference array over the 1001 locations, O(T + L)  <- primary
//             2) sort pickup/dropoff events and sweep, O(T log T), the version that survives huge coordinates
// trips.length <= 1000, 0 <= from < to <= 1000, numPassengers <= 100, capacity <= 1e5.
// to > from is guaranteed, so no zero-length trip and no "drop off before pick up" case.
// Peak load fits easily in int: 1000 trips * 100 passengers = 1e5.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: difference array on locations. Time O(T + L) with L = 1001, Space O(L). PRIMARY.
// A passenger occupies the half-open interval [from, to): they are gone by the time the car reaches
// `to`, so the drop-off must be subtracted AT index `to`, not at to+1. Getting that wrong makes
// [[2,1,5],[3,5,7]] with capacity 4 report false when the seats actually free up exactly at 5.
class Solution {
public:
    bool carPooling(vector<vector<int>>& trips, int capacity) {
        array<int, 1002> diff{};                 // locations 0..1000, index 1001 never read
        for (const auto& t : trips) {
            diff[t[1]] += t[0];                  // board at from
            diff[t[2]] -= t[0];                  // alight at to, before that km is travelled
        }
        int onboard = 0;
        for (int loc = 0; loc <= 1000; ++loc) {
            onboard += diff[loc];
            if (onboard > capacity) return false;
        }
        return true;
    }
};

// ===== Approach 2: event sweep. Time O(T log T), Space O(T).
// Same half-open interval logic, but no dependence on the coordinate bound: this is what you write
// if `to` could be 1e9. Drop-offs must sort before pickups at the same location, which falls out of
// sorting (location, delta) since a negative delta compares less than a positive one.
class SolutionSweep {
public:
    bool carPooling(vector<vector<int>>& trips, int capacity) {
        vector<pair<int,int>> ev;
        ev.reserve(trips.size() * 2);
        for (const auto& t : trips) {
            ev.push_back({t[1],  t[0]});
            ev.push_back({t[2], -t[0]});
        }
        sort(ev.begin(), ev.end());
        int onboard = 0;
        for (auto [loc, d] : ev) {
            onboard += d;
            if (onboard > capacity) return false;
        }
        return true;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    { vector<vector<int>> t{{2,1,5},{3,3,7}}; assert(Solution().carPooling(t, 4) == false); }
    { vector<vector<int>> t{{2,1,5},{3,3,7}}; assert(Solution().carPooling(t, 5) == true); }

    // touching intervals: the second trip boards exactly where the first alights, so they never
    // overlap. This is the case that fails if the drop-off is applied at to+1.
    { vector<vector<int>> t{{2,1,5},{3,5,7}}; assert(Solution().carPooling(t, 3) == true); }
    { vector<vector<int>> t{{2,1,5},{3,5,7}}; assert(Solution().carPooling(t, 2) == false); }

    // single trip, exactly at capacity.
    { vector<vector<int>> t{{100,0,1000}}; assert(Solution().carPooling(t, 100) == true); }
    { vector<vector<int>> t{{100,0,1000}}; assert(Solution().carPooling(t, 99) == false); }

    // trips given out of order: order of the input must not matter.
    { vector<vector<int>> t{{3,5,7},{2,1,5},{1,2,3}}; assert(Solution().carPooling(t, 3) == true); }

    // randomized cross-check of both approaches against a per-kilometre O(T*L) reference.
    {
        mt19937 rng(1094);
        for (int iter = 0; iter < 800; ++iter) {
            int n = (int)(rng() % 6) + 1, cap = (int)(rng() % 12) + 1;
            vector<vector<int>> t;
            for (int i = 0; i < n; ++i) {
                int a = (int)(rng() % 10), b = a + 1 + (int)(rng() % (10 - a));
                t.push_back({(int)(rng() % 5) + 1, a, b});
            }
            bool ref = true;
            for (int loc = 0; loc <= 10 && ref; ++loc) {
                int on = 0;
                for (auto& tr : t) if (tr[1] <= loc && loc < tr[2]) on += tr[0];
                if (on > cap) ref = false;
            }
            assert(Solution().carPooling(t, cap) == ref);
            assert(SolutionSweep().carPooling(t, cap) == ref);
        }
    }

    // n at the stated limit: 1000 trips all overlapping, 100 passengers each.
    {
        vector<vector<int>> t;
        for (int i = 0; i < 1000; ++i) t.push_back({100, 0, 1000});
        assert(Solution().carPooling(t, 100000) == true);
        assert(Solution().carPooling(t, 99999) == false);
        assert(SolutionSweep().carPooling(t, 100000) == true);
    }

    puts("car-pooling: ok");
}
#endif
