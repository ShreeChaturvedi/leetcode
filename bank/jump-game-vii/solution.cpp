// jump-game-vii | LC 1871 | Medium | https://leetcode.com/problems/jump-game-vii/
// Approaches: 1) O(n^2) DP, every source scans its whole reach
//             2) sliding window count of reachable sources, O(n)  <- primary
//             3) BFS with a monotone frontier pointer, O(n)
//             4) the furthest-reachable greedy, kept as the counterexample
//
// Reachability is a DP: index i is reachable iff s[i] == '0' and at least one reachable j exists with
// i - maxJump <= j <= i - minJump. Written directly that is O(n * (maxJump - minJump)), i.e. 10^10 for
// n = 10^5 with a wide window.
//
// The window [i - maxJump, i - minJump] slides right by exactly one as i advances by one, so keep a
// running COUNT of reachable indices inside it instead of rescanning: when i grows, i - minJump enters
// on the right and i - maxJump - 1 leaves on the left. "Is any source reachable" becomes "is the count
// positive". That is a prefix-sum over the reachable flags, maintained incrementally. O(n) time, O(n)
// space for the flags.
//
// Two traps. The window is over SOURCES, not destinations; sliding a window of destinations forward
// from each reachable i is the O(n^2) formulation again. And the greedy "always jump to the furthest
// reachable 0" is wrong even though it survives both samples in the statement: on "0000000000" with
// minJump = 3, maxJump = 4 it goes 0 -> 4 -> 8 and dies, while 0 -> 3 -> 6 -> 9 arrives.
// SolutionGreedyWRONG below asserts both facts.
//
// s[0] == '0' is guaranteed, s[n-1] is not: a '1' at the end means false regardless of anything else,
// which the DP already handles. 1 <= minJump <= maxJump < n, so the window is never empty by
// construction and minJump == maxJump is legal (single-stride jumping).
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 2: sliding window over reachable sources. Time O(n), Space O(n). PRIMARY.
class Solution {
public:
    bool canReach(string s, int minJump, int maxJump) {
        int n = s.size();
        if (s[n - 1] == '1') return false;
        vector<char> ok(n, 0);
        ok[0] = 1;
        int cur = 0;  // reachable indices inside [i - maxJump, i - minJump]
        for (int i = 1; i < n; ++i) {
            if (i >= minJump) cur += ok[i - minJump];        // enters on the right
            if (i > maxJump) cur -= ok[i - maxJump - 1];     // fell off on the left
            ok[i] = (cur > 0 && s[i] == '0');
        }
        return ok[n - 1];
    }
};

// ===== Approach 3: BFS, but never re-scan an index. Time O(n), Space O(n).
// The queue holds reachable indices in increasing order, and `next` is the smallest index not yet
// handed out. Because the intervals [i + minJump, i + maxJump] move right with i, every index is
// enqueued at most once and the total work is linear. Without `next` this is the O(n^2) DP wearing a
// queue.
class SolutionBFS {
public:
    bool canReach(string s, int minJump, int maxJump) {
        int n = s.size();
        queue<int> q;
        q.push(0);
        int next = 1;  // nothing below this has been left unvisited
        while (!q.empty()) {
            int i = q.front();
            q.pop();
            int hi = min(i + maxJump, n - 1);
            for (int j = max(next, i + minJump); j <= hi; ++j) {
                if (s[j] == '0') {
                    if (j == n - 1) return true;
                    q.push(j);
                }
            }
            next = max(next, hi + 1);
        }
        return n == 1;
    }
};

// ===== Approach 1: the direct DP. Time O(n * (maxJump - minJump + 1)), Space O(n).
// Kept because approach 2 is literally this loop with the inner scan replaced by a counter.
class SolutionDP {
public:
    bool canReach(string s, int minJump, int maxJump) {
        int n = s.size();
        vector<char> ok(n, 0);
        ok[0] = 1;
        for (int i = 1; i < n; ++i) {
            if (s[i] == '1') continue;
            for (int j = max(0, i - maxJump); j <= i - minJump; ++j)
                if (ok[j]) {
                    ok[i] = 1;
                    break;
                }
        }
        return ok[n - 1];
    }
};

