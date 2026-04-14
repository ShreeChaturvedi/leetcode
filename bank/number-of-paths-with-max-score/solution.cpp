// number-of-paths-with-max-score | LC 1301 | Hard | https://leetcode.com/problems/number-of-paths-with-max-score/
// Approaches: 1) bottom-up DP over (score, count) pairs, O(n^2)  <- primary
//             2) the same recurrence top-down with memoisation, O(n^2)
// Walk backwards. Moves are up, left, up-left starting from 'S' at the bottom right, so in board
// coordinates every move DECREASES i or j. Sweeping i and j from n-1 down to 0 therefore visits each
// cell after all three of its predecessors (i+1,j), (i,j+1), (i+1,j+1). Two tables in lockstep: the
// best score reaching a cell, and how many ways achieve exactly that best.
//
// The one real trap: unreachable must be its own state, not "count == 0". Score 0 is a legitimate
// answer (board "EX" / "XS": the only move is the diagonal, score 0, one path), and count 0 is a
// legitimate answer for a live cell too, since the count is returned mod 1e9+7 and a genuine count
// that is a multiple of the modulus prints as 0. Sentinel best = -1 keeps all three cases apart.
// Sample 3 already punishes the version that initialises best to 0 with no sentinel: it reports
// [2, 0] on ["E11","XXX","11S"] instead of [0, 0], so no extra separating input is needed for that
// one. The modulus collision is the case no sample can catch, which is exactly why the code does not
// rely on the count to detect reachability.
//
// 'E' and 'S' contribute 0, not 'E' - '0'. n <= 100 so the whole thing is at most 10^4 cells.
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: bottom-up DP. Time O(n^2), Space O(n^2). PRIMARY.
class Solution {
public:
    vector<int> pathsWithMaxScore(vector<string>& board) {
        const int MOD = 1'000'000'007;
        int n = (int)board.size();
        vector<vector<int>> best(n, vector<int>(n, -1)), cnt(n, vector<int>(n, 0));
        best[n - 1][n - 1] = 0;                       // start on 'S', nothing collected yet
        cnt[n - 1][n - 1] = 1;

        const int di[3] = {1, 0, 1}, dj[3] = {0, 1, 1};
        for (int i = n - 1; i >= 0; --i)
            for (int j = n - 1; j >= 0; --j) {
                if (i == n - 1 && j == n - 1) continue;
                if (board[i][j] == 'X') continue;     // obstacle: stays unreachable
                int b = -1, c = 0;
                for (int k = 0; k < 3; ++k) {
                    int pi = i + di[k], pj = j + dj[k];
                    if (pi >= n || pj >= n || best[pi][pj] < 0) continue;
                    if (best[pi][pj] > b) { b = best[pi][pj]; c = cnt[pi][pj]; }
                    else if (best[pi][pj] == b) c = (c + cnt[pi][pj]) % MOD;
                }
                if (b < 0) continue;                  // no reachable predecessor
                best[i][j] = b + value(board[i][j]);
                cnt[i][j] = c;
            }
        if (best[0][0] < 0) return {0, 0};            // 'E' never reached: no path at all
        return {best[0][0], cnt[0][0]};
    }

private:
    static int value(char c) { return (c == 'E' || c == 'S') ? 0 : c - '0'; }
};

// ===== Approach 2: top-down memoisation. Time O(n^2), Space O(n^2) plus O(n) recursion.
// f(i, j) = the best score and path count for getting from 'S' to (i, j). Same recurrence, written
// the way you would first derive it. Depth is at most 2n, well inside the stack at n <= 100.
class SolutionMemo {
public:
    vector<int> pathsWithMaxScore(vector<string>& board) {
        n = (int)board.size();
        b = &board;
        memo.assign(n, vector<pair<int, int>>(n, {-2, 0}));   // -2 = not computed, -1 = unreachable
        auto [s, c] = f(0, 0);
        if (s < 0) return {0, 0};
        return {s, c};
    }

private:
    static constexpr int MOD = 1'000'000'007;
    int n = 0;
    vector<string>* b = nullptr;
    vector<vector<pair<int, int>>> memo;

    static int value(char c) { return (c == 'E' || c == 'S') ? 0 : c - '0'; }

