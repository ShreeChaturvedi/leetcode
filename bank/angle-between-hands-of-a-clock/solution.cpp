// angle-between-hands-of-a-clock | LC 1344 | Medium | https://leetcode.com/problems/angle-between-hands-of-a-clock/
// Approaches: 1) closed-form in degrees O(1) <- primary  2) integer half-degrees, no float until the return
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: closed form. Time O(1), Space O(1). PRIMARY.
// Minute hand: 360/60 = 6 degrees per minute. Hour hand: 360/12 = 30 degrees per hour PLUS 30/60 = 0.5
// degrees per minute, which is the part everybody forgets. hour == 12 must fold to 0.
// The answer is the smaller of the two arcs, so min(d, 360 - d).
class Solution {
public:
    double angleClock(int hour, int minutes) {
        double minuteAngle = 6.0 * minutes;
        double hourAngle = 30.0 * (hour % 12) + 0.5 * minutes;
        double d = fabs(hourAngle - minuteAngle);
        return min(d, 360.0 - d);
    }
};

// ===== Approach 2: work in units of half a degree so everything is exact integer arithmetic.
// Time O(1), Space O(1). 0.5 degrees is the finest step either hand takes, so every angle here is an
// integer number of half-degrees and the only rounding happens in the final divide by 2.
class SolutionInt {
public:
    double angleClock(int hour, int minutes) {
        int minuteHalf = 12 * minutes;                    // 6 degrees = 12 half-degrees
        int hourHalf = 60 * (hour % 12) + minutes;        // 30 degrees = 60 half-degrees, plus 1 per minute
        int d = abs(hourHalf - minuteHalf);
        return min(d, 720 - d) / 2.0;                     // 360 degrees = 720 half-degrees
    }
};