// ===== Approach 4: the WRONG greedy. Kept only as the counterexample, never as an answer.
// "Jump to the furthest reachable 0" maximises the current position and loses the parity/offset
// freedom that the shorter jumps keep.
class SolutionGreedyWRONG {
public:
    bool canReach(string s, int minJump, int maxJump) {
        int n = s.size(), i = 0;
        while (i != n - 1) {
            int hi = min(i + maxJump, n - 1), pick = -1;
            for (int j = hi; j >= i + minJump; --j)
                if (s[j] == '0') {
                    pick = j;
                    break;
                }
            if (pick < 0) return false;
            i = pick;
        }
        return true;
    }
};

#ifndef LEETCODE_SUBMIT
namespace {
void check(const string& s, int minJump, int maxJump, bool want) {
    assert(Solution().canReach(s, minJump, maxJump) == want);
    assert(SolutionBFS().canReach(s, minJump, maxJump) == want);
    assert(SolutionDP().canReach(s, minJump, maxJump) == want);
}
}  // namespace

int main() {
    check("011010", 2, 3, true);    // sample 1: 0 -> 3 -> 5
    check("01101110", 2, 3, false);  // sample 2: stuck at 3

    // the separator for the greedy: it agrees with the truth on both samples and fails here.
    // 0 -> 3 -> 6 -> 9 reaches the end; 0 -> 4 -> 8 (the furthest each time) does not.
    {
        string s(10, '0');
        check(s, 3, 4, true);
        assert(SolutionGreedyWRONG().canReach(s, 3, 4) == false);
        assert(SolutionGreedyWRONG().canReach("011010", 2, 3) == true);
        assert(SolutionGreedyWRONG().canReach("01101110", 2, 3) == false);
    }

    check("00", 1, 1, true);   // smallest legal input
    check("01", 1, 1, false);  // last index is '1', nothing else matters
    check("0111111110", 1, 3, false);  // a wall of ones wider than maxJump
    check("00000", 2, 2, true);        // minJump == maxJump, 0 -> 2 -> 4 lands exactly
    check("000000", 2, 2, false);      // same stride, n - 1 is odd, unreachable
    check("0100000", 3, 6, true);      // one long jump straight to the end
    check("0000000000", 5, 5, false);  // stride 5 reaches 5, then 10 is out of range
    check("0010", 1, 1, false);        // blocked one step before the end

    // randomised cross-check of the two O(n) versions against the direct DP
    {
        mt19937 rng(1871);
        for (int t = 0; t < 4000; ++t) {
            int n = 2 + (int)(rng() % 30);
            string s(n, '0');
            for (int i = 1; i < n; ++i) s[i] = (rng() % 3 == 0) ? '0' : '1';
            s[0] = '0';
            int mn = 1 + (int)(rng() % (n - 1));
            int mx = mn + (int)(rng() % (n - mn));
            bool want = SolutionDP().canReach(s, mn, mx);
            assert(Solution().canReach(s, mn, mx) == want);
            assert(SolutionBFS().canReach(s, mn, mx) == want);
        }
    }

    // n at the stated limit with a window of 50000, which is ~2.5 * 10^9 steps for approach 1 and
    // linear for the other two. Only the linear ones run here.
    {
        int n = 100000;
        string s(n, '0');
        assert(Solution().canReach(s, 1, 50000) == true);
        assert(SolutionBFS().canReach(s, 1, 50000) == true);
        // every position except 0 and the last blocked: one jump has to span the whole string
        string wall(n, '1');
        wall[0] = '0';
        wall[n - 1] = '0';
        assert(Solution().canReach(wall, 1, n - 1) == true);
        assert(SolutionBFS().canReach(wall, 1, n - 1) == true);
        assert(Solution().canReach(wall, 1, n - 2) == false);
        assert(SolutionBFS().canReach(wall, 1, n - 2) == false);
    }

    puts("jump-game-vii: ok");
}
#endif
