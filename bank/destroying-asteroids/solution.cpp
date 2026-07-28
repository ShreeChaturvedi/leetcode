// destroying-asteroids | LC 2126 | Medium | https://leetcode.com/problems/destroying-asteroids/
// Approaches: 1) sort ascending, sweep with a 64-bit running mass, O(n log n)  <- primary
//             2) counting sort on the mass (values <= 1e5), O(n + M)
//             3) two wrong-but-plausible versions that pass both official samples, kept as tests
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: sort ascending, one sweep. Time O(n log n), Space O(1). PRIMARY.
// The exchange argument: the planet's mass only ever grows, so if asteroid a can be destroyed at some
// point it can also be destroyed at every later point. Therefore an ordering that succeeds can be
// bubbled into sorted order without breaking: swapping an adjacent pair that is out of order only
// moves the smaller one earlier (still destroyable, the mass before it is no smaller than what it
// faced) and the larger one later (facing a mass that is no smaller). So if any order works, sorted
// order works, and it is enough to try sorted order alone.
//
// The 64-bit accumulator is not decoration. n <= 1e5 and asteroids[i] <= 1e5, so the running mass
// reaches 1e10, five times past INT_MAX. See SolutionIntMassWRONG.
class Solution {
public:
    bool asteroidsDestroyed(int mass, vector<int>& asteroids) {
        sort(asteroids.begin(), asteroids.end());
        long long m = mass;
        for (int a : asteroids) {
            if (m < a) return false;     // smallest survivor beats the planet, so every survivor does
            m += a;
        }
        return true;
    }
};

// ===== Approach 2: counting sort. Time O(n + M) with M = 1e5, Space O(M).
// asteroids[i] <= 1e5 is small enough to bucket, which drops the log. Equal masses collapse into one
// step: once m >= v the planet only grows, so all cnt[v] copies of v fall in a single check.
class SolutionCounting {
public:
    bool asteroidsDestroyed(int mass, vector<int>& asteroids) {
        const int M = 100000;
        vector<int> cnt(M + 1, 0);
        for (int a : asteroids) ++cnt[a];
        long long m = mass;
        for (int v = 1; v <= M; ++v) {
            if (!cnt[v]) continue;
            if (m < v) return false;
            m += (long long)v * cnt[v];
        }
        return true;
    }
};

// ===== WRONG 1: greedy in the given order, no sort. Time O(n).
// Passes both official samples. Sample 1 happens to be destroyable in its printed order, and sample 2
// dies on the 23 no matter the order, so neither sample punishes the missing sort. Separated by
// mass = 5, asteroids = [9,4]: sorted that is 4 then 9 and everything dies; in the given order the
// planet meets the 9 first and loses.
class SolutionUnsortedWRONG {
public:
    bool asteroidsDestroyed(int mass, vector<int>& asteroids) {
        long long m = mass;
        for (int a : asteroids) {
            if (m < a) return false;
            m += a;
        }
        return true;
    }
};

// ===== WRONG 2: the right algorithm with a 32-bit accumulator.
// Passes every sample and every small test. The running mass tops out at 1e5 + 1e5 * 1e5 = 1e10, so
// at the limits it wraps negative and the next comparison fails a planet that should have won. The
// wrap is written out with unsigned arithmetic on purpose: `m += a` on an int is undefined behaviour,
// so it cannot be asserted on, and this is the defined version of what that code does in practice.
class SolutionIntMassWRONG {
public:
    bool asteroidsDestroyed(int mass, vector<int>& asteroids) {
        sort(asteroids.begin(), asteroids.end());
        int m = mass;
        for (int a : asteroids) {
            if (m < a) return false;
            m = (int)((unsigned)m + (unsigned)a);
        }
        return true;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    {   // sample 1
        vector<int> a{3, 9, 19, 5, 21};
        assert(Solution().asteroidsDestroyed(10, a) == true);
    }
    {   // sample 2: the 23 is unreachable, total mass reaches only 22
        vector<int> a{4, 9, 23, 4};
        assert(Solution().asteroidsDestroyed(5, a) == false);
    }
    {   // one asteroid: equal mass is destroyed, since the rule is "greater than or equal"
        vector<int> a{7};
        assert(Solution().asteroidsDestroyed(7, a) == true);
        vector<int> b{8};
        assert(Solution().asteroidsDestroyed(7, b) == false);
        vector<int> c{1};
        assert(Solution().asteroidsDestroyed(1, c) == true);      // both values at their lower bound
    }
    {   // the separating case for the missing sort: same multiset, the printed order loses
        vector<int> a{9, 4};
        assert(Solution().asteroidsDestroyed(5, a) == true);      // sorted: 5>=4 -> 9, 9>=9 -> 18
        vector<int> b{9, 4};
        assert(SolutionUnsortedWRONG().asteroidsDestroyed(5, b) == false);
        // and the unsorted version really does pass both official samples, which is why it survives
        vector<int> s1{3, 9, 19, 5, 21}, s2{4, 9, 23, 4};
        assert(SolutionUnsortedWRONG().asteroidsDestroyed(10, s1) == true);
        assert(SolutionUnsortedWRONG().asteroidsDestroyed(5, s2) == false);
    }
    {   // every collision exactly at the boundary, then the same chain one short
        vector<int> a{1, 2, 4, 8};                                // 1 -> 2 -> 4 -> 8 -> 16
        assert(Solution().asteroidsDestroyed(1, a) == true);
        vector<int> b{1, 2, 4, 9};                                // stalls at 8 < 9
        assert(Solution().asteroidsDestroyed(1, b) == false);
    }
    {   // the stated limits: 1e5 asteroids of 1e5 each, running mass 1e10, five times past INT_MAX
        vector<int> big(100000, 100000);
        vector<int> c1 = big, c2 = big;
        assert(Solution().asteroidsDestroyed(100000, c1) == true);
        assert(SolutionIntMassWRONG().asteroidsDestroyed(100000, c2) == false);  // wraps negative
    }
    {   // counting sort against the sort, on randoms full of ties and near-misses
        mt19937 rng(2126);
        for (int trial = 0; trial < 200; ++trial) {
            int n = 1 + rng() % 12;
            vector<int> a(n);
            for (int& x : a) x = 1 + rng() % 20;
            int mass = 1 + rng() % 10;
            vector<int> c1 = a, c2 = a;
            assert(Solution().asteroidsDestroyed(mass, c1) ==
                   SolutionCounting().asteroidsDestroyed(mass, c2));
        }
    }
    puts("destroying-asteroids: ok");
}
#endif
