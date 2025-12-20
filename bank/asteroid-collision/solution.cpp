// asteroid-collision | LC 735 | Medium | https://leetcode.com/problems/asteroid-collision/
// Approaches: 1) stack, one pass O(n)  <- primary  2) repeated-pass simulation O(n^2), the literal
//             reading of the statement, kept as the cross-check oracle
// 2 <= n <= 1e4, values in [-1000, 1000], never 0. Sign is direction (+ right, - left), magnitude
// is size. Same-direction asteroids never meet, and a left-mover to the LEFT of a right-mover is
// moving away, so the only collision is "positive on the stack, negative arriving".
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: stack. Time O(n), Space O(n) for the output. PRIMARY.
// Invariant: the stack always holds an already-stable row, which by the argument above looks like a
// block of negatives (long gone leftward) followed by a block of positives (still heading right).
// Only the trailing positives can be hit by a new negative. The four outcomes for an arriving `a`:
//   a > 0                      -> no collision possible now, push.
//   a < 0, top <= 0 or empty   -> nothing to its left is chasing it, push (it escapes leftward).
//   a < 0, top > 0, top < -a   -> the stack asteroid is smaller, it explodes, `a` keeps travelling.
//   a < 0, top > 0, top == -a  -> equal sizes, both explode, `a` is consumed.
//   a < 0, top > 0, top > -a   -> `a` is smaller, `a` explodes, stack unchanged.
// The middle case is the only one that loops, and each iteration pops, so the pass is amortised O(n).
class Solution {
public:
    vector<int> asteroidCollision(vector<int>& asteroids) {
        vector<int> st;                                 // the stack IS the answer, in order
        st.reserve(asteroids.size());
        for (int a : asteroids) {
            bool alive = true;
            while (alive && a < 0 && !st.empty() && st.back() > 0) {
                if (st.back() < -a) {
                    st.pop_back();                      // stack asteroid explodes, a continues left
                } else if (st.back() == -a) {
                    st.pop_back();                      // equal sizes: both explode
                    alive = false;
                } else {
                    alive = false;                      // a is smaller, a explodes
                }
            }
            if (alive) st.push_back(a);
        }
        return st;
    }
};

// ===== Approach 2: repeated-pass simulation. Time O(n^2), Space O(n).
// Scan for any adjacent (positive, negative) pair, resolve exactly that one collision, restart.
// This is the statement transcribed with no insight at all, which makes it a trustworthy oracle:
// the order collisions are resolved in cannot change the final row, and this checks that claim.
class SolutionSim {
public:
    vector<int> asteroidCollision(vector<int>& asteroids) {
        vector<int> v(asteroids.begin(), asteroids.end());
        bool changed = true;
        while (changed) {
            changed = false;
            for (size_t i = 0; i + 1 < v.size(); ++i) {
                if (v[i] > 0 && v[i + 1] < 0) {
                    int l = v[i], r = -v[i + 1];
                    if (l < r)       v.erase(v.begin() + i);
                    else if (l > r)  v.erase(v.begin() + i + 1);
                    else             v.erase(v.begin() + i, v.begin() + i + 2);
                    changed = true;
                    break;
                }
            }
        }
        return v;
    }
};

#ifndef LEETCODE_SUBMIT
int main() {
    { vector<int> a{5,10,-5};        assert((Solution().asteroidCollision(a) == vector<int>{5,10})); }
    { vector<int> a{8,-8};           assert(Solution().asteroidCollision(a).empty()); }
    { vector<int> a{10,2,-5};        assert((Solution().asteroidCollision(a) == vector<int>{10})); }
    { vector<int> a{3,5,-6,2,-1,4};  assert((Solution().asteroidCollision(a) == vector<int>{-6,2,4})); }

    // the four outcomes, isolated:
    { vector<int> a{1,2};    assert((Solution().asteroidCollision(a) == vector<int>{1,2})); }    // same direction, never meet
    { vector<int> a{-1,-2};  assert((Solution().asteroidCollision(a) == vector<int>{-1,-2})); }  // same direction, never meet
    { vector<int> a{-2,1};   assert((Solution().asteroidCollision(a) == vector<int>{-2,1})); }   // diverging, never meet
    { vector<int> a{2,-1};   assert((Solution().asteroidCollision(a) == vector<int>{2})); }      // arriving one explodes
    { vector<int> a{1,-2};   assert((Solution().asteroidCollision(a) == vector<int>{-2})); }     // stack one explodes
    { vector<int> a{2,-2};   assert(Solution().asteroidCollision(a).empty()); }                  // both explode

    // one big negative eats a whole run of positives and survives.
    { vector<int> a{1,2,3,4,-5};  assert((Solution().asteroidCollision(a) == vector<int>{-5})); }
    // ... and the case where it eats the run then ties with the last one, so nothing is left.
    { vector<int> a{5,1,2,3,-5};  assert(Solution().asteroidCollision(a).empty()); }
    // ... and where a surviving negative must NOT then collide with negatives already on the stack.
    { vector<int> a{-3,4,-9};     assert((Solution().asteroidCollision(a) == vector<int>{-3,-9})); }

    // boundary magnitudes.
    { vector<int> a{1000,-1000};  assert(Solution().asteroidCollision(a).empty()); }
    { vector<int> a{-1000,1000};  assert((Solution().asteroidCollision(a) == vector<int>{-1000,1000})); }

    // randomized cross-check of the stack against the literal simulation.
    {
        mt19937 rng(735);
        for (int t = 0; t < 3000; ++t) {
            int n = (int)(rng() % 9) + 2;
            vector<int> a(n);
            for (int& x : a) {
                int mag = (int)(rng() % 4) + 1;
                x = (rng() & 1) ? mag : -mag;
            }
            vector<int> b = a;
            assert(Solution().asteroidCollision(a) == SolutionSim().asteroidCollision(b));
        }
    }

    // n at the stated limit: 1e4 asteroids, worst case for the stack (all positive then one huge
    // negative sweeping the lot). Quadratic-per-element behaviour would show here.
    {
        vector<int> a(10000);
        for (int i = 0; i < 9999; ++i) a[i] = 1;
        a[9999] = -1000;
        assert((Solution().asteroidCollision(a) == vector<int>{-1000}));
    }

    puts("asteroid-collision: ok");
}
#endif