    pair<int, int> f(int i, int j) {
        if (i == n - 1 && j == n - 1) return {0, 1};
        if ((*b)[i][j] == 'X') return {-1, 0};
        auto& m = memo[i][j];
        if (m.first != -2) return m;
        m = {-1, 0};                                  // guards against re-entry; the DAG is acyclic
        const int di[3] = {1, 0, 1}, dj[3] = {0, 1, 1};
        int bestS = -1, c = 0;
        for (int k = 0; k < 3; ++k) {
            int pi = i + di[k], pj = j + dj[k];
            if (pi >= n || pj >= n) continue;
            auto [ps, pc] = f(pi, pj);
            if (ps < 0) continue;
            if (ps > bestS) { bestS = ps; c = pc; }
            else if (ps == bestS) c = (c + pc) % MOD;
        }
        m = bestS < 0 ? make_pair(-1, 0) : make_pair(bestS + value((*b)[i][j]), c);
        return m;
    }
};

#ifndef LEETCODE_SUBMIT
// Oracle: enumerate every path from S to E explicitly. Exponential, small boards only.
static void enumerate(const vector<string>& b, int i, int j, int score, int& best, long long& ways) {
    int n = (int)b.size();
    if (i < 0 || j < 0 || b[i][j] == 'X') return;
    if (i == 0 && j == 0) {
        if (score > best) { best = score; ways = 1; }
        else if (score == best) ++ways;
        return;
    }
    int add = (b[i][j] == 'E' || b[i][j] == 'S') ? 0 : b[i][j] - '0';
    if (i != n - 1 || j != n - 1) score += add;       // S itself adds nothing
    enumerate(b, i - 1, j, score, best, ways);
    enumerate(b, i, j - 1, score, best, ways);
    enumerate(b, i - 1, j - 1, score, best, ways);
}
static vector<int> bruteforce(vector<string> b) {
    int n = (int)b.size(), best = -1;
    long long ways = 0;
    enumerate(b, n - 1, n - 1, 0, best, ways);
    if (best < 0) return {0, 0};
    return {best, (int)(ways % 1'000'000'007)};
}

static void check(vector<string> board, vector<int> want) {
    auto a = board, b = board;
    assert(Solution().pathsWithMaxScore(a) == want);
    assert(SolutionMemo().pathsWithMaxScore(b) == want);
}

int main() {
    check({"E23", "2X2", "12S"}, {7, 1});          // sample 1
    check({"E12", "1X1", "21S"}, {4, 2});          // sample 2
    check({"E11", "XXX", "11S"}, {0, 0});          // sample 3: walled off, and the case that kills
                                                   // a DP with no unreachable sentinel

    check({"EX", "XS"}, {0, 1});                   // n == 2, only the diagonal move: score 0 but a
                                                   // path DOES exist, so [0,1] not [0,0]
    check({"E1", "1S"}, {1, 2});                   // up-then-left and left-then-up tie at 1
    check({"E9", "9S"}, {9, 2});
    check({"EX", "1S"}, {1, 1});                   // one route only
    check({"XX", "XS"}, {0, 0});                   // 'E' overwritten by walls in the fixture: no path
    check({"E11", "111", "11S"}, {3, 6});          // 3x3 free board, 2n-3 = 3, C(4,2) = 6
    check({"E111", "1111", "1111", "111S"}, {5, 20}); // 4x4 free board, 2n-3 = 5, C(6,3) = 20

    {   // random small boards against the explicit path enumerator
        mt19937 rng(1301);
        for (int trial = 0; trial < 800; ++trial) {
            int n = 2 + (int)(rng() % 4);
            vector<string> b(n, string(n, '1'));
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < n; ++j) {
                    int r = (int)(rng() % 10);
                    b[i][j] = r == 0 ? 'X' : char('1' + r % 9);
                }
            b[0][0] = 'E';
            b[n - 1][n - 1] = 'S';
            check(b, bruteforce(b));
        }
    }

    {   // n at the stated limit, 100, all ones: the max path takes 198 orthogonal steps collecting
        // 197 ones, and the count is C(198, 99) mod 1e9+7. Diagonal moves are strictly worse here,
        // which is what makes the count a clean binomial.
        const int n = 100;
        vector<string> b(n, string(n, '1'));
        b[0][0] = 'E';
        b[n - 1][n - 1] = 'S';
        check(b, {2 * n - 3, 690285631});
    }

    {   // 100x100 with a full wall row: no path, must be [0,0] and must not read a stale score
        const int n = 100;
        vector<string> b(n, string(n, '9'));
        b[50] = string(n, 'X');
        b[0][0] = 'E';
        b[n - 1][n - 1] = 'S';
        check(b, {0, 0});
    }
    puts("number-of-paths-with-max-score: ok");
}
#endif
