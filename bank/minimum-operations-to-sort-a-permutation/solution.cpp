// minimum-operations-to-sort-a-permutation | LC 3942 | Medium | https://leetcode.com/problems/minimum-operations-to-sort-a-permutation/
// Approaches: 1) identify the goal states, then a closed form  <- primary  2) BFS over the 2n reachable states  3) BFS over real arrays (tests only)
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: state analysis, then arithmetic. Time O(n), Space O(1) extra. PRIMARY.
// The two operations generate a group of only 2n arrays, so encode a state as (type, shift):
//   type 0 = rotate-left `shift` times applied to nums, type 1 = the same applied to reverse(nums).
// Rotating maps (t, s) -> (t, (s+1) % n). Reversing maps (t, s) -> (1-t, (n-s) % n): reversing
// rot^s(nums) gives an array whose i-th entry is nums[(n-1-i+s) % n], which is rot^u(reverse(nums))
// with u = (n-s) % n.
// So the array is sortable iff sorted order appears as one of those 2n states, which happens iff
// nums is a cyclic rotation of 0..n-1 (call the shift p, found at the index holding 0) or
// reverse(nums) is (shift q). Both checks are a single O(n) verification each; p and q are unique
// because a permutation contains exactly one 0.
// Costs, from the state graph:
//   reaching (0, p): rotate p times, or reverse + rotate (n-p) + reverse = 2 + (n-p) % n.
//     min(p, 2 + (n-p) % n) - the second branch wins whenever p is close to n, which is exactly the
//     case no sample covers (see SolutionWRONG).
//   reaching (1, q): reverse then rotate q, or rotate (n-q) then reverse: 1 + min(q, (n-q) % n).
// Deeper alternations (two extra reverses) only add cost, which SolutionBFS below confirms.
class Solution {
public:
    int minOperations(vector<int>& nums) {
        int n = (int)nums.size();
        long long best = LLONG_MAX;
        int p = cyclicShift(nums);
        if (p >= 0) best = min(best, (long long)min(p, 2 + (n - p) % n));
        vector<int> rev(nums.rbegin(), nums.rend());
        int q = cyclicShift(rev);
        if (q >= 0) best = min(best, (long long)(1 + min(q, (n - q) % n)));
        return best == LLONG_MAX ? -1 : (int)best;
    }

private:
    // Returns s such that rotating a left s times gives 0,1,...,n-1, or -1 if a is not a rotation of it.
    static int cyclicShift(const vector<int>& a) {
        int n = (int)a.size();
        int s = (int)(find(a.begin(), a.end(), 0) - a.begin());
        if (s == n) return -1;                              // not a permutation of 0..n-1 at all
        for (int i = 0; i < n; ++i)
            if (a[(s + i) % n] != i) return -1;
        return s;
    }
};

// ===== Approach 2: BFS over the 2n compressed states. Time O(n), Space O(n).
// The same graph, walked instead of solved. Start at (0, 0) (the input as given), mark every state
// that equals sorted order, and BFS with the two unit-cost edges. Slower by a constant factor and
// heavier on memory, but it needs no case analysis at all, so it is the version to write under time
// pressure and the one that validates the closed form above.
class SolutionBFS {
public:
    int minOperations(vector<int>& nums) {
        int n = (int)nums.size();
        vector<char> goal(2 * n, 0);
        int p = shiftOf(nums);
        if (p >= 0) goal[p] = 1;                            // state (0, p)
        vector<int> rev(nums.rbegin(), nums.rend());
        int q = shiftOf(rev);
        if (q >= 0) goal[n + q] = 1;                        // state (1, q)
        if (!count(goal.begin(), goal.end(), 1)) return -1;

        vector<int> dist(2 * n, -1);
        deque<int> bfs;
        dist[0] = 0;
        bfs.push_back(0);
        while (!bfs.empty()) {
            int cur = bfs.front();
            bfs.pop_front();
            if (goal[cur]) return dist[cur];
            int t = cur / n, s = cur % n;
            int nxt[2] = {t * n + (s + 1) % n, (1 - t) * n + (n - s) % n};   // rotate, reverse
            for (int v : nxt)
                if (dist[v] < 0) { dist[v] = dist[cur] + 1; bfs.push_back(v); }
        }
        return -1;                                          // unreachable: cannot happen, a goal exists
    }

private:
    static int shiftOf(const vector<int>& a) {
        int n = (int)a.size();
        int s = (int)(find(a.begin(), a.end(), 0) - a.begin());
        if (s == n) return -1;
        for (int i = 0; i < n; ++i)
            if (a[(s + i) % n] != i) return -1;
        return s;
    }
};

