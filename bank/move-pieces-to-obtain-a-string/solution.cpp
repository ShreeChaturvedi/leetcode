// move-pieces-to-obtain-a-string | LC 2337 | Medium | https://leetcode.com/problems/move-pieces-to-obtain-a-string/
// Approaches: 1) two pointers over the non-blank positions O(n) <- primary  2) same invariant via an
// explicit (piece, index) list  3) WRONG: the same check with strict inequalities
#include <bits/stdc++.h>
using namespace std;

// ===== Approach 1: two pointers skipping '_'. Time O(n), Space O(1). PRIMARY.
//
// Two facts turn this into a pure index comparison.
//
// (1) PIECES CANNOT PASS EACH OTHER. The only legal moves swap a piece with an ADJACENT blank. A piece
// never swaps with another piece, so the left-to-right sequence of pieces with the blanks deleted is
// invariant under every legal move. So start and target must have the identical piece subsequence:
// same count, same order. That alone kills "R_L_" -> "__LR" (sample 2: "RL" vs "LR").
//
// (2) EACH PIECE IS DIRECTIONALLY PINNED. 'L' only ever moves left, so the k-th 'L' can only end at an
// index <= where it started. 'R' only ever moves right, so the k-th 'R' can only end at an index >=
// where it started. Matching the k-th piece of start with the k-th piece of target by (1), the test is
//     start[i] == 'L'  =>  i >= j        (it must move left, or not at all)
//     start[i] == 'R'  =>  i <= j        (it must move right, or not at all)
// where i is its index in start and j its index in target. Non-strict: i == j means the piece never
// has to move, which is always legal. Using > and < instead is approach 3 below.
//
// Those two necessary conditions are also SUFFICIENT. Given them, move pieces greedily: repeatedly
// take the leftmost piece not yet in place. Any 'R' that must travel right has only blanks between it
// and its target (every piece to its left is already placed at or left of its own target, and pieces
// to its right start at or right of their targets by the same order argument), so nothing blocks it.
// Symmetrically for 'L' processed right to left. Hence no extra condition is needed.
//
// Blanks are never compared directly. Counting blanks is implied: equal length and equal piece counts
// force equal blank counts.
//
// The final `return i == n && j == n` is the "one string ran out of pieces first" case. Falling out of
// the loop when only ONE pointer hit the end must be false, e.g. start = "R_", target = "__".
// n up to 10^5, so this must be linear; anything that simulates moves is hopeless.
class Solution {
public:
    bool canChange(string start, string target) {
        int n = start.size();
        int i = 0, j = 0;
        while (true) {
            while (i < n && start[i] == '_') ++i;           // next piece in start
            while (j < n && target[j] == '_') ++j;          // next piece in target
            if (i == n || j == n) return i == n && j == n;  // both must run out together
            if (start[i] != target[j]) return false;        // (1) order/identity of pieces
            if (start[i] == 'L' && i < j) return false;     // (2) 'L' cannot drift right
            if (start[i] == 'R' && i > j) return false;     // (2) 'R' cannot drift left
            ++i;
            ++j;
        }
    }
};

// ===== Approach 2: materialise the (piece, index) lists and compare. Time O(n), Space O(n). Kept
// because it makes the invariant literal: "the pieces in order, with their positions", which is the
// thing to say out loud before writing the pointer version. Same conditions, one extra pass.
class SolutionLists {
public:
    bool canChange(string start, string target) {
        vector<pair<char, int>> a, b;
        for (int i = 0; i < (int)start.size(); ++i)
            if (start[i] != '_') a.push_back({start[i], i});
        for (int i = 0; i < (int)target.size(); ++i)
            if (target[i] != '_') b.push_back({target[i], i});
        if (a.size() != b.size()) return false;
        for (size_t k = 0; k < a.size(); ++k) {
            if (a[k].first != b[k].first) return false;
            if (a[k].first == 'L' && a[k].second < b[k].second) return false;
            if (a[k].first == 'R' && a[k].second > b[k].second) return false;
        }
        return true;
    }
};

