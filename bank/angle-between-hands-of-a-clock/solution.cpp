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

#ifndef LEETCODE_SUBMIT
static void check(int hour, int minutes, double want) {
    const double EPS = 1e-9;                              // the judge allows 1e-5; be stricter here
    assert(fabs(Solution().angleClock(hour, minutes) - want) < EPS);
    assert(fabs(SolutionInt().angleClock(hour, minutes) - want) < EPS);
}
int main() {
    check(12, 30, 165.0);        // sample 1: hour hand has drifted to 15 degrees, minute hand at 180
    check(3, 30, 75.0);          // sample 2: 105 vs 180, not 90. the 0.5*minutes drift is the whole problem
    check(3, 15, 7.5);           // sample 3: hands look aligned, they are not
    check(4, 50, 155.0);         // hour 145, minute 300, diff 155
    check(12, 0, 0.0);           // exact overlap, and hour 12 must fold to 0
    check(1, 0, 30.0);
    check(6, 0, 180.0);          // the maximum possible angle
    check(9, 0, 90.0);           // raw diff is 270, the reflex arc must be flipped
    check(11, 59, 5.5);          // hour 359.5, minute 354: smallest non-zero gap the hands ever have
    check(12, 1, 5.5);           // wrapping the other way: hour 0.5, minute 6
    check(1, 57, 76.5);          // hour 58.5, minute 342, diff 283.5 -> 76.5
    {   // exhaustive: the two implementations must agree on every one of the 720 valid inputs,
        // and the answer is always in [0, 180]
        for (int h = 1; h <= 12; ++h)
            for (int m = 0; m <= 59; ++m) {
                double a = Solution().angleClock(h, m), b = SolutionInt().angleClock(h, m);
                assert(fabs(a - b) < 1e-9);
                assert(a >= -1e-9 && a <= 180.0 + 1e-9);
            }
    }
    puts("angle-between-hands-of-a-clock: ok");
}
#endif