// ===== WRONG on purpose: for a cyclically increasing array, just rotate.
// If nums is a rotation of 0..n-1 with 0 sitting at index p, p left-rotations obviously sort it, and
// it is easy to stop there. But reverse + (n-p) rotations + reverse costs 2 + (n-p) and is cheaper
// whenever p > n/2 + 1. All three samples miss this: samples 1 and 2 are rotations of the DECREASING
// order (the type-1 branch, which this class handles correctly), and sample 3 is unsortable.
// nums = [1,2,3,4,0] separates it: p = 4, so this returns 4, but reverse, rotate once, reverse is 3.
class SolutionWRONG {
public:
    int minOperations(vector<int>& nums) {
        int n = (int)nums.size();
        int best = INT_MAX;
        int p = shiftOf(nums);
        if (p >= 0) best = min(best, p);                    // <- missing the 2 + (n - p) branch
        vector<int> rev(nums.rbegin(), nums.rend());
        int q = shiftOf(rev);
        if (q >= 0) best = min(best, 1 + min(q, (n - q) % n));
        return best == INT_MAX ? -1 : best;
    }

private:
    static int shiftOf(const vector<int>& a) {
        int n = (int)a.size();
        int s = (int)(find(a.begin(), a.end(), 0) - a.begin());
        if (s == n) return -1;
        for (int i = 0; i < n; ++i)
            if (a[(s + i) % n] != i) return -1;
        return s;
    }
};

#ifndef LEETCODE_SUBMIT
// Reference: BFS over actual arrays, applying the two real operations. No state-space reasoning at
// all, so it independently checks the (type, shift) encoding. Exponential in memory, small n only.
static int bruteForce(vector<int> nums) {
    int n = (int)nums.size();
    vector<int> sorted(n);
    iota(sorted.begin(), sorted.end(), 0);
    map<vector<int>, int> dist{{nums, 0}};
    deque<vector<int>> bfs{nums};
    while (!bfs.empty()) {
        vector<int> cur = bfs.front();
        bfs.pop_front();
        int d = dist[cur];
        if (cur == sorted) return d;
        vector<int> a(cur.rbegin(), cur.rend());            // reverse the whole array
        vector<int> b(cur.begin() + 1, cur.end());          // rotate left by one
        b.push_back(cur[0]);
        for (auto& nx : {a, b})
            if (!dist.count(nx)) { dist[nx] = d + 1; bfs.push_back(nx); }
    }
    return -1;
}

static void checkAll(vector<int> nums, int want) {
    assert(Solution().minOperations(nums) == want);
    assert(SolutionBFS().minOperations(nums) == want);
}

int main() {
    checkAll({0, 2, 1}, 2);                     // sample 1: rotate then reverse
    checkAll({1, 0, 2}, 2);                     // sample 2: reverse then rotate
    checkAll({2, 0, 1, 3}, -1);                 // sample 3: neither family contains it
    checkAll({0}, 0);                           // n = 1, already sorted
    checkAll({0, 1}, 0);                        // already sorted
    checkAll({1, 0}, 1);                        // n = 2: one rotation (reverse also works, same cost)
    checkAll({1, 2, 3, 4, 0}, 3);               // separates SolutionWRONG (it says 4): p = 4, but
                                                // reverse + rotate + reverse costs 3
    checkAll({0, 1, 2, 3, 4}, 0);               // sorted, no operations
    checkAll({4, 3, 2, 1, 0}, 1);               // exactly reversed: one reverse
    checkAll({2, 1, 0, 4, 3}, 3);               // reverse -> [3,4,0,1,2], then two rotations
    checkAll({1, 0, 2, 3, 4}, -1);              // in neither family: nums and reverse(nums) are
                                                // both non-cyclic

    { vector<int> a{0, 2, 1};       assert(SolutionWRONG().minOperations(a) == 2); }
    { vector<int> a{1, 0, 2};       assert(SolutionWRONG().minOperations(a) == 2); }
    { vector<int> a{2, 0, 1, 3};    assert(SolutionWRONG().minOperations(a) == -1); }
    { vector<int> a{1, 2, 3, 4, 0}; assert(SolutionWRONG().minOperations(a) == 4); }   // != 3

    // Exhaustive check against the array-level BFS for every permutation of size 1..7.
    for (int n = 1; n <= 7; ++n) {
        vector<int> perm(n);
        iota(perm.begin(), perm.end(), 0);
        do {
            checkAll(perm, bruteForce(perm));
        } while (next_permutation(perm.begin(), perm.end()));
    }

    // n at the stated limit, both families and the unsortable case.
    {
        int n = 100000;
        vector<int> inc(n), dec(n), bad(n);
        for (int i = 0; i < n; ++i) inc[i] = (i + 1) % n;               // 0 sits at index n-1: p = n-1
        for (int i = 0; i < n; ++i) dec[i] = n - 1 - i;                 // fully reversed
        for (int i = 0; i < n; ++i) bad[i] = i;
        swap(bad[0], bad[n / 2]);                                       // sortable by neither
        checkAll(inc, 3);                                               // 2 + (n - (n-1)) = 3 beats n-1
        checkAll(dec, 1);
        checkAll(bad, -1);
    }
    puts("minimum-operations-to-sort-a-permutation: ok");
}
#endif