// ===== Approach 3: WRONG. Identical, but with strict inequalities, i.e. it demands every piece
// actually move. The three official examples do NOT separate this from the correct version (sample 1
// moves every piece, samples 2 and 3 are false for other reasons), so it looks fine.
// It breaks on any input where a piece is already where it belongs: start = "L", target = "L".
//
// Separately worth naming: dropping the direction checks entirely (comparing only the piece
// subsequences) IS caught by the official samples. Sample 3, "_R" -> "R_", has identical subsequences
// "R" and answer false, so no constructed input is needed for that one.
class SolutionWrongStrict {
public:
    bool canChange(string start, string target) {
        int n = start.size();
        int i = 0, j = 0;
        while (true) {
            while (i < n && start[i] == '_') ++i;
            while (j < n && target[j] == '_') ++j;
            if (i == n || j == n) return i == n && j == n;
            if (start[i] != target[j]) return false;
            if (start[i] == 'L' && i <= j) return false;    // wrong: i == j is legal
            if (start[i] == 'R' && i >= j) return false;    // wrong: i == j is legal
            ++i;
            ++j;
        }
    }
};

#ifndef LEETCODE_SUBMIT
// Reference: BFS over the actual move rules from the statement. Exponential, only for tiny n.
static bool refBFS(const string& start, const string& target) {
    if (start.size() != target.size()) return false;
    int n = start.size();
    unordered_set<string> seen{start};
    queue<string> q;
    q.push(start);
    while (!q.empty()) {
        string s = q.front();
        q.pop();
        if (s == target) return true;
        for (int i = 0; i < n; ++i) {
            if (s[i] == 'L' && i > 0 && s[i - 1] == '_') {  // 'L' steps into a blank on its left
                string t = s;
                swap(t[i - 1], t[i]);
                if (seen.insert(t).second) q.push(t);
            }
            if (s[i] == 'R' && i + 1 < n && s[i + 1] == '_') {   // 'R' steps into a blank on its right
                string t = s;
                swap(t[i], t[i + 1]);
                if (seen.insert(t).second) q.push(t);
            }
        }
    }
    return false;
}
static void check(const string& s, const string& t, bool want) {
    assert(Solution().canChange(s, t) == want);
    assert(SolutionLists().canChange(s, t) == want);
    if (s.size() <= 9) assert(refBFS(s, t) == want);
}
int main() {
    check("_L__R__R_", "L______RR", true);                  // sample 1
    check("R_L_", "__LR", false);                           // sample 2: piece order "RL" vs "LR"
    check("_R", "R_", false);                               // sample 3: 'R' cannot move left
    check("_", "_", true);                                  // n == 1, no pieces at all
    check("L", "L", true);                                  // n == 1, piece already in place
    check("R", "R", true);
    check("L", "R", false);                                 // same count, wrong piece
    check("_L", "L_", true);                                // 'L' moving left is fine
    check("L_", "_L", false);                               // 'L' cannot move right
    check("R_", "_R", true);
    check("LR", "LR", true);                                // nothing can move, already equal
    check("LR", "RL", false);                               // pieces cannot cross
    check("RL", "LR", false);
    check("__", "LR", false);                               // pieces cannot be created
    check("LR", "__", false);                               // ... or destroyed
    check("R_L", "_RL", true);                              // 'R' slides right into the only blank
    check("R_L", "R_L", true);
    check("R_L", "RL_", true);                              // the 'L' takes the blank on its left
    check("RL_", "R_L", false);                             // ... but the reverse needs 'L' to go right
    check("_LL_RR_", "LL___RR", true);                      // both L's left, R's stay
    check("_RRL_", "RR__L", false);                         // 'R' would have to move left (and 'L' right)
    check("LLLL", "LLLL", true);                            // no blanks: nothing can ever move
    check("LLLR", "LLLR", true);
    check("_L_L_", "LL___", true);                          // both L's shift left past blanks only

    // The separating case for approach 3. Sample 1 does not expose it (every piece there does move),
    // and samples 2 and 3 are false regardless of the strictness.
    assert(Solution().canChange("L", "L") == true);
    assert(SolutionWrongStrict().canChange("L", "L") == false);     // documents the bug
    assert(Solution().canChange("_R_L_", "_R_L_") == true);
    assert(SolutionWrongStrict().canChange("_R_L_", "_R_L_") == false);
    for (auto p : {make_pair(string("_L__R__R_"), string("L______RR")),
                   make_pair(string("R_L_"), string("__LR")),
                   make_pair(string("_R"), string("R_"))})       // the samples agree, hence the need above
        assert(Solution().canChange(p.first, p.second) ==
               SolutionWrongStrict().canChange(p.first, p.second));

    {                                                       // exhaustive over all pairs up to n = 5
        const char* alpha = "LR_";
        for (int n = 1; n <= 5; ++n) {
            int total = 1;
            for (int k = 0; k < n; ++k) total *= 3;
            for (int a = 0; a < total; ++a) {
                string s(n, '_');
                for (int k = 0, v = a; k < n; ++k, v /= 3) s[k] = alpha[v % 3];
                for (int b = 0; b < total; ++b) {
                    string t(n, '_');
                    for (int k = 0, v = b; k < n; ++k, v /= 3) t[k] = alpha[v % 3];
                    bool want = refBFS(s, t);
                    assert(Solution().canChange(s, t) == want);
                    assert(SolutionLists().canChange(s, t) == want);
                }
            }
        }
    }
    for (int t = 0; t < 2000; ++t) {                        // randomised n = 6..8 against the BFS
        mt19937 rng(2337 + t);
        int n = 6 + (int)(rng() % 3);
        const char* alpha = "LR_";
        string s(n, '_'), g(n, '_');
        for (int k = 0; k < n; ++k) s[k] = alpha[rng() % 3];
        if (t % 2 == 0) {                                   // half the cases: a genuinely reachable target
            g = s;
            for (int step = 0; step < 12; ++step) {
                vector<int> moves;
                for (int i = 0; i < n; ++i) {
                    if (g[i] == 'L' && i > 0 && g[i - 1] == '_') moves.push_back(i);
                    if (g[i] == 'R' && i + 1 < n && g[i + 1] == '_') moves.push_back(~i);
                }
                if (moves.empty()) break;
                int m = moves[rng() % moves.size()];
                if (m >= 0) swap(g[m - 1], g[m]);
                else swap(g[~m], g[~m + 1]);
            }
        } else {
            for (int k = 0; k < n; ++k) g[k] = alpha[rng() % 3];
        }
        bool want = refBFS(s, g);
        assert(Solution().canChange(s, g) == want);
        assert(SolutionLists().canChange(s, g) == want);
    }
    {                                                       // n at the stated limit, 10^5
        int n = 100000;
        string s(n, '_'), t(n, '_');
        for (int i = 0; i < n / 2; ++i) s[i] = 'R';         // all R's on the left half
        for (int i = n / 2; i < n; ++i) t[i] = 'R';         // ... slid to the right half
        assert(Solution().canChange(s, t) == true);
        assert(Solution().canChange(t, s) == false);        // the reverse needs R's to move left
        string all(n, 'L'), allr(n, 'R');
        assert(Solution().canChange(all, all) == true);     // no blanks anywhere: frozen but equal
        assert(Solution().canChange(all, allr) == false);
        string half = string(n / 2, 'L') + string(n / 2, '_');
        string done = string(n / 2, 'L') + string(n / 2, '_');
        assert(Solution().canChange(half, done) == true);
    }
    puts("move-pieces-to-obtain-a-string: ok");
}
#endif
