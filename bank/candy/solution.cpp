// candy | LC 135 | Hard | https://leetcode.com/problems/candy/
// Approaches: 1) two sweeps, left-to-right then right-to-left, take the max, O(n) time O(n) space  <- primary
//             2) one pass counting slope lengths, O(n) time O(1) space
//             3) relax-until-stable, O(n^2) worst case, kept as the oracle that pins down "minimum"
// n <= 2e4, ratings in [0, 2e4]. Ties are NOT a constraint: "higher rating than a neighbour" is a
// strict comparison, so equal neighbours are free to both hold 1 candy. Worst case total is the
// strictly increasing array, 2e4*(2e4+1)/2 = 2.0001e8, which fits in int.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: two sweeps. Time O(n), Space O(n). PRIMARY.
// One left-to-right pass is not enough, and the reason is a descending run. Going left to right you
// can enforce "rises get more than the child on their left" because that child is already final,
// but on a fall you do not yet know how long the fall is, and the child at the top of a long fall
// needs candy proportional to the run length below them. [1,3,2,1] needs 1,3,2,1: the 3 is forced up
// to 3 by a constraint that lives entirely to its right.
// So run the constraint in each direction independently and take the pointwise max. Each array is a
// lower bound on the answer, the max satisfies both constraints simultaneously (a max of two values
// that each already exceed the relevant neighbour still exceeds it), and no smaller assignment can
// satisfy either bound, so the max is exactly minimal.
class Solution {
public:
    int candy(vector<int>& ratings) {
        int n = (int)ratings.size();
        if (n == 0) return 0;
        vector<int> c(n, 1);
        for (int i = 1; i < n; ++i)                                     // rises, scanning right
            if (ratings[i] > ratings[i - 1]) c[i] = c[i - 1] + 1;
        int total = c[n - 1];
        for (int i = n - 2; i >= 0; --i) {                              // falls, scanning left
            if (ratings[i] > ratings[i + 1]) c[i] = max(c[i], c[i + 1] + 1);
            total += c[i];
        }
        return total;
    }
};

// ===== Approach 2: one pass over slopes. Time O(n), Space O(1).
// Same idea without materialising the array. Track `up`, the length of the current ascending run,
// `down`, the length of the current descending run, and `peak`, the ascent length that led into the
// current descent. An ascent of length k contributes 1+2+...+(k+1); a descent of length d likewise,
// except the peak child is shared. If the peak's own height (peak+1) is already tall enough to sit
// above the descent (peak >= down), it needs no top-up, so subtract the 1 that double counts it.
class SolutionSlope {
public:
    int candy(vector<int>& ratings) {
        int n = (int)ratings.size();
        if (n == 0) return 0;
        int total = 1, up = 0, down = 0, peak = 0;
        for (int i = 1; i < n; ++i) {
            if (ratings[i - 1] < ratings[i]) {
                ++up; down = 0; peak = up;
                total += 1 + up;
            } else if (ratings[i - 1] == ratings[i]) {
                up = down = peak = 0;                                   // a tie resets both runs
                total += 1;
            } else {
                up = 0; ++down;
                total += 1 + down - (peak >= down ? 1 : 0);             // peak already tall enough
            }
        }
        return total;
    }
};

// ===== Approach 3: relax until stable. Time O(n^2) worst case, Space O(n).
// Start everyone at 1 and repeatedly raise anyone violating a constraint by the least amount that
// fixes it. Only ever raises, only when forced, so it lands on the unique minimum. Too slow to
// submit at n = 2e4 on a monotone input, but it encodes "minimum" directly and is the oracle the
// random tests below check the fast versions against.
class SolutionRelax {
public:
    int candy(vector<int>& ratings) {
        int n = (int)ratings.size();
        if (n == 0) return 0;
        vector<int> c(n, 1);
        bool changed = true;
        while (changed) {
            changed = false;
            for (int i = 0; i < n; ++i) {
                if (i > 0 && ratings[i] > ratings[i - 1] && c[i] <= c[i - 1]) { c[i] = c[i - 1] + 1; changed = true; }
                if (i + 1 < n && ratings[i] > ratings[i + 1] && c[i] <= c[i + 1]) { c[i] = c[i + 1] + 1; changed = true; }
            }
        }
        return accumulate(c.begin(), c.end(), 0);
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    { vector<int> r{1,0,2}; assert(Solution().candy(r) == 5); }
    { vector<int> r{1,2,2}; assert(Solution().candy(r) == 4); }

    // single child.
    { vector<int> r{5}; assert(Solution().candy(r) == 1); }
    // all equal: strict comparison means everyone can hold 1.
    { vector<int> r{3,3,3,3}; assert(Solution().candy(r) == 4); }

    // the input a single left-to-right pass gets wrong. LTR alone gives 1,2,1,1 = 5; the answer is
    // 1,3,2,1 = 7, because the 3 is pushed up by the descent on its right.
    { vector<int> r{1,3,2,1}; assert(Solution().candy(r) == 7); }
    // longer descent behind a short ascent: 1,2,7,4,3,2,1 needs 1,2,5,4,3,2,1 = 18, and the peak has
    // to be raised past what the ascent alone (3) would have given it.
    { vector<int> r{1,2,7,4,3,2,1}; assert(Solution().candy(r) == 18); }
    // ... and the mirror, where the ascent is the longer side and the peak needs no top-up:
    // 1,2,3,4,5,2,1 = 18, the 5 coming from the ascent and the descent asking only for 3.
    { vector<int> r{1,2,3,4,7,2,1}; assert(Solution().candy(r) == 18); }

    // strictly increasing and strictly decreasing: both are 1+2+...+n.
    { vector<int> r{1,2,3,4,5}; assert(Solution().candy(r) == 15); }
    { vector<int> r{5,4,3,2,1}; assert(Solution().candy(r) == 15); }

    // rating 0 is legal and is just another value.
    { vector<int> r{0,0,1,0}; assert(Solution().candy(r) == 5); }   // 1,1,2,1

    // randomized cross-check of both fast versions against the relaxation oracle. Small alphabet so
    // ties, plateaus and short runs all appear often.
    {
        mt19937 rng(135);
        for (int t = 0; t < 4000; ++t) {
            int n = (int)(rng() % 10) + 1;
            vector<int> r(n);
            for (int& x : r) x = (int)(rng() % 5);
            vector<int> a = r, b = r, c = r;
            int ref = SolutionRelax().candy(c);
            assert(Solution().candy(a) == ref);
            assert(SolutionSlope().candy(b) == ref);
        }
    }

    // n at the stated limit, worst case for the total: strictly increasing 2e4 children.
    {
        vector<int> r(20000);
        for (int i = 0; i < 20000; ++i) r[i] = i;
        long long expect = 20000LL * 20001LL / 2;
        assert(expect == 200010000LL && expect < INT_MAX);
        vector<int> s = r;
        assert(Solution().candy(r) == (int)expect);
        assert(SolutionSlope().candy(s) == (int)expect);
    }
    // ... and a sawtooth at the limit, which is the worst case for the peak bookkeeping.
    {
        vector<int> r(20000);
        for (int i = 0; i < 20000; ++i) r[i] = i % 2;
        vector<int> s = r;
        assert(Solution().candy(r) == SolutionSlope().candy(s));
    }

    puts("candy: ok");
}
#endif
