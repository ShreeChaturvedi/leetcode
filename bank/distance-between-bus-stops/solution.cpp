// distance-between-bus-stops | LC 1184 | Easy | https://leetcode.com/problems/distance-between-bus-stops/
// Approaches: 1) walk one arc, total - arc is the other  <- primary
//
// The stops form a circle, so there are exactly two routes and their lengths sum to the total of
// `distance`. Walk one of them and the other is free. The only trap: start may be greater than
// destination, and distance[i] is the edge from i to i+1, so you must sum over the half-open range
// [min, max) after ordering the endpoints. Summing [start, destination) unordered walks off the end.
// start == destination gives an empty range, answer 0, which falls out with no special case.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: one arc + complement. Time O(n), Space O(1). PRIMARY.
class Solution {
public:
    int distanceBetweenBusStops(vector<int>& distance, int start, int destination) {
        if (start > destination) swap(start, destination);
        int total = 0, arc = 0;
        for (int i = 0; i < (int)distance.size(); ++i) {
            total += distance[i];
            if (i >= start && i < destination) arc += distance[i];
        }
        return min(arc, total - arc);
    }
};

// ===== Approach 2: simulate both directions with modular steps. Time O(n), Space O(1).
// Kept because it is what people write first, and it shows the (i + 1) % n wrap the primary
// avoids entirely by ordering the endpoints.
class SolutionWalk {
public:
    int distanceBetweenBusStops(vector<int>& distance, int start, int destination) {
        int n = distance.size();
        int cw = 0;
        for (int i = start; i != destination; i = (i + 1) % n) cw += distance[i];
        int ccw = 0;
        for (int i = start; i != destination; i = (i - 1 + n) % n) ccw += distance[(i - 1 + n) % n];
        return min(cw, ccw);
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    {  // the three samples
        vector<int> d{1, 2, 3, 4};
        assert(Solution().distanceBetweenBusStops(d, 0, 1) == 1);
        assert(Solution().distanceBetweenBusStops(d, 0, 2) == 3);
        assert(Solution().distanceBetweenBusStops(d, 0, 3) == 4);
        assert(SolutionWalk().distanceBetweenBusStops(d, 0, 1) == 1);
        assert(SolutionWalk().distanceBetweenBusStops(d, 0, 2) == 3);
        assert(SolutionWalk().distanceBetweenBusStops(d, 0, 3) == 4);
    }
    {  // start > destination: the arc must still be [min, max), not [start, destination)
        vector<int> d{1, 2, 3, 4};
        assert(Solution().distanceBetweenBusStops(d, 3, 0) == 4);
        assert(Solution().distanceBetweenBusStops(d, 2, 0) == 3);
        assert(SolutionWalk().distanceBetweenBusStops(d, 3, 0) == 4);
    }
    {  // start == destination is 0, both ways
        vector<int> d{1, 2, 3, 4};
        assert(Solution().distanceBetweenBusStops(d, 2, 2) == 0);
        assert(SolutionWalk().distanceBetweenBusStops(d, 2, 2) == 0);
    }
    {  // n == 1: a single stop, distance[0] is the self loop, answer 0
        vector<int> d{7};
        assert(Solution().distanceBetweenBusStops(d, 0, 0) == 0);
    }
    {  // zero-length edges are allowed (0 <= distance[i]), so the answer can be 0 for start != dest
        vector<int> d{0, 0, 5, 5};
        assert(Solution().distanceBetweenBusStops(d, 0, 2) == 0);
        assert(SolutionWalk().distanceBetweenBusStops(d, 0, 2) == 0);
        vector<int> e{3, 3};  // the two arcs tie
        assert(Solution().distanceBetweenBusStops(e, 0, 1) == 3);
    }
    {  // n at the stated limit with the max edge weight: total 1e8 overflows nothing in int
        vector<int> d(10000, 10000);
        assert(Solution().distanceBetweenBusStops(d, 0, 5000) == 50000000);
        assert(Solution().distanceBetweenBusStops(d, 0, 1) == 10000);
    }
    {  // random cross-check of the two approaches
        mt19937 rng(1184);
        for (int t = 0; t < 500; ++t) {
            int n = 1 + rng() % 12;
            vector<int> d(n);
            for (int& x : d) x = rng() % 20;
            int s = rng() % n, e = rng() % n;
            assert(Solution().distanceBetweenBusStops(d, s, e) ==
                   SolutionWalk().distanceBetweenBusStops(d, s, e));
        }
    }
    puts("distance-between-bus-stops: ok");
}
#endif
